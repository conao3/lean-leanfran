#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#pragma GCC optimize("fp-contract=off")
#endif

#include "leanfran/json.hpp"

#include "leanfran/detail/string.hpp"

#include <array>
#include <bit>
#include <charconv>
#include <cmath>
#include <unordered_set>

namespace leanfran {
inline namespace abi1 {
namespace detail {

namespace {

constexpr ::std::size_t kMaxLevels = 128;
constexpr ::std::size_t kMaxNumber = 4096;

[[nodiscard]] bool is_digit(char c) noexcept { return c >= '0' && c <= '9'; }

[[nodiscard]] ::std::string quoted(::std::string_view text) {
    ::std::string out;
    write_string(out, text);
    return out;
}

void append_utf8(::std::string &out, ::std::uint32_t c) {
    const auto byte = [&out](::std::uint32_t b) {
        out.push_back(static_cast<char>(static_cast<unsigned char>(b)));
    };
    if (c < 0x80U) {
        byte(c);
    } else if (c < 0x800U) {
        byte(0xC0U | (c >> 6U));
        byte(0x80U | (c & 0x3FU));
    } else if (c < 0x10000U) {
        byte(0xE0U | (c >> 12U));
        byte(0x80U | ((c >> 6U) & 0x3FU));
        byte(0x80U | (c & 0x3FU));
    } else {
        byte(0xF0U | (c >> 18U));
        byte(0x80U | ((c >> 12U) & 0x3FU));
        byte(0x80U | ((c >> 6U) & 0x3FU));
        byte(0x80U | (c & 0x3FU));
    }
}

// The scalar value of valid UTF-8 that starts with `text[0]`.
[[nodiscard]] ::std::uint32_t decode_utf8(::std::string_view text) noexcept {
    const auto at = [text](::std::size_t i) {
        return ::std::uint32_t{static_cast<unsigned char>(text[i])};
    };
    const ::std::uint32_t c = at(0);
    if (c < 0x80U) {
        return c;
    }
    if (c < 0xE0U) {
        return ((c & 0x1FU) << 6U) | (at(1) & 0x3FU);
    }
    if (c < 0xF0U) {
        return ((c & 0x0FU) << 12U) | ((at(1) & 0x3FU) << 6U) | (at(2) & 0x3FU);
    }
    return ((c & 0x07U) << 18U) | ((at(1) & 0x3FU) << 12U) |
           ((at(2) & 0x3FU) << 6U) | (at(3) & 0x3FU);
}

template <class T> void write_shortest(::std::string &out, T value) {
    ::std::array<char, 64> buffer{};
    const ::std::to_chars_result end =
        ::std::to_chars(buffer.data(), buffer.data() + buffer.size(), value);
    out.append(buffer.data(), end.ptr);
}

template <class T>
void write_real(::std::string &out, T value, const Path &path) {
    if (!::std::isfinite(value)) {
        path.fail("JSON has no NaN and no infinity");
    }
    write_shortest(out, value);
}

/* Rounding to binary32 */

// The sign of `text - value` for a number token and a positive finite `value`.
// The token is close to `value`, so the powers below are small.
[[nodiscard]] int compare_decimal(::std::string_view text, double value) {
    namespace big = rt::bignum;
    ::std::string digits;
    ::std::int64_t ten = 0;
    ::std::size_t i = text.front() == '-' ? 1 : 0;
    bool fraction = false;
    for (; i < text.size() && text[i] != 'e' && text[i] != 'E'; ++i) {
        if (text[i] == '.') {
            fraction = true;
            continue;
        }
        digits.push_back(text[i]);
        ten -= fraction ? 1 : 0;
    }
    if (i < text.size()) {
        ++i;
        const bool negative = text[i] == '-';
        i += text[i] == '-' || text[i] == '+' ? 1U : 0U;
        ::std::int64_t power = 0;
        for (; i < text.size(); ++i) {
            power = power * 10 + (text[i] - '0');
        }
        ten += negative ? -power : power;
    }
    big::BigUInt left;
    static_cast<void>(big::parse_nat(digits, left));
    int two = 0;
    const double mantissa = ::std::frexp(value, &two);
    big::BigUInt right =
        big::from_u64(static_cast<::std::uint64_t>(::std::ldexp(mantissa, 53)));
    two -= 53;
    const auto magnitude = [](::std::int64_t n) {
        return static_cast<::std::uint64_t>(n < 0 ? -n : n);
    };
    big::BigUInt &tens = ten < 0 ? right : left;
    tens = big::mul(tens, big::pow(big::from_u64(10), magnitude(ten)));
    big::BigUInt &twos = two < 0 ? left : right;
    twos = big::shl(twos, magnitude(two));
    return big::cmp(left, right);
}

// Rounds the double nearest to `text` once more. When that double lies halfway
// between two floats, the digits that it lost decide.
[[nodiscard]] float round_to_float(::std::string_view text, double value) {
    const double size = ::std::fabs(value);
    const auto near = static_cast<float>(size);
    if (size == 0 || double{near} == size) {
        return static_cast<float>(value);
    }
    // A float and a midpoint of two floats end in a 0 bit as doubles. An odd
    // neighbor in the direction of the exact number is on the right side of
    // both, and an odd double already is.
    auto bits = ::std::bit_cast<::std::uint64_t>(size);
    if ((bits & 1U) == 0) {
        const int order = compare_decimal(text, size);
        bits += order > 0 ? 1U : 0U;
        bits -= order < 0 ? 1U : 0U;
    }
    const auto rounded = static_cast<float>(::std::bit_cast<double>(bits));
    return value < 0 ? -rounded : rounded;
}

} // namespace

/* Paths */

::std::string Path::text() const {
    ::std::vector<const Path *> steps;
    for (const Path *p = this; p->parent_ != nullptr; p = p->parent_) {
        steps.push_back(p);
    }
    ::std::string out = "$";
    for (auto step = steps.rbegin(); step != steps.rend(); ++step) {
        if ((*step)->name_.data() != nullptr) {
            out.append(".").append((*step)->name_);
        } else {
            out.append("[")
                .append(::std::to_string((*step)->index_))
                .append("]");
        }
    }
    return out;
}

void Path::fail(const ::std::string &message) const {
    throw ValidationError(text(), message);
}

void Path::fail_depth() const {
    fail("the value has more than " + ::std::to_string(kMaxDepth) + " levels");
}

/* The parser */

class Json::Parser {
  public:
    explicit Parser(::std::string_view text) : text_(text) {}

    [[nodiscard]] Json document() {
        const Path root;
        Json value = parse_value(root, 0);
        skip_space();
        if (at_ != text_.size()) {
            fail(root, "unexpected text after the value");
        }
        return value;
    }

  private:
    [[noreturn]] void fail(const Path &path, const ::std::string &what) const {
        path.fail("invalid JSON at byte " + ::std::to_string(at_) + ": " +
                  what);
    }
    [[nodiscard]] char peek() const noexcept {
        return at_ < text_.size() ? text_[at_] : '\0';
    }
    [[nodiscard]] bool accept(char c) noexcept {
        const bool found = at_ < text_.size() && text_[at_] == c;
        at_ += found ? 1U : 0U;
        return found;
    }
    void skip_space() noexcept {
        while (at_ < text_.size() &&
               (text_[at_] == ' ' || text_[at_] == '\t' || text_[at_] == '\n' ||
                text_[at_] == '\r')) {
            ++at_;
        }
    }

    [[nodiscard]] Json parse_value(const Path &path, ::std::size_t level) {
        skip_space();
        switch (peek()) {
        case '{':
            return parse_object(path, level + 1);
        case '[':
            return parse_array(path, level + 1);
        case '"': {
            Json value(Kind::String);
            value.text_ = parse_string(path);
            return value;
        }
        case 't':
            return parse_word(path, "true", Kind::True);
        case 'f':
            return parse_word(path, "false", Kind::False);
        case 'n':
            return parse_word(path, "null", Kind::Null);
        default:
            return parse_number(path);
        }
    }

    [[nodiscard]] Json parse_word(const Path &path, ::std::string_view word,
                                  Kind kind) {
        if (text_.substr(at_, word.size()) != word) {
            fail(path, "expected a value");
        }
        at_ += word.size();
        return Json(kind);
    }

    void check_level(const Path &path, ::std::size_t level) const {
        if (level > kMaxLevels) {
            fail(path, "more than " + ::std::to_string(kMaxLevels) + " levels");
        }
    }

    [[nodiscard]] Json parse_array(const Path &path, ::std::size_t level) {
        check_level(path, level);
        ++at_;
        Json value(Kind::Array);
        skip_space();
        if (accept(']')) {
            return value;
        }
        while (true) {
            value.items_.push_back(
                parse_value(path.item(value.items_.size()), level));
            skip_space();
            if (accept(']')) {
                return value;
            }
            if (!accept(',')) {
                fail(path, "expected ',' or ']'");
            }
        }
    }

    [[nodiscard]] Json parse_object(const Path &path, ::std::size_t level) {
        check_level(path, level);
        ++at_;
        Json value(Kind::Object);
        skip_space();
        if (accept('}')) {
            return value;
        }
        ::std::unordered_set<::std::string> seen;
        while (true) {
            skip_space();
            if (peek() != '"') {
                fail(path, "expected a key");
            }
            ::std::string key = parse_string(path);
            const Path field = path.field(key);
            if (!seen.insert(key).second) {
                field.fail("duplicate key");
            }
            skip_space();
            if (!accept(':')) {
                fail(field, "expected ':'");
            }
            value.items_.push_back(parse_value(field, level));
            value.keys_.push_back(::std::move(key));
            skip_space();
            if (accept('}')) {
                return value;
            }
            if (!accept(',')) {
                fail(path, "expected ',' or '}'");
            }
        }
    }

    [[nodiscard]] ::std::string parse_string(const Path &path) {
        ++at_;
        ::std::string out;
        while (true) {
            const ::std::size_t start = at_;
            while (at_ < text_.size() && text_[at_] != '"' &&
                   text_[at_] != '\\' &&
                   static_cast<unsigned char>(text_[at_]) >= 0x20U) {
                ++at_;
            }
            const ::std::string_view plain = text_.substr(start, at_ - start);
            ::std::size_t length = 0;
            if (!rt::validate_utf8(plain, length)) {
                fail(path, "the text is not UTF-8");
            }
            out.append(plain);
            if (accept('"')) {
                return out;
            }
            if (!accept('\\')) {
                fail(path, at_ == text_.size()
                               ? "unterminated string"
                               : "control character in a string");
            }
            parse_escape(path, out);
        }
    }

    void parse_escape(const Path &path, ::std::string &out) {
        const char c = peek();
        ++at_;
        switch (c) {
        case '"':
        case '\\':
        case '/':
            out.push_back(c);
            return;
        case 'b':
            out.push_back('\b');
            return;
        case 'f':
            out.push_back('\f');
            return;
        case 'n':
            out.push_back('\n');
            return;
        case 'r':
            out.push_back('\r');
            return;
        case 't':
            out.push_back('\t');
            return;
        case 'u':
            append_utf8(out, parse_scalar(path));
            return;
        default:
            --at_;
            fail(path, "invalid escape");
        }
    }

    [[nodiscard]] ::std::uint32_t parse_scalar(const Path &path) {
        const ::std::uint32_t high = parse_unit(path);
        if (high < 0xD800U || high > 0xDFFFU) {
            return high;
        }
        if (high <= 0xDBFFU && text_.substr(at_, 2) == "\\u") {
            at_ += 2;
            const ::std::uint32_t low = parse_unit(path);
            if (low >= 0xDC00U && low <= 0xDFFFU) {
                return 0x10000U + ((high - 0xD800U) << 10U) + (low - 0xDC00U);
            }
        }
        fail(path, "unpaired surrogate");
    }

    [[nodiscard]] ::std::uint32_t parse_unit(const Path &path) {
        ::std::uint32_t unit = 0;
        for (int i = 0; i < 4; ++i, ++at_) {
            const char c = peek();
            ::std::uint32_t digit = 0;
            if (is_digit(c)) {
                digit = static_cast<::std::uint32_t>(c - '0');
            } else if (c >= 'a' && c <= 'f') {
                digit = static_cast<::std::uint32_t>(c - 'a' + 10);
            } else if (c >= 'A' && c <= 'F') {
                digit = static_cast<::std::uint32_t>(c - 'A' + 10);
            } else {
                fail(path, "expected four hexadecimal digits");
            }
            unit = unit * 16 + digit;
        }
        return unit;
    }

    void skip_digits(const Path &path) {
        if (!is_digit(peek())) {
            fail(path, "expected a digit");
        }
        while (is_digit(peek())) {
            ++at_;
        }
    }

    [[nodiscard]] Json parse_number(const Path &path) {
        const ::std::size_t start = at_;
        const bool negative = accept('-');
        if (!negative && !is_digit(peek())) {
            fail(path, "expected a value");
        }
        const bool zero = peek() == '0';
        const ::std::size_t whole = at_;
        skip_digits(path);
        if (zero && at_ - whole > 1) {
            fail(path, "a number starts with 0");
        }
        if (accept('.')) {
            skip_digits(path);
        }
        if (accept('e') || accept('E')) {
            if (!accept('-')) {
                static_cast<void>(accept('+'));
            }
            skip_digits(path);
        }
        if (at_ - start > kMaxNumber) {
            fail(path, "a number has more than " +
                           ::std::to_string(kMaxNumber) + " characters");
        }
        Json value(Kind::Number);
        value.text_ = text_.substr(start, at_ - start);
        return value;
    }

    ::std::string_view text_;
    ::std::size_t at_ = 0;
};

Json Json::parse(::std::string_view text) { return Parser(text).document(); }

/* Readers */

void Json::expect(const Path &path, Kind kind, const char *expected) const {
    if (kind_ != kind) {
        path.fail(::std::string("expected ") + expected);
    }
}

void Json::read_unit(const Path &path) const {
    expect(path, Kind::Null, "null");
}

bool Json::read_bool(const Path &path) const {
    if (kind_ != Kind::True) {
        expect(path, Kind::False, "a boolean");
    }
    return kind_ == Kind::True;
}

Int Json::integer(const Path &path) const {
    expect(path, Kind::Number, "an integer");
    if (text_.find_first_of(".eE") != ::std::string::npos) {
        path.fail("expected an integer without a fraction or an exponent");
    }
    return Int::parse(text_);
}

::std::uint64_t Json::read_unsigned(const Path &path,
                                    ::std::uint64_t largest) const {
    const Int value = integer(path);
    if (value < 0 || value > Int(Nat(largest))) {
        path.fail("expected an integer from 0 to " + ::std::to_string(largest));
    }
    ::std::uint64_t word = 0;
    static_cast<void>(rt::bignum::to_u64(value.big().mag, word));
    return word;
}

::std::int64_t Json::read_signed(const Path &path, ::std::int64_t smallest,
                                 ::std::int64_t largest) const {
    const Int value = integer(path);
    if (value < Int(smallest) || value > Int(largest)) {
        path.fail("expected an integer from " + ::std::to_string(smallest) +
                  " to " + ::std::to_string(largest));
    }
    return value.to_int64().value_or(0);
}

Nat Json::read_nat(const Path &path) const {
    const Int value = integer(path);
    if (value < 0) {
        path.fail("expected a natural number");
    }
    return Nat(value.big().mag);
}

Int Json::read_int(const Path &path) const { return integer(path); }

double Json::read_double(const Path &path) const {
    expect(path, Kind::Number, "a number");
    double value = 0;
    if (!rt::bignum::decimal_to_double(text_, value) ||
        !::std::isfinite(value)) {
        path.fail("the number is out of the range of Float");
    }
    return value;
}

float Json::read_float(const Path &path) const {
    expect(path, Kind::Number, "a number");
    double wide = 0;
    if (!rt::bignum::decimal_to_double(text_, wide)) {
        path.fail("expected a number");
    }
    // The next power of two after the largest float. Larger numbers are not
    // converted, so the conversions below have defined results.
    constexpr double kLimit = 340282366920938463463374607431768211456.0;
    const float value =
        ::std::fabs(wide) < kLimit ? round_to_float(text_, wide) : HUGE_VALF;
    if (!::std::isfinite(value)) {
        path.fail("the number is out of the range of Float32");
    }
    return value;
}

::std::string Json::read_string(const Path &path) const {
    expect(path, Kind::String, "a string");
    return text_;
}

Char Json::read_char(const Path &path) const {
    expect(path, Kind::String, "a string with one character");
    ::std::size_t length = 0;
    if (!rt::validate_utf8(text_, length) || length != 1) {
        path.fail("expected a string with one character");
    }
    return Char(char32_t{decode_utf8(text_)});
}

Bytes Json::read_bytes(const Path &path) const {
    expect(path, Kind::String, "a string in Base64");
    const auto fail = [&path] { path.fail("expected Base64 with padding"); };
    const auto sextet = [&fail](char c) -> ::std::uint32_t {
        if (c >= 'A' && c <= 'Z') {
            return static_cast<::std::uint32_t>(c - 'A');
        }
        if (c >= 'a' && c <= 'z') {
            return static_cast<::std::uint32_t>(c - 'a' + 26);
        }
        if (is_digit(c)) {
            return static_cast<::std::uint32_t>(c - '0' + 52);
        }
        if (c != '+' && c != '/') {
            fail();
        }
        return c == '+' ? 62U : 63U;
    };
    if (text_.size() % 4 != 0) {
        fail();
    }
    ::std::vector<::std::uint8_t> out;
    out.reserve(text_.size() / 4 * 3);
    for (::std::size_t i = 0; i < text_.size(); i += 4) {
        ::std::size_t count = 4;
        if (i + 4 == text_.size()) {
            count -= text_[i + 3] == '=' ? 1U : 0U;
            count -= count == 3 && text_[i + 2] == '=' ? 1U : 0U;
        }
        ::std::uint32_t group = 0;
        for (::std::size_t j = 0; j < 4; ++j) {
            group = (group << 6U) | (j < count ? sextet(text_[i + j]) : 0U);
        }
        // The bits that the padding cuts off are 0.
        if ((count == 2 && (group & 0xFFFFU) != 0) ||
            (count == 3 && (group & 0xFFU) != 0)) {
            fail();
        }
        for (::std::size_t j = 0; j + 1 < count; ++j) {
            out.push_back(
                static_cast<::std::uint8_t>((group >> (16U - 8U * j)) & 0xFFU));
        }
    }
    return Bytes(::std::move(out));
}

const ::std::vector<Json> &Json::read_array(const Path &path) const {
    expect(path, Kind::Array, "an array");
    return items_;
}

::std::vector<const Json *>
Json::read_object(const Path &path,
                  ::std::initializer_list<::std::string_view> keys) const {
    expect(path, Kind::Object, "an object");
    ::std::vector<const Json *> values(keys.size(), nullptr);
    for (::std::size_t i = 0; i < items_.size(); ++i) {
        ::std::size_t at = 0;
        for (const ::std::string_view key : keys) {
            if (key == keys_[i]) {
                break;
            }
            ++at;
        }
        if (at == values.size()) {
            path.field(keys_[i]).fail("unknown key");
        }
        values[at] = &items_[i];
    }
    ::std::size_t at = 0;
    for (const ::std::string_view key : keys) {
        if (values[at] == nullptr) {
            path.field(key).fail("missing key");
        }
        ++at;
    }
    return values;
}

const Json *Json::read_option(const Path &path) const {
    expect(path, Kind::Object, "an object");
    return items_.empty() ? nullptr : read_object(path, {"value"}).front();
}

Json::Constructor
Json::read_choice(const Path &path,
                  ::std::initializer_list<::std::string_view> names) const {
    expect(path, Kind::Object, "an object");
    if (items_.size() != 1) {
        path.fail("expected an object with one key");
    }
    ::std::size_t index = 0;
    for (const ::std::string_view name : names) {
        if (name == keys_.front()) {
            return {index, &items_.front()};
        }
        ++index;
    }
    path.field(keys_.front()).fail("unknown key");
}

::std::size_t
Json::read_name(const Path &path,
                ::std::initializer_list<::std::string_view> names) const {
    expect(path, Kind::String, "a string");
    ::std::size_t index = 0;
    for (const ::std::string_view name : names) {
        if (name == text_) {
            return index;
        }
        ++index;
    }
    path.fail("unknown constructor " + quoted(text_));
}

Json::Constructor
Json::read_constructor(const Path &path,
                       ::std::initializer_list<::std::string_view> names,
                       ::std::string_view bare) const {
    if (kind_ == Kind::String) {
        const ::std::size_t index = read_name(path, names);
        if (bare[index] != '1') {
            path.fail("the constructor " + quoted(text_) + " has fields");
        }
        return {index, nullptr};
    }
    expect(path, Kind::Object, "a constructor");
    const Constructor found = read_choice(path, names);
    if (bare[found.index] == '1') {
        path.fail("the constructor " + quoted(keys_.front()) +
                  " has no fields; expected a string");
    }
    return found;
}

/* Writers */

void write_unsigned(::std::string &out, ::std::uint64_t value) {
    write_shortest(out, value);
}
void write_signed(::std::string &out, ::std::int64_t value) {
    write_shortest(out, value);
}
void write_double(::std::string &out, double value, const Path &path) {
    write_real(out, value, path);
}
void write_float(::std::string &out, float value, const Path &path) {
    write_real(out, value, path);
}

void write_string(::std::string &out, ::std::string_view value) {
    constexpr ::std::string_view kHex = "0123456789abcdef";
    out.push_back('"');
    for (const char c : value) {
        const auto byte = static_cast<unsigned char>(c);
        if (c == '"' || c == '\\') {
            out.push_back('\\');
            out.push_back(c);
        } else if (byte < 0x20U) {
            out.append("\\u00");
            out.push_back(kHex[byte >> 4U]);
            out.push_back(kHex[byte & 0xFU]);
        } else {
            out.push_back(c);
        }
    }
    out.push_back('"');
}

void write_char(::std::string &out, Char value) {
    ::std::string text;
    append_utf8(text, value.value());
    write_string(out, text);
}

void write_bytes(::std::string &out, const Bytes &value) {
    constexpr ::std::string_view kDigits = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                           "abcdefghijklmnopqrstuvwxyz"
                                           "0123456789+/";
    const Bytes::View bytes = value.view();
    out.push_back('"');
    for (::std::size_t i = 0; i < bytes.size(); i += 3) {
        const ::std::size_t left = bytes.size() - i;
        const ::std::uint32_t group =
            (::std::uint32_t{bytes[i]} << 16U) |
            (left > 1 ? ::std::uint32_t{bytes[i + 1]} << 8U : 0U) |
            (left > 2 ? ::std::uint32_t{bytes[i + 2]} : 0U);
        out.push_back(kDigits[group >> 18U]);
        out.push_back(kDigits[(group >> 12U) & 0x3FU]);
        out.push_back(left > 1 ? kDigits[(group >> 6U) & 0x3FU] : '=');
        out.push_back(left > 2 ? kDigits[group & 0x3FU] : '=');
    }
    out.push_back('"');
}

} // namespace detail
} // namespace abi1
} // namespace leanfran
