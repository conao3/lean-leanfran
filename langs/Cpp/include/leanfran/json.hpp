#ifndef LEANFRAN_CPP_JSON_HPP
#define LEANFRAN_CPP_JSON_HPP

// JSON and JSON Schema of the generated types. This header does not include the
// runtime of the generated code.

#include "leanfran/types.hpp"

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace leanfran {
inline namespace abi1 {

enum class SchemaDialect { Draft2020_12, Draft07, OpenApi30 };

// The names in this namespace are for generated files.
namespace detail {

// The position in a value that is converted. A path refers to its parent, so it
// lives on the stack of the conversion.
class Path {
  public:
    // Values with more levels are rejected, because conversions are recursive.
    static constexpr ::std::uint32_t kMaxDepth = 10000;

    Path() noexcept = default;

    // The name must outlive the path.
    [[nodiscard]] Path field(::std::string_view name) const {
        return Path(*this, name, 0, 1);
    }
    [[nodiscard]] Path item(::std::size_t index) const {
        return Path(*this, {}, index, 1);
    }
    // The key of a constructor in JSON, which is not a level of the value.
    [[nodiscard]] Path constructor(::std::string_view name) const {
        return Path(*this, name, 0, 0);
    }
    // `$.lines[2].label`
    [[nodiscard]] ::std::string text() const;
    [[noreturn]] void fail(const ::std::string &message) const;

  private:
    Path(const Path &parent, ::std::string_view name, ::std::size_t index,
         ::std::uint32_t levels)
        : parent_(&parent), name_(name), index_(index),
          depth_(parent.depth_ + levels) {
        if (depth_ > kMaxDepth) {
            parent.fail_depth();
        }
    }
    [[noreturn]] void fail_depth() const;

    const Path *parent_ = nullptr;
    // Without data for an item.
    ::std::string_view name_;
    ::std::size_t index_ = 0;
    ::std::uint32_t depth_ = 0;
};

// A parsed JSON value. The readers throw `ValidationError` for a value of
// another type. They have one name for each Lean type, because the C++ types of
// two Lean types can be the same on one platform and differ on another.
class Json {
  public:
    // The constructor of an inductive type: its index, and its fields unless
    // the value is a bare name.
    struct Constructor {
        ::std::size_t index;
        const Json *fields;
    };

    // Strict JSON in UTF-8 with at most 128 levels, unique keys, and numbers of
    // at most 4096 characters.
    [[nodiscard]] static Json parse(::std::string_view text);

    void read_unit(const Path &path) const;
    [[nodiscard]] bool read_bool(const Path &path) const;
    [[nodiscard]] ::std::uint64_t read_unsigned(const Path &path,
                                                ::std::uint64_t largest) const;
    [[nodiscard]] ::std::int64_t read_signed(const Path &path,
                                             ::std::int64_t smallest,
                                             ::std::int64_t largest) const;
    [[nodiscard]] Nat read_nat(const Path &path) const;
    [[nodiscard]] Int read_int(const Path &path) const;
    [[nodiscard]] double read_double(const Path &path) const;
    [[nodiscard]] float read_float(const Path &path) const;
    [[nodiscard]] ::std::string read_string(const Path &path) const;
    [[nodiscard]] Char read_char(const Path &path) const;
    [[nodiscard]] Bytes read_bytes(const Path &path) const;
    [[nodiscard]] const ::std::vector<Json> &read_array(const Path &path) const;
    // The values of `keys`, which must be the keys of the object.
    [[nodiscard]] ::std::vector<const Json *>
    read_object(const Path &path,
                ::std::initializer_list<::std::string_view> keys) const;
    // The value of an option, or null for `{}`.
    [[nodiscard]] const Json *read_option(const Path &path) const;
    // The value of the only key, which must be one of `names`.
    [[nodiscard]] Constructor
    read_choice(const Path &path,
                ::std::initializer_list<::std::string_view> names) const;
    // The index of a string in `names`.
    [[nodiscard]] ::std::size_t
    read_name(const Path &path,
              ::std::initializer_list<::std::string_view> names) const;
    // `"name"` for a constructor without fields and `{"name":{...}}` for
    // others. `bare` has one character for each name, `1` for a bare name.
    [[nodiscard]] Constructor
    read_constructor(const Path &path,
                     ::std::initializer_list<::std::string_view> names,
                     ::std::string_view bare) const;

  private:
    class Parser;
    enum class Kind : ::std::uint8_t {
        Null,
        False,
        True,
        Number,
        String,
        Array,
        Object
    };

    explicit Json(Kind kind) : kind_(kind) {}
    void expect(const Path &path, Kind kind, const char *expected) const;
    [[nodiscard]] Int integer(const Path &path) const;

    Kind kind_;
    // The token of a number or the value of a string.
    ::std::string text_;
    // The items of an array or the values of an object.
    ::std::vector<Json> items_;
    ::std::vector<::std::string> keys_;
};

// These functions append to `out`. A string must be valid UTF-8.
void write_unsigned(::std::string &out, ::std::uint64_t value);
void write_signed(::std::string &out, ::std::int64_t value);
void write_double(::std::string &out, double value, const Path &path);
void write_float(::std::string &out, float value, const Path &path);
void write_string(::std::string &out, ::std::string_view value);
void write_char(::std::string &out, Char value);
void write_bytes(::std::string &out, const Bytes &value);

// The value of a box, unless it was moved to another box.
template <class T>
[[nodiscard]] const T &present(const Box<T> &box, const Path &path) {
    if (box.empty()) {
        path.fail("the value was moved from");
    }
    return *box;
}

// Selects an overload for a result type.
template <class T> struct Tag {};

// Marks the constructors that do not check invariants.
struct Raw {
    explicit Raw() = default;
};

// Builds values that Lean computed or that a check follows, and reads the state
// of a generated class.
struct Access {
    template <class T, class... Args>
    [[nodiscard]] static T make(Args &&...args) {
        return T(Raw(), ::std::forward<Args>(args)...);
    }
    template <class T>
    [[nodiscard]] static const auto &state(const T &value) noexcept {
        return value.state_;
    }
};

// `value`, unless Lean would reject it.
template <class T> [[nodiscard]] T checked(T value) {
    leanfran_check(value, Path());
    return value;
}

// Whether two string literals have the same text.
template <::std::size_t N, ::std::size_t M>
[[nodiscard]] consteval bool same_text(const char (&a)[N], const char (&b)[M]) {
    return ::std::string_view(a, N - 1) == ::std::string_view(b, M - 1);
}

} // namespace detail

/* The functions for every generated type, enumerations included */

// Throws `ValidationError` when Lean would reject the value.
template <class T> void validate(const T &value) {
    leanfran_check(value, detail::Path());
}

template <class T> [[nodiscard]] ::std::string to_json(const T &value) {
    const detail::Path root;
    leanfran_check(value, root);
    ::std::string out;
    leanfran_write(out, value, root);
    return out;
}

template <class T> [[nodiscard]] T from_json(::std::string_view text) {
    const detail::Json json = detail::Json::parse(text);
    const detail::Path root;
    T value = leanfran_read(detail::Tag<T>(), json, root);
    leanfran_check(value, root);
    return value;
}

template <class T>
[[nodiscard]] ::std::string
json_schema(SchemaDialect dialect = SchemaDialect::Draft2020_12) {
    return leanfran_schema(detail::Tag<T>(), dialect);
}

} // namespace abi1
} // namespace leanfran

#endif
