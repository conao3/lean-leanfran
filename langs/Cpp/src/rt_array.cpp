// `Array`, `ByteArray` and `FloatArray`.

#include "leanfran/detail/array.hpp"

#include "leanfran/detail/string.hpp"

#include <algorithm>

namespace leanfran {
inline namespace abi1 {
namespace rt {

namespace {

::std::size_t block_size(::std::size_t capacity,
                         ::std::size_t elem_size) noexcept {
    ::std::size_t size = 0;
    if (__builtin_mul_overflow(capacity, elem_size, &size) ||
        __builtin_add_overflow(size, sizeof(ArrayObject), &size)) {
        out_of_memory();
    }
    return size;
}

::std::size_t grown(::std::size_t capacity) noexcept {
    return capacity < 4 ? 4 : 2 * capacity;
}

// The value of a natural number, at most `limit`. Consumes `n`.
::std::size_t take_at_most(Obj n, ::std::size_t limit) noexcept {
    if (lean_is_scalar(n)) {
        return ::std::min(lean_unbox(n), limit);
    }
    lean_dec(n);
    return limit;
}

::std::size_t capacity_of(Obj capacity) noexcept {
    if (!lean_is_scalar(capacity)) {
        out_of_memory();
    }
    return lean_unbox(capacity);
}

constexpr ::std::string_view kOutOfBounds = "Error: index out of bounds";

} // namespace

/* Array */

Obj alloc_array(::std::size_t size, ::std::size_t capacity) noexcept {
    const Obj r = alloc_object(block_size(capacity, sizeof(Obj)), kTagArray, 0);
    as<ArrayObject>(r)->size = size;
    as<ArrayObject>(r)->capacity = capacity;
    return r;
}

Obj copy_array(Obj a, ::std::size_t capacity) noexcept {
    const ::std::size_t size = array_size(a);
    const Obj r = alloc_array(size, capacity);
    header(r)->m_other = header(a)->m_other;
    if (size != 0) {
        ::std::memcpy(array_data(r), array_data(a), size * sizeof(Obj));
    }
    if (lean_is_exclusive(a)) {
        lean_free_object(a);
    } else {
        for (::std::size_t i = 0; i < size; ++i) {
            lean_inc(array_data(r)[i]);
        }
        lean_dec_ref(a);
    }
    return r;
}

Obj lean_mk_empty_array_with_capacity(Obj capacity) noexcept {
    return alloc_array(0, capacity_of(capacity));
}

Obj lean_mk_array(Obj n, Obj v) noexcept {
    const ::std::size_t size = capacity_of(n);
    const Obj r = alloc_array(size, size);
    ::std::fill_n(array_data(r), size, v);
    if (size == 0) {
        lean_dec(v);
    } else {
        lean_inc_n(v, size - 1);
    }
    return r;
}

Obj lean_array_mk(Obj list) noexcept {
    ::std::size_t size = 0;
    for (Obj l = list; !lean_is_scalar(l); l = lean_ctor_get(l, 1)) {
        ++size;
    }
    const Obj r = alloc_array(size, size);
    Obj *out = array_data(r);
    for (Obj l = list; !lean_is_scalar(l); l = lean_ctor_get(l, 1)) {
        *out = lean_ctor_get(l, 0);
        lean_inc(*out);
        ++out;
    }
    lean_dec(list);
    return r;
}

Obj lean_array_to_list(Obj a) noexcept {
    Obj r = lean_box(0);
    for (::std::size_t i = array_size(a); i != 0; --i) {
        r = mk_ctor2(1, lean_array_uget(a, i - 1), r);
    }
    lean_dec(a);
    return r;
}

Obj array_get_panic(Obj default_value) noexcept {
    report_panic(kOutOfBounds);
    return default_value;
}
Obj array_set_panic(Obj a, Obj v) noexcept {
    report_panic(kOutOfBounds);
    lean_dec(v);
    return a;
}

Obj lean_array_push(Obj a, Obj v) noexcept {
    const ::std::size_t size = array_size(a);
    const ::std::size_t capacity = array_capacity(a);
    const Obj r =
        size < capacity ? array_exclusive(a) : copy_array(a, grown(capacity));
    array_data(r)[size] = v;
    as<ArrayObject>(r)->size = size + 1;
    return r;
}

Obj lean_array_pop(Obj a) noexcept {
    const Obj r = array_exclusive(a);
    if (const ::std::size_t size = array_size(r); size != 0) {
        as<ArrayObject>(r)->size = size - 1;
        lean_dec(array_data(r)[size - 1]);
    }
    return r;
}

Obj lean_array_fswap(Obj a, Obj i, Obj j) noexcept {
    const Obj r = array_exclusive(a);
    ::std::swap(array_data(r)[lean_unbox(i)], array_data(r)[lean_unbox(j)]);
    return r;
}
Obj lean_array_swap(Obj a, Obj i, Obj j) noexcept {
    return in_bounds(a, i) && in_bounds(a, j) ? lean_array_fswap(a, i, j) : a;
}

Obj lean_array_mark_linear(Obj a) noexcept {
    const Obj r = array_exclusive(a);
    header(r)->m_other |= kLinearMark;
    return r;
}
Obj lean_array_propagate_mark(Obj src, Obj dst) noexcept {
    return (header(src)->m_other & kLinearMark) != 0
               ? lean_array_mark_linear(dst)
               : dst;
}

/* Scalar arrays */

Obj alloc_sarray(::std::uint8_t elem_size, ::std::size_t size,
                 ::std::size_t capacity) noexcept {
    const Obj r = alloc_object(block_size(capacity, elem_size), kTagScalarArray,
                               elem_size);
    as<ArrayObject>(r)->size = size;
    as<ArrayObject>(r)->capacity = capacity;
    return r;
}

Obj copy_sarray(Obj a, ::std::size_t capacity) noexcept {
    const ::std::size_t size = array_size(a);
    const ::std::size_t elem_size = sarray_elem_size(a);
    const Obj r =
        alloc_sarray(static_cast<::std::uint8_t>(elem_size), size, capacity);
    header(r)->m_other = header(a)->m_other;
    if (size != 0) {
        ::std::memcpy(byte_data(r), byte_data(a), size * elem_size);
    }
    lean_dec(a);
    return r;
}

Obj sarray_grow(Obj a) noexcept {
    const ::std::size_t capacity = array_capacity(a);
    return array_size(a) < capacity ? sarray_exclusive(a)
                                    : copy_sarray(a, grown(capacity));
}

::std::uint8_t lean_sarray_dec_eq(Obj a, Obj b) noexcept {
    if (same(a, b)) {
        return 1;
    }
    const ::std::size_t size = array_size(a);
    return size == array_size(b) &&
                   (size == 0 || ::std::memcmp(byte_data(a), byte_data(b),
                                               size * sarray_elem_size(a)) == 0)
               ? 1
               : 0;
}

Obj lean_sarray_mark_linear(Obj a) noexcept {
    const Obj r = sarray_exclusive(a);
    header(r)->m_other |= kLinearMark;
    return r;
}
Obj lean_sarray_propagate_mark(Obj src, Obj dst) noexcept {
    return (header(src)->m_other & kLinearMark) != 0
               ? lean_sarray_mark_linear(dst)
               : dst;
}

/* ByteArray */

Obj mk_byte_array(::std::string_view bytes) noexcept {
    const Obj r = alloc_sarray(1, bytes.size(), bytes.size());
    if (!bytes.empty()) {
        ::std::memcpy(byte_data(r), bytes.data(), bytes.size());
    }
    return r;
}

Obj lean_byte_array_mk(Obj array) noexcept {
    const ::std::size_t size = array_size(array);
    const Obj r = alloc_sarray(1, size, size);
    for (::std::size_t i = 0; i < size; ++i) {
        byte_data(r)[i] =
            static_cast<::std::uint8_t>(lean_unbox(array_data(array)[i]));
    }
    lean_dec(array);
    return r;
}

Obj lean_byte_array_data(Obj a) noexcept {
    const ::std::size_t size = array_size(a);
    const Obj r = alloc_array(size, size);
    for (::std::size_t i = 0; i < size; ++i) {
        array_data(r)[i] = lean_box(byte_data(a)[i]);
    }
    lean_dec(a);
    return r;
}

Obj lean_mk_empty_byte_array(Obj capacity) noexcept {
    return alloc_sarray(1, 0, capacity_of(capacity));
}

::std::uint64_t lean_byte_array_hash(Obj a) noexcept {
    return hash_bytes(bytes_view(a), 11);
}

Obj lean_byte_array_push(Obj a, ::std::uint8_t v) noexcept {
    const Obj r = sarray_grow(a);
    byte_data(r)[as<ArrayObject>(r)->size++] = v;
    return r;
}

Obj lean_byte_array_copy_slice(Obj src, Obj src_off, Obj dst, Obj dst_off,
                               Obj len, ::std::uint8_t exact) noexcept {
    const ::std::size_t src_size = array_size(src);
    const ::std::size_t dst_size = array_size(dst);
    const ::std::size_t from = take_at_most(src_off, src_size);
    const ::std::size_t to = take_at_most(dst_off, dst_size);
    const ::std::size_t n = take_at_most(len, src_size - from);
    if (n == 0) {
        return dst;
    }
    const ::std::size_t size = ::std::max(dst_size, to + n);
    const ::std::size_t capacity = array_capacity(dst);
    Obj r = dst;
    if (size > capacity) {
        r = copy_sarray(dst,
                        exact != 0 ? size : ::std::max(size, 2 * capacity));
    } else {
        r = sarray_exclusive(dst);
    }
    as<ArrayObject>(r)->size = size;
    ::std::memmove(byte_data(r) + to, byte_data(src) + from, n);
    return r;
}

::std::uint8_t lean_byteslice_beq(Obj a, Obj b) noexcept {
    // A slice is a byte array, the start and the end.
    const auto view = [](Obj s) {
        const ::std::size_t begin = lean_unbox(lean_ctor_get(s, 1));
        const ::std::size_t end = lean_unbox(lean_ctor_get(s, 2));
        return bytes_view(lean_ctor_get(s, 0)).substr(begin, end - begin);
    };
    return view(a) == view(b) ? 1 : 0;
}

/* FloatArray */

Obj lean_float_array_mk(Obj array) noexcept {
    const ::std::size_t size = array_size(array);
    const Obj r = alloc_sarray(sizeof(double), size, size);
    for (::std::size_t i = 0; i < size; ++i) {
        float_data(r)[i] = lean_unbox_float(array_data(array)[i]);
    }
    lean_dec(array);
    return r;
}

Obj lean_float_array_data(Obj a) noexcept {
    const ::std::size_t size = array_size(a);
    const Obj r = alloc_array(size, size);
    for (::std::size_t i = 0; i < size; ++i) {
        array_data(r)[i] = lean_box_float(float_data(a)[i]);
    }
    lean_dec(a);
    return r;
}

Obj lean_mk_empty_float_array(Obj capacity) noexcept {
    return alloc_sarray(sizeof(double), 0, capacity_of(capacity));
}

Obj lean_float_array_push(Obj a, double v) noexcept {
    const Obj r = sarray_grow(a);
    float_data(r)[as<ArrayObject>(r)->size++] = v;
    return r;
}

} // namespace rt
} // namespace abi1
} // namespace leanfran
