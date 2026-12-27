#ifndef LEANFRAN_CPP_DETAIL_STRING_HPP
#define LEANFRAN_CPP_DETAIL_STRING_HPP

// `String`: UTF-8 bytes, which may contain NUL, and the number of code points.
// A position is a byte offset. Arguments are borrowed unless a comment says
// otherwise.

#include "leanfran/detail/object.hpp"

namespace leanfran {
inline namespace abi1 {
namespace rt {

struct StringObject {
    Object header;
    ::std::size_t size; // in bytes
    ::std::size_t capacity;
    ::std::size_t length; // in code points
};

[[nodiscard]] inline char *string_data(Obj s) noexcept {
    return reinterpret_cast<char *>(s.bits + sizeof(StringObject));
}
[[nodiscard]] inline ::std::size_t string_size(Obj s) noexcept {
    return as<StringObject>(s)->size;
}
[[nodiscard]] inline ::std::string_view string_view_of(Obj s) noexcept {
    return {string_data(s), string_size(s)};
}
[[nodiscard]] inline ::std::uint8_t string_byte(Obj s,
                                                ::std::size_t i) noexcept {
    return static_cast<::std::uint8_t>(string_data(s)[i]);
}

// A string of valid UTF-8 with `length` code points.
[[nodiscard]] Obj mk_string(::std::string_view bytes,
                            ::std::size_t length) noexcept;
// A string of valid UTF-8.
[[nodiscard]] Obj mk_string(::std::string_view bytes) noexcept;
// The concatenation of `chunks`, for literals that are too long for a compiler.
[[nodiscard]] Obj
mk_long_string(::std::initializer_list<::std::string_view> chunks,
               ::std::size_t length) noexcept;
// A string of any bytes; U+FFFD replaces each invalid sequence.
[[nodiscard]] Obj mk_string_lossy(::std::string_view bytes) noexcept;

// Whether `bytes` is UTF-8 without surrogates and overlong forms; `length`
// receives the number of code points.
[[nodiscard]] bool validate_utf8(::std::string_view bytes,
                                 ::std::size_t &length) noexcept;

// Consumes `s`.
[[nodiscard]] Obj lean_string_push(Obj s, ::std::uint32_t c) noexcept;
// Consumes `a`.
[[nodiscard]] Obj lean_string_append(Obj a, Obj b) noexcept;
[[nodiscard]] inline Obj lean_string_length(Obj s) noexcept {
    return lean_box(as<StringObject>(s)->length);
}
[[nodiscard]] inline Obj lean_string_utf8_byte_size(Obj s) noexcept {
    return lean_box(string_size(s));
}
// Consumes the list of characters.
[[nodiscard]] Obj lean_string_mk(Obj chars) noexcept;
// Consumes `s`.
[[nodiscard]] Obj lean_string_data(Obj s) noexcept;

[[nodiscard]] ::std::uint32_t lean_string_utf8_get(Obj s, Obj pos) noexcept;
[[nodiscard]] ::std::uint32_t lean_string_utf8_get_fast(Obj s,
                                                        Obj pos) noexcept;
[[nodiscard]] Obj lean_string_utf8_get_opt(Obj s, Obj pos) noexcept;
[[nodiscard]] ::std::uint32_t lean_string_utf8_get_bang(Obj s,
                                                        Obj pos) noexcept;
[[nodiscard]] Obj lean_string_utf8_next(Obj s, Obj pos) noexcept;
[[nodiscard]] Obj lean_string_utf8_next_fast(Obj s, Obj pos) noexcept;
[[nodiscard]] Obj lean_string_utf8_prev(Obj s, Obj pos) noexcept;
// Consumes `s`.
[[nodiscard]] Obj lean_string_utf8_set(Obj s, Obj pos,
                                       ::std::uint32_t c) noexcept;
[[nodiscard]] inline ::std::uint8_t lean_string_utf8_at_end(Obj s,
                                                            Obj pos) noexcept {
    return !lean_is_scalar(pos) || lean_unbox(pos) >= string_size(s) ? 1 : 0;
}
[[nodiscard]] ::std::uint8_t lean_string_is_valid_pos(Obj s, Obj pos) noexcept;
[[nodiscard]] Obj lean_string_utf8_extract(Obj s, Obj begin, Obj end) noexcept;
[[nodiscard]] Obj lean_string_utf8_extract_fast(Obj s, Obj begin,
                                                Obj end) noexcept;
[[nodiscard]] inline ::std::uint8_t
lean_string_get_byte_fast(Obj s, Obj pos) noexcept {
    return string_byte(s, lean_unbox(pos));
}
[[nodiscard]] inline ::std::uint8_t
lean_string_uget_byte_fast(Obj s, ::std::size_t pos) noexcept {
    return string_byte(s, pos);
}

[[nodiscard]] inline ::std::uint8_t lean_string_dec_eq(Obj a, Obj b) noexcept {
    return same(a, b) || string_view_of(a) == string_view_of(b) ? 1 : 0;
}
[[nodiscard]] ::std::uint8_t lean_string_dec_lt(Obj a, Obj b) noexcept;
// The constructor index of an `Ordering`.
[[nodiscard]] ::std::uint8_t lean_string_compare(Obj a, Obj b) noexcept;
[[nodiscard]] ::std::uint8_t lean_string_memcmp(Obj a, Obj b, Obj a_start,
                                                Obj b_start, Obj len) noexcept;
[[nodiscard]] ::std::uint8_t
lean_string_memcmp_lt(Obj a, Obj b, Obj a_start, Obj b_start, Obj len) noexcept;
[[nodiscard]] ::std::uint8_t lean_string_memcmp_compare(Obj a, Obj b,
                                                        Obj a_start,
                                                        Obj b_start,
                                                        Obj len) noexcept;
[[nodiscard]] ::std::uint64_t hash_bytes(::std::string_view bytes,
                                         ::std::uint64_t seed) noexcept;
[[nodiscard]] ::std::uint64_t lean_string_hash(Obj s) noexcept;
[[nodiscard]] ::std::uint64_t lean_slice_hash(Obj slice) noexcept;
[[nodiscard]] ::std::uint8_t lean_slice_dec_lt(Obj a, Obj b) noexcept;

[[nodiscard]] Obj lean_string_of_usize(::std::size_t n) noexcept;
[[nodiscard]] Obj lean_string_to_utf8(Obj s) noexcept;
// Consumes the byte array.
[[nodiscard]] Obj lean_string_from_utf8_unchecked(Obj bytes) noexcept;
[[nodiscard]] ::std::uint8_t lean_string_validate_utf8(Obj bytes) noexcept;

// Consumes `s`.
[[nodiscard]] Obj lean_string_mark_linear(Obj s) noexcept;
// Consumes `dst`.
[[nodiscard]] Obj lean_string_propagate_mark(Obj src, Obj dst) noexcept;

} // namespace rt
} // namespace abi1
} // namespace leanfran

#endif
