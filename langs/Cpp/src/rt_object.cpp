// Allocation, reference counts, closures, thunks and tasks.

#include "leanfran/detail/closure.hpp"

#include <new>
#include <thread>

namespace leanfran {
inline namespace abi1 {
namespace rt {

/* Allocation */

Obj alloc_object(::std::size_t size, ::std::uint8_t tag,
                 ::std::uint8_t other) noexcept {
    void *const p = ::operator new(size, ::std::nothrow);
    if (p == nullptr) {
        out_of_memory();
    }
    ::new (p) Object{1, 0, other, tag};
    return from_ptr(p);
}

void lean_free_object(Obj o) noexcept {
    if (header(o)->m_tag == kTagBignum) {
        as<BignumObject>(o)->value.~BigInt();
    }
    ::operator delete(as<void>(o));
}

Obj lean_alloc_ctor(::std::uint32_t tag, ::std::uint32_t num_objs,
                    ::std::size_t scalar_size) noexcept {
    const ::std::size_t fields = sizeof(Object) + num_objs * sizeof(Obj);
    const ::std::size_t size = (fields + scalar_size + 7U) & ~::std::size_t{7U};
    if (tag > kMaxCtorTag || num_objs > UINT8_MAX || size > UINT16_MAX) {
        internal_panic("constructor object is too big");
    }
    const Obj o = alloc_object(size, static_cast<::std::uint8_t>(tag),
                               static_cast<::std::uint8_t>(num_objs));
    header(o)->m_cs_sz = static_cast<::std::uint16_t>(size);
    if (size != fields) {
        ::std::memset(bytes_at(o, fields), 0, size - fields);
    }
    return o;
}

Obj alloc_bignum(bignum::BigInt &&v) noexcept {
    const Obj o = alloc_object(sizeof(BignumObject), kTagBignum, 0);
    ::new (static_cast<void *>(&as<BignumObject>(o)->value))
        bignum::BigInt(::std::move(v));
    return o;
}

Obj lean_alloc_external(const ExternalClass *cls, void *data) noexcept {
    const Obj o = alloc_object(sizeof(ExternalObject), kTagExternal, 0);
    as<ExternalObject>(o)->cls = cls;
    as<ExternalObject>(o)->data = data;
    return o;
}

/* Reference counts */

namespace {

struct Slots {
    Obj *data;
    ::std::size_t size;
};

// The fields of `o` that own a reference. A field of a thunk or a reference may
// be null.
Slots slots(Obj o) noexcept {
    const Object *const h = header(o);
    if (h->m_tag <= kMaxCtorTag) {
        return {ctor_fields(o), h->m_other};
    }
    switch (h->m_tag) {
    case kTagClosure:
        return {closure_args(o), as<ClosureObject>(o)->num_fixed};
    case kTagArray: {
        // The layout of `ArrayObject`: the size follows the header, and the
        // elements follow the capacity.
        ::std::size_t size = 0;
        ::std::memcpy(&size, bytes_at(o, sizeof(Object)), sizeof(size));
        return {reinterpret_cast<Obj *>(o.bits + sizeof(Object) +
                                        2 * sizeof(::std::size_t)),
                size};
    }
    case kTagThunk:
        return {as<ThunkObject>(o)->slots, 2};
    case kTagTask:
    case kTagRef:
        return {&as<RefObject>(o)->value, 1};
    default:
        return {nullptr, 0};
    }
}

// Removes one reference; true when it was the last one.
bool drop_reference(Obj o) noexcept {
    if (is_null(o) || lean_is_scalar(o)) {
        return false;
    }
    const ::std::int32_t rc = rc_load(o);
    if (rc > 1) {
        rc_store(o, rc - 1);
        return false;
    }
    if (rc < 0) {
        return __atomic_fetch_add(&header(o)->m_rc, 1, __ATOMIC_ACQ_REL) == -1;
    }
    return rc == 1;
}

// Adds the dead object `o` to the list `head`, linked through the first field
// of each object. The object in that field loses its reference here, and is the
// next one to add when it is dead too. Objects without fields are freed.
void retire(Obj o, Obj &head) noexcept {
    for (;;) {
        const Slots s = slots(o);
        if (s.size == 0) {
            if (header(o)->m_tag == kTagExternal) {
                const ExternalObject *const e = as<ExternalObject>(o);
                e->cls->finalize(e->data);
            }
            lean_free_object(o);
            return;
        }
        const Obj first = ::std::exchange(s.data[0], head);
        head = o;
        if (!drop_reference(first)) {
            return;
        }
        o = first;
    }
}

} // namespace

void inc_ref_shared(Obj o, ::std::size_t n) noexcept {
    if (n > INT_MAX / 2 ||
        __atomic_fetch_sub(&header(o)->m_rc, static_cast<::std::int32_t>(n),
                           __ATOMIC_RELAXED) < INT_MIN / 2) {
        internal_panic("reference counter overflowed");
    }
}

void dec_ref_cold(Obj o) noexcept {
    if (!drop_reference(o)) {
        return;
    }
    Obj head = kNull;
    retire(o, head);
    while (!is_null(head)) {
        const Obj dead = head;
        const Slots s = slots(dead);
        head = s.data[0];
        for (::std::size_t i = 1; i < s.size; ++i) {
            if (drop_reference(s.data[i])) {
                retire(s.data[i], head);
            }
        }
        lean_free_object(dead);
    }
}

namespace {

// A stack of objects to visit.
class Pending {
  public:
    Pending() noexcept = default;
    Pending(const Pending &) = delete;
    Pending &operator=(const Pending &) = delete;
    ~Pending() { ::operator delete(data_); }

    void push(Obj o) noexcept {
        if (size_ == capacity_) {
            grow();
        }
        data_[size_++] = o;
    }
    [[nodiscard]] bool pop(Obj &o) noexcept {
        if (size_ == 0) {
            return false;
        }
        o = data_[--size_];
        return true;
    }

  private:
    void grow() noexcept {
        const ::std::size_t capacity = capacity_ == 0 ? 64 : 2 * capacity_;
        auto *const data = static_cast<Obj *>(
            ::operator new(capacity * sizeof(Obj), ::std::nothrow));
        if (data == nullptr) {
            out_of_memory();
        }
        if (size_ != 0) {
            ::std::memcpy(data, data_, size_ * sizeof(Obj));
        }
        ::operator delete(::std::exchange(data_, data));
        capacity_ = capacity;
    }

    Obj *data_ = nullptr;
    ::std::size_t size_ = 0;
    ::std::size_t capacity_ = 0;
};

// Replaces the count of every object reachable from `o`. The objects behind an
// object that already has a count of the new state have one too. `leave` takes
// the fields that keep another state.
template <class Skip, class Next, class Leave>
void mark(Obj o, Skip skip, Next next, Leave leave) noexcept {
    Pending pending;
    do {
        if (is_null(o) || lean_is_scalar(o)) {
            continue;
        }
        const ::std::int32_t rc = rc_load(o);
        if (skip(rc)) {
            continue;
        }
        rc_store(o, next(rc));
        const Slots s = slots(o);
        for (::std::size_t i = 0; i < s.size; ++i) {
            if (!leave(o, s.data[i])) {
                pending.push(s.data[i]);
            }
        }
    } while (pending.pop(o));
}

} // namespace

void lean_mark_mt(Obj o) noexcept {
    mark(
        o, [](::std::int32_t rc) { return rc <= 0; },
        [](::std::int32_t rc) { return -rc; }, [](Obj, Obj) { return false; });
}

void lean_mark_persistent(Obj o) noexcept {
    mark(
        o, [](::std::int32_t rc) { return rc == 0; },
        [](::std::int32_t) { return 0; },
        [](Obj owner, Obj field) {
            // A write to a reference and the evaluation of a thunk drop the
            // old field, which nothing could free with the count 0.
            const ::std::uint8_t tag = header(owner)->m_tag;
            if (tag != kTagRef && tag != kTagThunk) {
                return false;
            }
            lean_mark_mt(field);
            return true;
        });
}

/* Closures */

Obj alloc_closure(TailCall::Step entry, ::std::uint32_t arity,
                  ::std::uint32_t num_fixed) noexcept {
    const Obj o = alloc_object(sizeof(ClosureObject) + arity * sizeof(Obj),
                               kTagClosure, 0);
    ClosureObject *const c = as<ClosureObject>(o);
    c->entry = entry;
    c->arity = arity;
    c->num_fixed = num_fixed;
    return o;
}

namespace {

// Moves the fixed arguments of `f` to `out` and consumes `f`.
template <class Out> void take_fixed(Obj f, Out out) noexcept {
    const ::std::uint32_t n = as<ClosureObject>(f)->num_fixed;
    const Obj *const fixed = closure_args(f);
    const bool exclusive = lean_is_exclusive(f);
    for (::std::uint32_t i = 0; i < n; ++i) {
        if (!exclusive) {
            lean_inc(fixed[i]);
        }
        out(i, fixed[i]);
    }
    if (exclusive) {
        lean_free_object(f);
    } else {
        lean_dec_ref(f);
    }
}

// Makes the call of `f` with all its arguments the next step.
void saturate(TailCall &call, Obj f, const Obj *args,
              ::std::size_t n) noexcept {
    const ClosureObject *const c = as<ClosureObject>(f);
    const TailCall::Step entry = c->entry;
    const ::std::size_t fixed = c->num_fixed;
    if (fixed + n > TailCall::kMaxArgs) {
        // The arguments are the fields of a closure object with no entry.
        const auto total = static_cast<::std::uint32_t>(fixed + n);
        const Obj all = alloc_closure(nullptr, total, total);
        take_fixed(f, [all](::std::uint32_t i, Obj a) {
            lean_closure_set(all, i, a);
        });
        ::std::memcpy(closure_args(all) + fixed, args, n * sizeof(Obj));
        call.args[0] = all.bits;
    } else {
        take_fixed(
            f, [&call](::std::uint32_t i, Obj a) { call.args[i] = a.bits; });
        for (::std::size_t i = 0; i < n; ++i) {
            call.args[fixed + i] = args[i].bits;
        }
    }
    call.next = entry;
}

} // namespace

void tail_apply(TailCall &call, Obj f, const Obj *args,
                ::std::size_t n) noexcept {
    for (;;) {
        if (lean_is_scalar(f)) {
            // An erased proof.
            for (::std::size_t i = 0; i < n; ++i) {
                lean_dec(args[i]);
            }
            finish(call, f);
            return;
        }
        const ::std::uint32_t arity = as<ClosureObject>(f)->arity;
        const ::std::uint32_t fixed = as<ClosureObject>(f)->num_fixed;
        const ::std::size_t missing = arity - fixed;
        if (n == missing) {
            saturate(call, f, args, n);
            return;
        }
        if (n < missing) {
            const auto now_fixed = static_cast<::std::uint32_t>(fixed + n);
            if (lean_is_exclusive(f)) {
                as<ClosureObject>(f)->num_fixed = now_fixed;
            } else {
                const Obj copy = alloc_closure(as<ClosureObject>(f)->entry,
                                               arity, now_fixed);
                take_fixed(f, [copy](::std::uint32_t i, Obj a) {
                    lean_closure_set(copy, i, a);
                });
                f = copy;
            }
            ::std::memcpy(closure_args(f) + fixed, args, n * sizeof(Obj));
            finish(call, f);
            return;
        }
        f = apply(f, args, missing);
        args += missing;
        n -= missing;
    }
}

Obj apply(Obj f, const Obj *args, ::std::size_t n) noexcept {
    TailCall call;
    call.next = nullptr;
    tail_apply(call, f, args, n);
    run(call);
    return arg<Obj>(call, 0);
}

/* Thunks and tasks */

Obj lean_mk_thunk(Obj closure) noexcept {
    const Obj o = alloc_object(sizeof(ThunkObject), kTagThunk, 0);
    as<ThunkObject>(o)->value() = kNull;
    as<ThunkObject>(o)->closure() = closure;
    return o;
}

Obj lean_thunk_pure(Obj v) noexcept {
    const Obj o = alloc_object(sizeof(ThunkObject), kTagThunk, 0);
    as<ThunkObject>(o)->value() = v;
    as<ThunkObject>(o)->closure() = kNull;
    return o;
}

Obj lean_thunk_get(Obj t) noexcept {
    ThunkObject *const thunk = as<ThunkObject>(t);
    const Obj known{__atomic_load_n(&thunk->value().bits, __ATOMIC_ACQUIRE)};
    if (!is_null(known)) {
        return known;
    }
    const Obj closure{
        __atomic_exchange_n(&thunk->closure().bits, 0U, __ATOMIC_ACQ_REL)};
    if (!is_null(closure)) {
        const Obj v = apply(closure, {lean_box(0)});
        if (!is_single_threaded(t)) {
            lean_mark_mt(v);
        }
        __atomic_store_n(&thunk->value().bits, v.bits, __ATOMIC_RELEASE);
        return v;
    }
    if (is_single_threaded(t)) {
        internal_panic("thunk forced while it is being evaluated");
    }
    // Another thread evaluates the closure.
    for (;;) {
        const Obj v{__atomic_load_n(&thunk->value().bits, __ATOMIC_ACQUIRE)};
        if (!is_null(v)) {
            return v;
        }
        ::std::this_thread::yield();
    }
}

Obj lean_thunk_get_own(Obj t) noexcept {
    const Obj v = lean_thunk_get(t);
    lean_inc(v);
    return v;
}

Obj lean_task_pure(Obj v) noexcept {
    const Obj o = alloc_object(sizeof(RefObject), kTagTask, 0);
    as<RefObject>(o)->value = v;
    return o;
}

Obj lean_task_get_own(Obj t) noexcept {
    const Obj v = as<RefObject>(t)->value;
    lean_inc(v);
    lean_dec(t);
    return v;
}

} // namespace rt
} // namespace abi1
} // namespace leanfran
