#ifndef LEANFRAN_CPP_DETAIL_OBJECT_HPP
#define LEANFRAN_CPP_DETAIL_OBJECT_HPP

// Object model of the generated code: object layouts, allocation, reference
// counts, constructor objects and boxed scalars.
//
// A value is one word: a boxed scalar `(n << 1) | 1`, or the address of an
// object. The reference count of an object has three states:
//   m_rc > 0   owned by one thread; `m_rc == 1` allows updates in place,
//   m_rc < 0   shared between threads, the negated count is updated atomically,
//   m_rc == 0  reachable from the static of an IR constant and never freed.

#include "leanfran/detail/bignum_api.hpp"
#include "leanfran/detail/panic.hpp"

#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <utility>

namespace leanfran {
inline namespace abi1 {
namespace rt {

struct Obj {
    ::std::uintptr_t bits;
};

static_assert(sizeof(Obj) == sizeof(void *) &&
              ::std::is_trivially_copyable_v<Obj>);

struct alignas(8) Object {
    ::std::int32_t m_rc;
    ::std::uint16_t m_cs_sz;
    ::std::uint8_t m_other;
    ::std::uint8_t m_tag;
};

static_assert(sizeof(Object) == 8);

inline constexpr ::std::uint8_t kMaxCtorTag = 243;
inline constexpr ::std::uint8_t kTagClosure = 245;
inline constexpr ::std::uint8_t kTagArray = 246;
inline constexpr ::std::uint8_t kTagScalarArray = 248;
inline constexpr ::std::uint8_t kTagString = 249;
inline constexpr ::std::uint8_t kTagBignum = 250;
inline constexpr ::std::uint8_t kTagThunk = 251;
inline constexpr ::std::uint8_t kTagTask = 252;
inline constexpr ::std::uint8_t kTagRef = 253;
inline constexpr ::std::uint8_t kTagExternal = 254;

// Mark of a linear array, scalar array or string in `m_other`.
inline constexpr ::std::uint8_t kLinearMark = 0x80;

struct BignumObject {
    Object header;
    bignum::BigInt value;
};

// The value and the closure, one of which is null. They are an array because
// the traversals of the fields of an object use a pointer to the first one.
struct ThunkObject {
    Object header;
    Obj slots[2];

    [[nodiscard]] Obj &value() noexcept { return slots[0]; }
    [[nodiscard]] Obj &closure() noexcept { return slots[1]; }
};

// The layout of `ST.Ref` and of a finished `Task`.
struct RefObject {
    Object header;
    Obj value;
};

struct ExternalClass {
    void (*finalize)(void *) noexcept;
};

struct ExternalObject {
    Object header;
    const ExternalClass *cls;
    void *data;
};

/* Representation */

inline constexpr Obj kNull{0};

[[nodiscard]] inline bool same(Obj a, Obj b) noexcept {
    return a.bits == b.bits;
}
[[nodiscard]] inline bool is_null(Obj o) noexcept { return o.bits == 0; }
[[nodiscard]] inline bool lean_is_scalar(Obj o) noexcept {
    return (o.bits & 1U) != 0;
}
[[nodiscard]] inline Obj lean_box(::std::size_t n) noexcept {
    return Obj{(n << 1U) | 1U};
}
[[nodiscard]] inline ::std::size_t lean_unbox(Obj o) noexcept {
    return o.bits >> 1U;
}

template <class T> [[nodiscard]] inline T *as(Obj o) noexcept {
    return reinterpret_cast<T *>(o.bits);
}
[[nodiscard]] inline Object *header(Obj o) noexcept { return as<Object>(o); }
[[nodiscard]] inline Obj from_ptr(void *p) noexcept {
    return Obj{reinterpret_cast<::std::uintptr_t>(p)};
}
[[nodiscard]] inline ::std::byte *bytes_at(Obj o,
                                           ::std::size_t offset) noexcept {
    return reinterpret_cast<::std::byte *>(o.bits + offset);
}

/* Allocation */

// A block with an initialized header whose count is 1.
[[nodiscard]] Obj alloc_object(::std::size_t size, ::std::uint8_t tag,
                               ::std::uint8_t other) noexcept;
// Frees the block of `o` and the C++ value inside it, but not its fields.
void lean_free_object(Obj o) noexcept;

inline void lean_del_object(Obj o) noexcept {
    if (!lean_is_scalar(o)) {
        lean_free_object(o);
    }
}

/* Reference counts */

[[nodiscard]] inline ::std::int32_t rc_load(Obj o) noexcept {
    return __atomic_load_n(&header(o)->m_rc, __ATOMIC_RELAXED);
}
inline void rc_store(Obj o, ::std::int32_t rc) noexcept {
    __atomic_store_n(&header(o)->m_rc, rc, __ATOMIC_RELAXED);
}

void inc_ref_shared(Obj o, ::std::size_t n) noexcept;
void dec_ref_cold(Obj o) noexcept;

inline void lean_inc_ref_n(Obj o, ::std::size_t n) noexcept {
    const ::std::int32_t rc = rc_load(o);
    if (rc > 0) {
        if (n > static_cast<::std::size_t>(INT_MAX - rc)) {
            internal_panic("reference counter overflowed");
        }
        rc_store(o, rc + static_cast<::std::int32_t>(n));
    } else if (rc != 0) {
        inc_ref_shared(o, n);
    }
}
inline void lean_inc_ref(Obj o) noexcept { lean_inc_ref_n(o, 1); }
inline void lean_inc_n(Obj o, ::std::size_t n) noexcept {
    if (!lean_is_scalar(o)) {
        lean_inc_ref_n(o, n);
    }
}
inline void lean_inc(Obj o) noexcept { lean_inc_n(o, 1); }
inline void lean_dec_ref(Obj o) noexcept {
    const ::std::int32_t rc = rc_load(o);
    if (rc > 1) {
        rc_store(o, rc - 1);
    } else if (rc != 0) {
        dec_ref_cold(o);
    }
}
inline void lean_dec(Obj o) noexcept {
    if (!lean_is_scalar(o)) {
        lean_dec_ref(o);
    }
}

[[nodiscard]] inline bool is_single_threaded(Obj o) noexcept {
    return rc_load(o) > 0;
}
[[nodiscard]] inline bool lean_is_exclusive(Obj o) noexcept {
    return !lean_is_scalar(o) && rc_load(o) == 1;
}
[[nodiscard]] inline ::std::uint8_t lean_is_exclusive_obj(Obj o) noexcept {
    return lean_is_exclusive(o) ? 1 : 0;
}

// Marks every object reachable from `o` as shared between threads.
void lean_mark_mt(Obj o) noexcept;
// Marks every object reachable from `o` as part of a static graph. The objects
// behind a reference or a thunk, which can be replaced, are only marked as
// shared, so that the last owner frees them.
void lean_mark_persistent(Obj o) noexcept;

inline Obj persistent(Obj o) noexcept {
    lean_mark_persistent(o);
    return o;
}

/* Constructor objects */

[[nodiscard]] inline ::std::uint32_t lean_obj_tag(Obj o) noexcept {
    return lean_is_scalar(o) ? static_cast<::std::uint32_t>(lean_unbox(o))
                             : ::std::uint32_t{header(o)->m_tag};
}
[[nodiscard]] inline Obj lean_obj_tag_nat(Obj o) noexcept {
    return lean_box(lean_obj_tag(o));
}
[[nodiscard]] inline Obj *ctor_fields(Obj o) noexcept {
    return reinterpret_cast<Obj *>(o.bits + sizeof(Object));
}

// The object fields are left for `lean_ctor_set`; the scalar area is zeroed.
[[nodiscard]] Obj lean_alloc_ctor(::std::uint32_t tag, ::std::uint32_t num_objs,
                                  ::std::size_t scalar_size) noexcept;

[[nodiscard]] inline Obj lean_ctor_get(Obj o, ::std::uint32_t i) noexcept {
    return ctor_fields(o)[i];
}
inline void lean_ctor_set(Obj o, ::std::uint32_t i, Obj v) noexcept {
    ctor_fields(o)[i] = v;
}
inline void lean_ctor_set_tag(Obj o, ::std::uint8_t tag) noexcept {
    header(o)->m_tag = tag;
}

// Reads and writes a scalar at `offset` bytes from the first field.
template <class T>
[[nodiscard]] inline T ctor_scalar(Obj o, ::std::size_t offset) noexcept {
    static_assert(::std::is_arithmetic_v<T>);
    T v;
    ::std::memcpy(&v, bytes_at(o, sizeof(Object) + offset), sizeof(T));
    return v;
}
template <class T>
inline void set_ctor_scalar(Obj o, ::std::size_t offset,
                            ::std::type_identity_t<T> v) noexcept {
    static_assert(::std::is_arithmetic_v<T>);
    ::std::memcpy(bytes_at(o, sizeof(Object) + offset), &v, sizeof(T));
}

// `reset`: the block of `o` without its fields when nothing else refers to it,
// otherwise `box(0)`. Consumes `o`.
[[nodiscard]] inline Obj reset(Obj o, ::std::uint32_t num_objs) noexcept {
    if (lean_is_exclusive(o)) {
        for (::std::uint32_t i = 0; i < num_objs; ++i) {
            lean_dec(lean_ctor_get(o, i));
            lean_ctor_set(o, i, lean_box(0));
        }
        return o;
    }
    lean_dec(o);
    return lean_box(0);
}

// `reuse`: the block that `reset` returned, or a new one.
[[nodiscard]] inline Obj reuse(Obj block, ::std::uint8_t tag,
                               ::std::uint32_t num_objs,
                               ::std::size_t scalar_size) noexcept {
    if (lean_is_scalar(block)) {
        return lean_alloc_ctor(tag, num_objs, scalar_size);
    }
    lean_ctor_set_tag(block, tag);
    return block;
}

[[nodiscard]] inline Obj mk_ctor1(::std::uint32_t tag, Obj a) noexcept {
    const Obj r = lean_alloc_ctor(tag, 1, 0);
    lean_ctor_set(r, 0, a);
    return r;
}
[[nodiscard]] inline Obj mk_ctor2(::std::uint32_t tag, Obj a, Obj b) noexcept {
    const Obj r = lean_alloc_ctor(tag, 2, 0);
    lean_ctor_set(r, 0, a);
    lean_ctor_set(r, 1, b);
    return r;
}

/* Boxed scalars */

template <class T> [[nodiscard]] inline Obj box_scalar(T v) noexcept {
    const Obj r = lean_alloc_ctor(0, 0, sizeof(T));
    set_ctor_scalar<T>(r, 0, v);
    return r;
}

[[nodiscard]] inline Obj lean_box_uint32(::std::uint32_t v) noexcept {
    return lean_box(v);
}
[[nodiscard]] inline Obj lean_box_uint64(::std::uint64_t v) noexcept {
    return box_scalar(v);
}
[[nodiscard]] inline Obj lean_box_usize(::std::size_t v) noexcept {
    return box_scalar(v);
}
[[nodiscard]] inline Obj lean_box_float(double v) noexcept {
    return box_scalar(v);
}
[[nodiscard]] inline Obj lean_box_float32(float v) noexcept {
    return box_scalar(v);
}
[[nodiscard]] inline ::std::uint32_t lean_unbox_uint32(Obj o) noexcept {
    return static_cast<::std::uint32_t>(lean_unbox(o));
}
[[nodiscard]] inline ::std::uint64_t lean_unbox_uint64(Obj o) noexcept {
    return ctor_scalar<::std::uint64_t>(o, 0);
}
[[nodiscard]] inline ::std::size_t lean_unbox_usize(Obj o) noexcept {
    return ctor_scalar<::std::size_t>(o, 0);
}
[[nodiscard]] inline double lean_unbox_float(Obj o) noexcept {
    return ctor_scalar<double>(o, 0);
}
[[nodiscard]] inline float lean_unbox_float32(Obj o) noexcept {
    return ctor_scalar<float>(o, 0);
}

/* Big numbers and external objects */

[[nodiscard]] Obj alloc_bignum(bignum::BigInt &&v) noexcept;
[[nodiscard]] inline const bignum::BigInt &bignum_value(Obj o) noexcept {
    return as<BignumObject>(o)->value;
}

[[nodiscard]] Obj lean_alloc_external(const ExternalClass *cls,
                                      void *data) noexcept;
[[nodiscard]] inline void *lean_get_external_data(Obj o) noexcept {
    return as<ExternalObject>(o)->data;
}

/* The guard of public functions */

// The only owner of one reference. Generated public functions keep every
// converted argument and result in a guard, so that an exception of a
// conversion releases them.
class Owned {
  public:
    Owned() noexcept = default;
    explicit Owned(Obj o) noexcept : obj_(o) {}
    Owned(Owned &&other) noexcept : obj_(other.release()) {}
    Owned &operator=(Owned &&other) noexcept {
        if (this != &other) {
            lean_dec(::std::exchange(obj_, other.release()));
        }
        return *this;
    }
    Owned(const Owned &) = delete;
    Owned &operator=(const Owned &) = delete;
    ~Owned() { lean_dec(obj_); }

    // The object, borrowed.
    [[nodiscard]] Obj get() const noexcept { return obj_; }
    // The object, with its reference.
    [[nodiscard]] Obj release() noexcept {
        return ::std::exchange(obj_, lean_box(0));
    }

  private:
    Obj obj_ = lean_box(0);
};

} // namespace rt
} // namespace abi1
} // namespace leanfran

#endif
