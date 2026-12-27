// `String`.

#include "leanfran/detail/string.hpp"

#include "leanfran/detail/array.hpp"
#include "leanfran/detail/nat.hpp"

#include <algorithm>
#include <charconv>

namespace leanfran {
inline namespace abi1 {
namespace rt {

namespace {

constexpr ::std::uint32_t kDefaultChar = 'A';
constexpr ::std::size_t kNoPos = SIZE_MAX;

constexpr bool is_continuation(::std::uint8_t c) noexcept {
    return (c & 0xc0U) == 0x80U;
}

// The number of bytes of the code point that starts with `c`; 1 for a byte
// that starts none.
constexpr ::std::size_t char_size(::std::uint8_t c) noexcept {
    if ((c & 0xe0U) == 0xc0U) {
        return 2;
    }
    if ((c & 0xf0U) == 0xe0U) {
        return 3;
    }
    if ((c & 0xf8U) == 0xf0U) {
        return 4;
    }
    return 1;
}

constexpr bool is_first_byte(::std::uint8_t c) noexcept {
    return (c & 0x80U) == 0 || char_size(c) != 1;
}

::std::uint8_t byte_at(::std::string_view s, ::std::size_t i) noexcept {
    return static_cast<::std::uint8_t>(s[i]);
}

// Decodes the code point at byte `i < s.size()`; false when there is none.
bool decode(::std::string_view s, ::std::size_t i,
            ::std::uint32_t &c) noexcept {
    const ::std::uint8_t first = byte_at(s, i);
    if ((first & 0x80U) == 0) {
        c = first;
        return true;
    }
    const ::std::size_t n = char_size(first);
    if (n == 1 || s.size() - i < n) {
        return false;
    }
    ::std::uint32_t r = first & (0x7fU >> n);
    for (::std::size_t k = 1; k < n; ++k) {
        r = (r << 6U) | (byte_at(s, i + k) & 0x3fU);
    }
    constexpr ::std::uint32_t kMin[] = {0, 0, 0x80, 0x800, 0x10000};
    if (r < kMin[n] || r > 0x10ffff || (r >= 0xd800 && r <= 0xdfff)) {
        return false;
    }
    c = r;
    return true;
}

::std::size_t encode(::std::uint32_t c, char (&out)[4]) noexcept {
    const auto tail = [c](unsigned shift) {
        return static_cast<char>(0x80U | ((c >> shift) & 0x3fU));
    };
    if (c < 0x80) {
        out[0] = static_cast<char>(c);
        return 1;
    }
    if (c < 0x800) {
        out[0] = static_cast<char>(0xc0U | (c >> 6U));
        out[1] = tail(0);
        return 2;
    }
    if (c < 0x10000) {
        out[0] = static_cast<char>(0xe0U | (c >> 12U));
        out[1] = tail(6);
        out[2] = tail(0);
        return 3;
    }
    out[0] = static_cast<char>(0xf0U | ((c >> 18U) & 0x07U));
    out[1] = tail(12);
    out[2] = tail(6);
    out[3] = tail(0);
    return 4;
}

::std::size_t count_chars(::std::string_view s) noexcept {
    return static_cast<::std::size_t>(
        ::std::count_if(s.begin(), s.end(), [](char c) {
            return !is_continuation(static_cast<::std::uint8_t>(c));
        }));
}

// The length of the valid prefix of `s`; `length` receives its code points.
::std::size_t valid_prefix(::std::string_view s,
                           ::std::size_t &length) noexcept {
    ::std::size_t i = 0;
    length = 0;
    while (i < s.size()) {
        const ::std::size_t n = char_size(byte_at(s, i));
        ::std::uint32_t c = 0;
        if (!decode(s, i, c)) {
            break;
        }
        bool complete = true;
        for (::std::size_t k = 1; k < n; ++k) {
            complete = complete && is_continuation(byte_at(s, i + k));
        }
        if (!complete) {
            break;
        }
        i += n;
        ++length;
    }
    return i;
}

Obj alloc_string(::std::size_t size, ::std::size_t capacity,
                 ::std::size_t length) noexcept {
    const Obj o = alloc_object(sizeof(StringObject) + capacity, kTagString, 0);
    StringObject *const s = as<StringObject>(o);
    s->size = size;
    s->capacity = capacity;
    s->length = length;
    return o;
}

// A string with one owner and room for `extra` more bytes. Consumes `s`.
Obj reserve(Obj s, ::std::size_t extra) noexcept {
    const ::std::size_t size = string_size(s);
    if (lean_is_exclusive(s) && as<StringObject>(s)->capacity - size >= extra) {
        return s;
    }
    const ::std::size_t capacity = extra == 0 ? size : 2 * (size + extra);
    const Obj r = alloc_string(size, capacity, as<StringObject>(s)->length);
    header(r)->m_other = header(s)->m_other;
    ::std::memcpy(string_data(r), string_data(s), size);
    lean_dec_ref(s);
    return r;
}

// Consumes `s`; `bytes` is not a part of a string that this call frees.
Obj append(Obj s, ::std::string_view bytes, ::std::size_t length) noexcept {
    const Obj r = reserve(s, bytes.size());
    StringObject *const o = as<StringObject>(r);
    if (!bytes.empty()) {
        ::std::memcpy(string_data(r) + o->size, bytes.data(), bytes.size());
    }
    o->size += bytes.size();
    o->length += length;
    return r;
}

::std::size_t position(Obj pos) noexcept {
    return lean_is_scalar(pos) ? lean_unbox(pos) : kNoPos;
}

// The bytes of a `String.Slice`: a string, the start and the end.
::std::string_view slice_view(Obj slice) noexcept {
    const ::std::size_t begin = lean_unbox(lean_ctor_get(slice, 1));
    const ::std::size_t end = lean_unbox(lean_ctor_get(slice, 2));
    return string_view_of(lean_ctor_get(slice, 0)).substr(begin, end - begin);
}

constexpr ::std::uint64_t kHashSeed = 11;

} // namespace

Obj mk_string(::std::string_view bytes, ::std::size_t length) noexcept {
    const Obj r = alloc_string(bytes.size(), bytes.size(), length);
    if (!bytes.empty()) {
        ::std::memcpy(string_data(r), bytes.data(), bytes.size());
    }
    return r;
}

Obj mk_string(::std::string_view bytes) noexcept {
    return mk_string(bytes, count_chars(bytes));
}

Obj mk_long_string(::std::initializer_list<::std::string_view> chunks,
                   ::std::size_t length) noexcept {
    ::std::string text;
    for (const ::std::string_view chunk : chunks) {
        text += chunk;
    }
    return mk_string(text, length);
}

Obj mk_string_lossy(::std::string_view bytes) noexcept {
    ::std::size_t length = 0;
    ::std::size_t valid = valid_prefix(bytes, length);
    Obj r = mk_string(bytes.substr(0, valid), length);
    while (valid < bytes.size()) {
        r = append(r, "\xef\xbf\xbd", 1);
        ++valid;
        while (valid < bytes.size() && is_continuation(byte_at(bytes, valid))) {
            ++valid;
        }
        bytes.remove_prefix(valid);
        valid = valid_prefix(bytes, length);
        r = append(r, bytes.substr(0, valid), length);
    }
    return r;
}

bool validate_utf8(::std::string_view bytes, ::std::size_t &length) noexcept {
    return valid_prefix(bytes, length) == bytes.size();
}

Obj lean_string_push(Obj s, ::std::uint32_t c) noexcept {
    char buffer[4];
    const ::std::size_t n = encode(c, buffer);
    return append(s, {buffer, n}, 1);
}

Obj lean_string_append(Obj a, Obj b) noexcept {
    // The caller owns `b`, so `a` has two owners when they are the same object.
    return append(a, string_view_of(b), as<StringObject>(b)->length);
}

Obj lean_string_mk(Obj chars) noexcept {
    ::std::size_t size = 0;
    ::std::size_t length = 0;
    char buffer[4];
    for (Obj l = chars; !lean_is_scalar(l); l = lean_ctor_get(l, 1)) {
        size += encode(lean_unbox_uint32(lean_ctor_get(l, 0)), buffer);
        ++length;
    }
    const Obj r = alloc_string(size, size, length);
    char *out = string_data(r);
    for (Obj l = chars; !lean_is_scalar(l); l = lean_ctor_get(l, 1)) {
        const ::std::size_t n =
            encode(lean_unbox_uint32(lean_ctor_get(l, 0)), buffer);
        ::std::memcpy(out, buffer, n);
        out += n;
    }
    lean_dec(chars);
    return r;
}

Obj lean_string_data(Obj s) noexcept {
    const ::std::string_view view = string_view_of(s);
    Obj r = lean_box(0);
    for (::std::size_t i = view.size(); i != 0;) {
        --i;
        while (i != 0 && is_continuation(byte_at(view, i))) {
            --i;
        }
        ::std::uint32_t c = kDefaultChar;
        if (!decode(view, i, c)) {
            c = kDefaultChar;
        }
        r = mk_ctor2(1, lean_box_uint32(c), r);
    }
    lean_dec_ref(s);
    return r;
}

namespace {

bool get_char(Obj s, Obj pos, ::std::uint32_t &c) noexcept {
    const ::std::size_t i = position(pos);
    return i < string_size(s) && decode(string_view_of(s), i, c);
}

} // namespace

::std::uint32_t lean_string_utf8_get(Obj s, Obj pos) noexcept {
    ::std::uint32_t c = 0;
    return get_char(s, pos, c) ? c : kDefaultChar;
}
::std::uint32_t lean_string_utf8_get_fast(Obj s, Obj pos) noexcept {
    return lean_string_utf8_get(s, pos);
}
Obj lean_string_utf8_get_opt(Obj s, Obj pos) noexcept {
    ::std::uint32_t c = 0;
    return get_char(s, pos, c) ? mk_ctor1(1, lean_box_uint32(c)) : lean_box(0);
}
::std::uint32_t lean_string_utf8_get_bang(Obj s, Obj pos) noexcept {
    ::std::uint32_t c = 0;
    if (get_char(s, pos, c)) {
        return c;
    }
    report_panic("Error: invalid `String.Pos` at `String.get!`");
    return kDefaultChar;
}

Obj lean_string_utf8_next(Obj s, Obj pos) noexcept {
    if (!lean_is_scalar(pos)) {
        return lean_nat_succ(pos);
    }
    const ::std::size_t i = lean_unbox(pos);
    return i < string_size(s) ? lean_box(i + char_size(string_byte(s, i)))
                              : lean_usize_to_nat(i + 1);
}
Obj lean_string_utf8_next_fast(Obj s, Obj pos) noexcept {
    const ::std::size_t i = lean_unbox(pos);
    return lean_box(i + char_size(string_byte(s, i)));
}
Obj lean_string_utf8_prev(Obj s, Obj pos) noexcept {
    if (!lean_is_scalar(pos)) {
        return lean_nat_pred(pos);
    }
    ::std::size_t i = lean_unbox(pos);
    if (i == 0) {
        return pos;
    }
    --i;
    if (i < string_size(s)) {
        while (i != 0 && !is_first_byte(string_byte(s, i))) {
            --i;
        }
    }
    return lean_box(i);
}

Obj lean_string_utf8_set(Obj s, Obj pos, ::std::uint32_t c) noexcept {
    const ::std::size_t i = position(pos);
    const ::std::size_t size = string_size(s);
    if (i >= size || !is_first_byte(string_byte(s, i))) {
        return s;
    }
    char buffer[4];
    const ::std::size_t n = encode(c, buffer);
    const ::std::size_t old =
        ::std::min(char_size(string_byte(s, i)), size - i);
    const Obj r = reserve(s, n > old ? n - old : 0);
    char *const data = string_data(r);
    ::std::memmove(data + i + n, data + i + old, size - i - old);
    ::std::memcpy(data + i, buffer, n);
    as<StringObject>(r)->size = size - old + n;
    return r;
}

::std::uint8_t lean_string_is_valid_pos(Obj s, Obj pos) noexcept {
    const ::std::size_t i = position(pos);
    const ::std::size_t size = string_size(s);
    return i == size || (i < size && is_first_byte(string_byte(s, i))) ? 1 : 0;
}

Obj lean_string_utf8_extract(Obj s, Obj begin, Obj end) noexcept {
    const ::std::size_t b = position(begin);
    ::std::size_t e = position(end);
    const ::std::size_t size = string_size(s);
    if (b >= e || b >= size || !is_first_byte(string_byte(s, b))) {
        return mk_string("", 0);
    }
    if (e > size || (e < size && !is_first_byte(string_byte(s, e)))) {
        e = size;
    }
    return mk_string(string_view_of(s).substr(b, e - b));
}
Obj lean_string_utf8_extract_fast(Obj s, Obj begin, Obj end) noexcept {
    const ::std::size_t b = lean_unbox(begin);
    const ::std::size_t e = lean_unbox(end);
    return b < e ? mk_string(string_view_of(s).substr(b, e - b))
                 : mk_string("", 0);
}

/* Comparison and hashing. `std::char_traits<char>` compares unsigned bytes. */

::std::uint8_t lean_string_dec_lt(Obj a, Obj b) noexcept {
    return string_view_of(a) < string_view_of(b) ? 1 : 0;
}
namespace {

// The index of the constructor of `Ordering`.
::std::uint8_t ordering(::std::string_view a, ::std::string_view b) noexcept {
    const int c = a.compare(b);
    return c < 0 ? 0 : (c == 0 ? 1 : 2);
}

} // namespace

::std::uint8_t lean_string_compare(Obj a, Obj b) noexcept {
    return ordering(string_view_of(a), string_view_of(b));
}
::std::uint8_t lean_string_memcmp_compare(Obj a, Obj b, Obj a_start,
                                          Obj b_start, Obj len) noexcept {
    const ::std::size_t n = lean_unbox(len);
    return ordering(string_view_of(a).substr(lean_unbox(a_start), n),
                    string_view_of(b).substr(lean_unbox(b_start), n));
}
::std::uint8_t lean_string_memcmp_lt(Obj a, Obj b, Obj a_start, Obj b_start,
                                     Obj len) noexcept {
    return lean_string_memcmp_compare(a, b, a_start, b_start, len) == 0 ? 1 : 0;
}
::std::uint8_t lean_string_memcmp(Obj a, Obj b, Obj a_start, Obj b_start,
                                  Obj len) noexcept {
    const ::std::size_t n = lean_unbox(len);
    return string_view_of(a).substr(lean_unbox(a_start), n) ==
                   string_view_of(b).substr(lean_unbox(b_start), n)
               ? 1
               : 0;
}

::std::uint64_t hash_bytes(::std::string_view bytes,
                           ::std::uint64_t seed) noexcept {
    // MurmurHash64A over little-endian words.
    constexpr ::std::uint64_t kMul = 0xc6a4a7935bd1e995U;
    constexpr unsigned kShift = 47;
    const auto load = [&bytes](::std::size_t at, ::std::size_t n) {
        ::std::uint64_t r = 0;
        for (::std::size_t i = 0; i < n; ++i) {
            r |= ::std::uint64_t{byte_at(bytes, at + i)} << (8U * i);
        }
        return r;
    };
    ::std::uint64_t h = seed ^ (bytes.size() * kMul);
    ::std::size_t i = 0;
    for (; bytes.size() - i >= 8; i += 8) {
        ::std::uint64_t k = load(i, 8) * kMul;
        k ^= k >> kShift;
        h = (h ^ (k * kMul)) * kMul;
    }
    if (i != bytes.size()) {
        h = (h ^ load(i, bytes.size() - i)) * kMul;
    }
    h = (h ^ (h >> kShift)) * kMul;
    return h ^ (h >> kShift);
}
::std::uint64_t lean_string_hash(Obj s) noexcept {
    return hash_bytes(string_view_of(s), kHashSeed);
}
::std::uint64_t lean_slice_hash(Obj slice) noexcept {
    return hash_bytes(slice_view(slice), kHashSeed);
}
::std::uint8_t lean_slice_dec_lt(Obj a, Obj b) noexcept {
    return slice_view(a) < slice_view(b) ? 1 : 0;
}

/* Conversions */

Obj lean_string_of_usize(::std::size_t n) noexcept {
    char buffer[24];
    const ::std::to_chars_result r =
        ::std::to_chars(buffer, buffer + sizeof(buffer), n);
    const auto size = static_cast<::std::size_t>(r.ptr - buffer);
    return mk_string({buffer, size}, size);
}
Obj lean_string_to_utf8(Obj s) noexcept {
    const Obj r = mk_byte_array(string_view_of(s));
    lean_dec(s);
    return r;
}
Obj lean_string_from_utf8_unchecked(Obj bytes) noexcept {
    const Obj r = mk_string(bytes_view(bytes));
    lean_dec(bytes);
    return r;
}
::std::uint8_t lean_string_validate_utf8(Obj bytes) noexcept {
    ::std::size_t length = 0;
    return validate_utf8(bytes_view(bytes), length) ? 1 : 0;
}

Obj lean_string_mark_linear(Obj s) noexcept {
    const Obj r = reserve(s, 0);
    header(r)->m_other |= kLinearMark;
    return r;
}
Obj lean_string_propagate_mark(Obj src, Obj dst) noexcept {
    return (header(src)->m_other & kLinearMark) != 0
               ? lean_string_mark_linear(dst)
               : dst;
}

} // namespace rt
} // namespace abi1
} // namespace leanfran
