// Compares leanfran::rt::bignum with the vectors that compiled Lean printed,
// and checks the behavior that the vectors cannot express.
#include "leanfran/detail/bignum_api.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <functional>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

// libc++ of macOS has no `std::from_chars` for `double` before macOS 26.
#if !defined(__APPLE__) || (defined(__MAC_OS_X_VERSION_MIN_REQUIRED) &&        \
                            __MAC_OS_X_VERSION_MIN_REQUIRED >= 260000)
#define LEANFRAN_TEST_FROM_CHARS
#include <charconv>
#endif

namespace {

namespace bn = leanfran::rt::bignum;
using bn::BigInt;
using bn::BigUInt;
using Args = std::vector<std::string>;

int failures = 0;

void check(bool ok, const std::string &what) {
    if (!ok && ++failures <= 20) {
        std::printf("FAIL %.400s\n", what.c_str());
    }
}

// Hexadecimal conversions that share no code with the runtime.
std::uint32_t nibble(char c) {
    return static_cast<std::uint32_t>(
        std::string_view("0123456789abcdef").find(c));
}

BigUInt nat(const std::string &hex) {
    BigUInt out;
    if (hex == "0") {
        return out;
    }
    out.limbs.assign((hex.size() + 7) / 8, 0U);
    for (std::size_t i = 0; i < hex.size(); ++i) {
        const std::size_t place = hex.size() - 1 - i;
        out.limbs[place / 8] |= nibble(hex[i]) << (place % 8 * 4);
    }
    return out;
}

BigInt integer(const std::string &hex) {
    const bool negative = hex.front() == '-';
    return BigInt{negative, nat(negative ? hex.substr(1) : hex)};
}

std::uint64_t word(const std::string &hex) {
    std::uint64_t out = 0;
    for (const char c : hex) {
        out = out << 4U | nibble(c);
    }
    return out;
}

std::string hex_word(std::uint64_t v) {
    std::string out;
    do {
        out.insert(out.begin(), "0123456789abcdef"[v & 15U]);
        v >>= 4U;
    } while (v != 0);
    return out;
}

// Prints a leading zero limb and a negative zero, so that they never match.
std::string hex(const BigUInt &v) {
    if (v.limbs.empty()) {
        return "0";
    }
    if (v.limbs.back() == 0) {
        return "not-normalized";
    }
    std::string out = hex_word(v.limbs.back());
    for (std::size_t i = v.limbs.size() - 1; i-- > 0;) {
        const std::string limb = hex_word(v.limbs[i]);
        out += std::string(8 - limb.size(), '0') + limb;
    }
    return out;
}

std::string hex(const BigInt &v) {
    return (v.negative ? "-" : "") + hex(v.mag);
}

std::string bits(double v) { return hex_word(std::bit_cast<std::uint64_t>(v)); }
std::string bits(float v) { return hex_word(std::bit_cast<std::uint32_t>(v)); }

using Op = std::function<std::string(const Args &)>;

Op nat_op(BigUInt (*f)(const BigUInt &, const BigUInt &)) {
    return [f](const Args &a) { return hex(f(nat(a[0]), nat(a[1]))); };
}

Op word_op(BigUInt (*f)(const BigUInt &, std::uint64_t)) {
    return [f](const Args &a) { return hex(f(nat(a[0]), word(a[1]))); };
}

Op int_op(BigInt (*f)(const BigInt &, const BigInt &)) {
    return [f](const Args &a) { return hex(f(integer(a[0]), integer(a[1]))); };
}

std::string divmod(const Args &a) {
    BigUInt q;
    BigUInt r;
    bn::divmod(nat(a[0]), nat(a[1]), q, r);
    // The results may replace the arguments.
    BigUInt x = nat(a[0]);
    BigUInt y = nat(a[1]);
    bn::divmod(x, y, x, y);
    check(hex(x) == hex(q) && hex(y) == hex(r), "aliased divmod " + a[0]);
    x = nat(a[0]);
    y = nat(a[1]);
    bn::divmod(x, y, y, x);
    check(hex(y) == hex(q) && hex(x) == hex(r), "swapped divmod " + a[0]);
    return hex(q) + " " + hex(r);
}

std::string nat_dec(const Args &a) {
    const std::string text = bn::to_dec(nat(a[0]));
    BigUInt back;
    check(bn::parse_nat(text, back) && hex(back) == a[0], "parse_nat " + text);
    check(bn::parse_nat("00" + text, back) && hex(back) == a[0],
          "parse_nat 00" + text);
    return text;
}

std::string int_dec(const Args &a) {
    const std::string text = bn::to_dec(integer(a[0]));
    BigInt back;
    check(bn::parse_int(text, back) && hex(back) == a[0], "parse_int " + text);
    return text;
}

std::string dec64(const Args &a) {
    double out = 0;
    const bool finite = bn::decimal_to_double(a[0], out);
    const std::uint64_t magnitude =
        std::bit_cast<std::uint64_t>(out) & 0x7FFFFFFFFFFFFFFFU;
    check(finite == (magnitude < 0x7FF0000000000000U), "finite " + a[0]);
#ifdef LEANFRAN_TEST_FROM_CHARS
    // The conversion of the C++ library is a second oracle.
    double library = 0;
    const char *end = a[0].data() + a[0].size();
    const auto parsed = std::from_chars(a[0].data(), end, library);
    if (parsed.ec == std::errc()) {
        check(parsed.ptr == end && bits(library) == bits(out),
              "from_chars " + a[0]);
    }
#endif
    return bits(out);
}

const std::map<std::string, Op> &operations() {
    static const std::map<std::string, Op> table = {
        {"nadd", nat_op(bn::add)},
        {"nsub", nat_op(bn::sub_trunc)},
        {"nmul", nat_op(bn::mul)},
        {"ndivmod", divmod},
        {"ngcd",
         [](const Args &a) { return hex(bn::gcd(nat(a[0]), nat(a[1]))); }},
        {"nand", nat_op(bn::bit_and)},
        {"nor", nat_op(bn::bit_or)},
        {"nxor", nat_op(bn::bit_xor)},
        {"ncmp",
         [](const Args &a) {
             return std::to_string(bn::cmp(nat(a[0]), nat(a[1])));
         }},
        {"nlog2", [](const Args &a) { return hex_word(bn::log2(nat(a[0]))); }},
        {"npow", word_op(bn::pow)},
        {"nshl", word_op(bn::shl)},
        {"nshr", word_op(bn::shr)},
        {"ndec", nat_dec},
        {"nfloat",
         [](const Args &a) {
             const BigUInt v = nat(a[0]);
             return bits(bn::to_double(v)) + " " + bits(bn::to_float(v));
         }},
        {"ineg", [](const Args &a) { return hex(bn::neg(integer(a[0]))); }},
        {"iadd", int_op(bn::add)},
        {"isub", int_op(bn::sub)},
        {"imul", int_op(bn::mul)},
        {"itdiv", int_op(bn::tdiv)},
        {"itmod", int_op(bn::tmod)},
        {"iediv", int_op(bn::ediv)},
        {"iemod", int_op(bn::emod)},
        {"ifdiv", int_op(bn::fdiv)},
        {"ifmod", int_op(bn::fmod)},
        {"icmp",
         [](const Args &a) {
             return std::to_string(bn::cmp(integer(a[0]), integer(a[1])));
         }},
        {"idec", int_dec},
        {"ifloat",
         [](const Args &a) {
             const BigInt v = integer(a[0]);
             return bits(bn::to_double(v)) + " " + bits(bn::to_float(v));
         }},
        {"dec64", dec64},
    };
    return table;
}

std::size_t run_vectors(const char *path) {
    std::ifstream file(path);
    std::map<std::string, std::size_t> seen;
    std::size_t count = 0;
    for (std::string line; std::getline(file, line); ++count) {
        const std::size_t equal = line.find(" = ");
        if (equal == std::string::npos) {
            check(false, "malformed line: " + line);
            continue;
        }
        std::istringstream left(line.substr(0, equal));
        std::string name;
        left >> name;
        Args args;
        for (std::string arg; left >> arg;) {
            args.push_back(arg);
        }
        const auto op = operations().find(name);
        if (op == operations().end()) {
            check(false, "unknown operation: " + name);
            continue;
        }
        ++seen[name];
        const std::string actual = op->second(args);
        check(actual == line.substr(equal + 3), line + " but got " + actual);
    }
    for (const auto &entry : operations()) {
        check(seen[entry.first] > 0, "no vector for " + entry.first);
    }
    return count;
}

void check_words() {
    constexpr std::int64_t kMin = std::numeric_limits<std::int64_t>::min();
    constexpr std::int64_t kMax = std::numeric_limits<std::int64_t>::max();
    for (const std::int64_t v : {std::int64_t{0}, std::int64_t{1},
                                 std::int64_t{-1}, kMin, kMin + 1, kMax}) {
        std::int64_t back = 7;
        check(bn::to_dec(bn::from_i64(v)) == std::to_string(v), "from_i64");
        check(bn::to_i64(bn::from_i64(v), back) && back == v, "to_i64");
    }
    for (const std::uint64_t v :
         {std::uint64_t{0}, std::uint64_t{0xFFFFFFFF}, std::uint64_t{1} << 32U,
          std::numeric_limits<std::uint64_t>::max()}) {
        std::uint64_t back = 7;
        check(hex(bn::from_u64(v)) == hex_word(v), "from_u64");
        check(bn::to_u64(bn::from_u64(v), back) && back == v, "to_u64");
    }
    std::uint64_t u = 7;
    std::int64_t i = 7;
    check(!bn::to_u64(nat("10000000000000000"), u) && u == 7, "to_u64 2^64");
    check(!bn::to_i64(integer("8000000000000000"), i), "to_i64 2^63");
    check(!bn::to_i64(integer("-8000000000000001"), i), "to_i64 -2^63-1");
    check(!bn::to_i64(integer("-10000000000000000"), i), "to_i64 -2^64");
    check(i == 7, "to_i64 changed its output");
}

void check_extremes() {
    constexpr std::uint64_t kHuge = std::numeric_limits<std::uint64_t>::max();
    check(hex(bn::pow(nat("0"), kHuge)) == "0", "0 ^ huge");
    check(hex(bn::pow(nat("1"), kHuge)) == "1", "1 ^ huge");
    check(hex(bn::shl(nat("0"), kHuge)) == "0", "0 << huge");
    check(hex(bn::shr(nat("123456789abcdef01"), kHuge)) == "0", "n >> huge");
}

void check_syntax() {
    using namespace std::string_view_literals;
    for (const std::string_view text :
         {""sv, "-"sv, "+1"sv, " 1"sv, "1 "sv, "1_000"sv, "0x10"sv, "--1"sv,
          "1-"sv, "12a"sv, "1\0"sv, "1.0"sv, "\xEF\xBC\x91"sv}) {
        BigUInt n = nat("7");
        BigInt i = integer("7");
        check(!bn::parse_nat(text, n) && hex(n) == "7",
              "parse_nat accepts " + std::string(text));
        check(!bn::parse_int(text, i) && hex(i) == "7",
              "parse_int accepts " + std::string(text));
    }
    BigUInt n;
    BigInt i;
    check(!bn::parse_nat("-1", n), "parse_nat accepts -1");
    check(bn::parse_int("-000", i) && hex(i) == "0", "parse_int -000");

    for (const std::string_view text :
         {""sv,         "-"sv,    "+1"sv,    " 1"sv,    "1 "sv,  "01"sv,
          "-01"sv,      "1."sv,   ".5"sv,    "1e"sv,    "1e+"sv, "1e-"sv,
          "1e+-1"sv,    "1.e1"sv, "1e1.0"sv, "0x1p3"sv, "NaN"sv, "inf"sv,
          "Infinity"sv, "1,5"sv,  "1eE1"sv,  "1\0"sv}) {
        double out = 7;
        check(!bn::decimal_to_double(text, out) && bits(out) == bits(7.0),
              "decimal_to_double accepts " + std::string(text));
    }
}

void check_decimal(const std::string &text, std::uint64_t expected) {
    double out = 7;
    const bool finite = bn::decimal_to_double(text, out);
    check(finite == (expected << 1U != 0xFFE0000000000000U) &&
              std::bit_cast<std::uint64_t>(out) == expected,
          "decimal_to_double " + text + " got " + bits(out));
}

// Exponents and lengths that are out of reach for the Lean oracle.
void check_long_decimals() {
    constexpr std::uint64_t kSign = 0x8000000000000000U;
    constexpr std::uint64_t kInfinity = 0x7FF0000000000000U;
    constexpr std::uint64_t kOne = 0x3FF0000000000000U;
    const std::string nines(40, '9');
    const std::string zeros(100000, '0');
    check_decimal("1e" + nines, kInfinity);
    check_decimal("-1e" + nines, kInfinity | kSign);
    check_decimal("1e-" + nines, 0);
    check_decimal("-1e-" + nines, kSign);
    check_decimal("0e" + nines, 0);
    check_decimal("-0.0e" + nines, kSign);
    check_decimal("1e000000000000000000000000000000", kOne);
    check_decimal("1" + zeros + "e-100000", kOne);
    check_decimal("0." + zeros + "1e100001", kOne);
    check_decimal("1" + zeros, kInfinity);
    check_decimal("0." + zeros + "1", 0);
    // 1 + 2^-53 is a tie, which a digit far behind it breaks.
    const std::string tie =
        "1.00000000000000011102230246251565404236316680908203125";
    check_decimal(tie, kOne);
    check_decimal(tie + zeros, kOne);
    check_decimal(tie + zeros + "1", kOne + 1);
}

} // namespace

int main(int argc, char **argv) {
    if (argc != 2) {
        std::fputs("usage: runner VECTORS\n", stderr);
        return 2;
    }
    const std::size_t count = run_vectors(argv[1]);
    check_words();
    check_extremes();
    check_syntax();
    check_long_decimals();
    std::printf("%zu vectors, %d failures\n", count, failures);
    return failures == 0 ? 0 : 1;
}
