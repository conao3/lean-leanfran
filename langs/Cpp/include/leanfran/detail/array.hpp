#ifndef LEANFRAN_CPP_DETAIL_ARRAY_HPP
#define LEANFRAN_CPP_DETAIL_ARRAY_HPP

// `Array`, `ByteArray` and `FloatArray`. Writes consume the array and update it
// in place when it has one owner; reads borrow it. Positions are borrowed.

#include "leanfran/detail/object.hpp"

namespace leanfran {
inline namespace abi1 {
namespace rt {

// The layout of all arrays. The size of an element of a scalar array is in
// `m_other`.
struct ArrayObject {
    Object header;
    ::std::size_t size;
    ::std::size_t capacity;
};

[[nodiscard]] inline ::std::size_t array_size(Obj a) noexcept {
    return as<ArrayObject>(a)->size;
}
[[nodiscard]] inline ::std::size_t array_capacity(Obj a) noexcept {
    return as<ArrayObject>(a)->capacity;
}
[[nodiscard]] inline Obj *array_data(Obj a) noexcept {
    return reinterpret_cast<Obj *>(a.bits + sizeof(ArrayObject));
}
[[nodiscard]] inline ::std::uint8_t *byte_data(Obj a) noexcept {
    return reinterpret_cast<::std::uint8_t *>(a.bits + sizeof(ArrayObject));
}
[[nodiscard]] inline double *float_data(Obj a) noexcept {
    return reinterpret_cast<double *>(a.bits + sizeof(ArrayObject));
}

/* Array */

[[nodiscard]] Obj alloc_array(::std::size_t size,
                              ::std::size_t capacity) noexcept;
// An array with the elements of `a` and one owner. Consumes `a`.
[[nodiscard]] Obj copy_array(Obj a, ::std::size_t capacity) noexcept;
[[nodiscard]] inline Obj array_exclusive(Obj a) noexcept {
    return lean_is_exclusive(a) ? a : copy_array(a, array_capacity(a));
}

[[nodiscard]] Obj lean_mk_empty_array_with_capacity(Obj capacity) noexcept;
// Consumes `n` and `v`.
[[nodiscard]] Obj lean_mk_array(Obj n, Obj v) noexcept;
// Consumes the list.
[[nodiscard]] Obj lean_array_mk(Obj list) noexcept;
[[nodiscard]] Obj lean_array_to_list(Obj a) noexcept;

[[nodiscard]] inline ::std::size_t lean_array_size(Obj a) noexcept {
    return array_size(a);
}
[[nodiscard]] inline Obj lean_array_get_size(Obj a) noexcept {
    return lean_box(array_size(a));
}
[[nodiscard]] inline bool in_bounds(Obj a, Obj i) noexcept {
    return lean_is_scalar(i) && lean_unbox(i) < array_size(a);
}
[[nodiscard]] inline Obj lean_array_uget_borrowed(Obj a,
                                                  ::std::size_t i) noexcept {
    return array_data(a)[i];
}
[[nodiscard]] inline Obj lean_array_uget(Obj a, ::std::size_t i) noexcept {
    const Obj r = array_data(a)[i];
    lean_inc(r);
    return r;
}
[[nodiscard]] inline Obj lean_array_fget_borrowed(Obj a, Obj i) noexcept {
    return lean_array_uget_borrowed(a, lean_unbox(i));
}
[[nodiscard]] inline Obj lean_array_fget(Obj a, Obj i) noexcept {
    return lean_array_uget(a, lean_unbox(i));
}
// Report an index out of bounds. Consumes the value that it returns.
[[nodiscard]] Obj array_get_panic(Obj default_value) noexcept;
[[nodiscard]] Obj array_set_panic(Obj a, Obj v) noexcept;

[[nodiscard]] inline Obj lean_array_get(Obj default_value, Obj a,
                                        Obj i) noexcept {
    if (in_bounds(a, i)) {
        return lean_array_fget(a, i);
    }
    lean_inc(default_value);
    return array_get_panic(default_value);
}
// The default value of the caller keeps the borrowed result alive.
[[nodiscard]] inline Obj lean_array_get_borrowed(Obj default_value, Obj a,
                                                 Obj i) noexcept {
    return in_bounds(a, i) ? lean_array_fget_borrowed(a, i)
                           : array_get_panic(default_value);
}
[[nodiscard]] inline Obj lean_array_uset(Obj a, ::std::size_t i,
                                         Obj v) noexcept {
    const Obj r = array_exclusive(a);
    lean_dec(::std::exchange(array_data(r)[i], v));
    return r;
}
[[nodiscard]] inline Obj lean_array_fset(Obj a, Obj i, Obj v) noexcept {
    return lean_array_uset(a, lean_unbox(i), v);
}
[[nodiscard]] inline Obj lean_array_set(Obj a, Obj i, Obj v) noexcept {
    return in_bounds(a, i) ? lean_array_fset(a, i, v) : array_set_panic(a, v);
}
[[nodiscard]] Obj lean_array_push(Obj a, Obj v) noexcept;
[[nodiscard]] Obj lean_array_pop(Obj a) noexcept;
[[nodiscard]] Obj lean_array_fswap(Obj a, Obj i, Obj j) noexcept;
[[nodiscard]] Obj lean_array_swap(Obj a, Obj i, Obj j) noexcept;
[[nodiscard]] Obj lean_array_mark_linear(Obj a) noexcept;
// Consumes `dst`.
[[nodiscard]] Obj lean_array_propagate_mark(Obj src, Obj dst) noexcept;

/* Scalar arrays */

[[nodiscard]] Obj alloc_sarray(::std::uint8_t elem_size, ::std::size_t size,
                               ::std::size_t capacity) noexcept;
[[nodiscard]] inline ::std::size_t sarray_elem_size(Obj a) noexcept {
    return header(a)->m_other & (kLinearMark - 1U);
}
[[nodiscard]] Obj copy_sarray(Obj a, ::std::size_t capacity) noexcept;
[[nodiscard]] inline Obj sarray_exclusive(Obj a) noexcept {
    return lean_is_exclusive(a) ? a : copy_sarray(a, array_capacity(a));
}
// Room for one more element, with one owner.
[[nodiscard]] Obj sarray_grow(Obj a) noexcept;
[[nodiscard]] inline ::std::size_t lean_sarray_size(Obj a) noexcept {
    return array_size(a);
}
[[nodiscard]] ::std::uint8_t lean_sarray_dec_eq(Obj a, Obj b) noexcept;
[[nodiscard]] Obj lean_sarray_mark_linear(Obj a) noexcept;
// Consumes `dst`.
[[nodiscard]] Obj lean_sarray_propagate_mark(Obj src, Obj dst) noexcept;

/* ByteArray */

[[nodiscard]] inline ::std::string_view bytes_view(Obj a) noexcept {
    return {reinterpret_cast<const char *>(byte_data(a)), array_size(a)};
}
[[nodiscard]] Obj mk_byte_array(::std::string_view bytes) noexcept;
[[nodiscard]] Obj lean_byte_array_mk(Obj array) noexcept;
[[nodiscard]] Obj lean_byte_array_data(Obj a) noexcept;
[[nodiscard]] Obj lean_mk_empty_byte_array(Obj capacity) noexcept;
[[nodiscard]] ::std::uint64_t lean_byte_array_hash(Obj a) noexcept;
[[nodiscard]] inline ::std::uint8_t lean_byte_array_dec_lt(Obj a,
                                                           Obj b) noexcept {
    return bytes_view(a) < bytes_view(b) ? 1 : 0;
}
// `compare` as the index of the constructor of `Ordering`.
[[nodiscard]] inline ::std::uint8_t lean_byte_array_compare(Obj a,
                                                            Obj b) noexcept {
    const int c = bytes_view(a).compare(bytes_view(b));
    return c < 0 ? 0 : (c == 0 ? 1 : 2);
}
[[nodiscard]] inline Obj lean_byte_array_size(Obj a) noexcept {
    return lean_box(array_size(a));
}
[[nodiscard]] inline ::std::uint8_t
lean_byte_array_uget(Obj a, ::std::size_t i) noexcept {
    return byte_data(a)[i];
}
[[nodiscard]] inline ::std::uint8_t lean_byte_array_fget(Obj a,
                                                         Obj i) noexcept {
    return byte_data(a)[lean_unbox(i)];
}
[[nodiscard]] inline ::std::uint8_t lean_byte_array_get(Obj a, Obj i) noexcept {
    return in_bounds(a, i) ? lean_byte_array_fget(a, i) : ::std::uint8_t{0};
}
[[nodiscard]] Obj lean_byte_array_push(Obj a, ::std::uint8_t v) noexcept;
[[nodiscard]] inline Obj lean_byte_array_uset(Obj a, ::std::size_t i,
                                              ::std::uint8_t v) noexcept {
    const Obj r = sarray_exclusive(a);
    byte_data(r)[i] = v;
    return r;
}
[[nodiscard]] inline Obj lean_byte_array_fset(Obj a, Obj i,
                                              ::std::uint8_t v) noexcept {
    return lean_byte_array_uset(a, lean_unbox(i), v);
}
[[nodiscard]] inline Obj lean_byte_array_set(Obj a, Obj i,
                                             ::std::uint8_t v) noexcept {
    return in_bounds(a, i) ? lean_byte_array_fset(a, i, v) : a;
}
// Borrows `src` and consumes the other arguments.
[[nodiscard]] Obj lean_byte_array_copy_slice(Obj src, Obj src_off, Obj dst,
                                             Obj dst_off, Obj len,
                                             ::std::uint8_t exact) noexcept;
[[nodiscard]] ::std::uint8_t lean_byteslice_beq(Obj a, Obj b) noexcept;

/* FloatArray */

[[nodiscard]] Obj lean_float_array_mk(Obj array) noexcept;
[[nodiscard]] Obj lean_float_array_data(Obj a) noexcept;
[[nodiscard]] Obj lean_mk_empty_float_array(Obj capacity) noexcept;
[[nodiscard]] inline Obj lean_float_array_size(Obj a) noexcept {
    return lean_box(array_size(a));
}
[[nodiscard]] inline double lean_float_array_uget(Obj a,
                                                  ::std::size_t i) noexcept {
    return float_data(a)[i];
}
[[nodiscard]] inline double lean_float_array_fget(Obj a, Obj i) noexcept {
    return float_data(a)[lean_unbox(i)];
}
[[nodiscard]] inline double lean_float_array_get(Obj a, Obj i) noexcept {
    return in_bounds(a, i) ? lean_float_array_fget(a, i) : 0.0;
}
[[nodiscard]] Obj lean_float_array_push(Obj a, double v) noexcept;
[[nodiscard]] inline Obj lean_float_array_uset(Obj a, ::std::size_t i,
                                               double v) noexcept {
    const Obj r = sarray_exclusive(a);
    float_data(r)[i] = v;
    return r;
}
[[nodiscard]] inline Obj lean_float_array_fset(Obj a, Obj i,
                                               double v) noexcept {
    return lean_float_array_uset(a, lean_unbox(i), v);
}
[[nodiscard]] inline Obj lean_float_array_set(Obj a, Obj i, double v) noexcept {
    return in_bounds(a, i) ? lean_float_array_fset(a, i, v) : a;
}

} // namespace rt
} // namespace abi1
} // namespace leanfran

#endif
