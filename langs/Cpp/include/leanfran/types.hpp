#ifndef LEANFRAN_CPP_TYPES_HPP
#define LEANFRAN_CPP_TYPES_HPP

// The C++ types of Lean values in public headers. This header does not include
// the runtime of the generated code.

#include "leanfran/detail/bignum_api.hpp"
#include "leanfran/version.hpp"

#include <atomic>
#include <compare>
#include <concepts>
#include <initializer_list>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <variant>

namespace leanfran {
inline namespace abi1 {

/* Errors */

// A value that the Lean type does not have. `path` names the field of the
// argument, and is empty for the value itself.
class ValidationError : public ::std::runtime_error {
  public:
    ValidationError(const ::std::string &path, const ::std::string &message)
        : ::std::runtime_error(path.empty() ? message : path + ": " + message),
          detail_(::std::make_shared<const Detail>(Detail{path, message})) {}

    [[nodiscard]] const ::std::string &path() const noexcept {
        return detail_->path;
    }
    [[nodiscard]] const ::std::string &message() const noexcept {
        return detail_->message;
    }

  private:
    struct Detail {
        ::std::string path;
        ::std::string message;
    };
    // A copy of an exception must not throw.
    ::std::shared_ptr<const Detail> detail_;
};

// An error of `IO`. `what()` is the text of Lean's `IO.Error`, and `code` the
// number of the error of the operating system, or 0.
class IoError : public ::std::runtime_error {
  public:
    explicit IoError(const ::std::string &message, ::std::uint32_t code = 0)
        : ::std::runtime_error(message), code_(code) {}

    [[nodiscard]] ::std::uint32_t code() const noexcept { return code_; }

  private:
    ::std::uint32_t code_;
};

/* Small values */

struct Unit {
    friend constexpr bool operator==(Unit, Unit) noexcept = default;
    friend constexpr ::std::strong_ordering
    operator<=>(Unit, Unit) noexcept = default;
};

// A Unicode scalar value.
class Char {
  public:
    constexpr Char() noexcept = default;
    constexpr explicit Char(char32_t value) : value_(value) {
        if (!valid(value)) {
            throw ValidationError("", "not a Unicode scalar value");
        }
    }

    [[nodiscard]] static constexpr bool valid(char32_t value) noexcept {
        return value < 0xD800 || (value > 0xDFFF && value <= 0x10FFFF);
    }
    [[nodiscard]] constexpr char32_t value() const noexcept { return value_; }

    friend constexpr bool operator==(Char, Char) noexcept = default;
    friend constexpr ::std::strong_ordering
    operator<=>(Char, Char) noexcept = default;

  private:
    char32_t value_ = 0;
};

// The value of a `ByteArray`.
class Bytes {
  public:
    using View = ::std::span<const ::std::uint8_t>;

    Bytes() noexcept = default;
    explicit Bytes(::std::vector<::std::uint8_t> data) noexcept
        : data_(::std::move(data)) {}
    explicit Bytes(View data) : data_(data.begin(), data.end()) {}
    Bytes(::std::initializer_list<::std::uint8_t> data) : data_(data) {}

    [[nodiscard]] View view() const noexcept { return data_; }
    [[nodiscard]] const ::std::vector<::std::uint8_t> &vector() const noexcept {
        return data_;
    }
    [[nodiscard]] ::std::vector<::std::uint8_t> &vector() noexcept {
        return data_;
    }
    [[nodiscard]] const ::std::uint8_t *data() const noexcept {
        return data_.data();
    }
    [[nodiscard]] ::std::size_t size() const noexcept { return data_.size(); }
    [[nodiscard]] bool empty() const noexcept { return data_.empty(); }
    [[nodiscard]] auto begin() const noexcept { return data_.begin(); }
    [[nodiscard]] auto end() const noexcept { return data_.end(); }

    friend bool operator==(const Bytes &, const Bytes &) noexcept = default;
    friend ::std::strong_ordering operator<=>(const Bytes &,
                                              const Bytes &) noexcept = default;

  private:
    ::std::vector<::std::uint8_t> data_;
};

// The value of an `Except E A`. The two types can be the same.
template <class E, class A> class Except {
  public:
    [[nodiscard]] static Except ok(A value) {
        return Except(::std::in_place_index<1>, ::std::move(value));
    }
    [[nodiscard]] static Except error(E error) {
        return Except(::std::in_place_index<0>, ::std::move(error));
    }

    [[nodiscard]] bool is_ok() const noexcept { return state_.index() == 1; }
    // Whether an exception during an assignment left neither of the two.
    [[nodiscard]] bool valueless_by_exception() const noexcept {
        return state_.valueless_by_exception();
    }
    [[nodiscard]] explicit operator bool() const noexcept { return is_ok(); }

    // The value and the error throw `::std::bad_variant_access` when the other
    // one is present.
    [[nodiscard]] const A &value() const & { return ::std::get<1>(state_); }
    [[nodiscard]] A &&value() && { return ::std::get<1>(::std::move(state_)); }
    [[nodiscard]] const E &error() const & { return ::std::get<0>(state_); }
    [[nodiscard]] E &&error() && { return ::std::get<0>(::std::move(state_)); }

    friend bool operator==(const Except &, const Except &) = default;

  private:
    template <::std::size_t Index, class T>
    Except(::std::in_place_index_t<Index> index, T &&value)
        : state_(index, ::std::forward<T>(value)) {}

    ::std::variant<E, A> state_;
};

/* Numbers */

template <class T>
concept NativeInteger =
    ::std::integral<T> && !::std::same_as<T, bool> &&
    !::std::same_as<T, char> && !::std::same_as<T, wchar_t> &&
    !::std::same_as<T, char8_t> && !::std::same_as<T, char16_t> &&
    !::std::same_as<T, char32_t> && sizeof(T) <= sizeof(::std::uint64_t);

// A natural number of any size. A difference that would be negative is 0, a
// quotient by 0 is 0, and the remainder of `a` by 0 is `a`, as in Lean.
class Nat {
  public:
    Nat() noexcept = default;
    template <NativeInteger T> Nat(T value) {
        if constexpr (::std::signed_integral<T>) {
            if (value < 0) {
                throw ValidationError("", "expected a natural number");
            }
        }
        word_ = static_cast<::std::uint64_t>(value);
    }
    explicit Nat(rt::bignum::BigUInt value) {
        value.normalize();
        if (!rt::bignum::to_u64(value, word_)) {
            word_ = 0;
            big_ = ::std::move(value);
        }
    }

    // Reads decimal digits.
    [[nodiscard]] static Nat parse(::std::string_view text) {
        rt::bignum::BigUInt value;
        if (!rt::bignum::parse_nat(text, value)) {
            throw ValidationError("",
                                  "expected the digits of a natural number");
        }
        return Nat(::std::move(value));
    }
    [[nodiscard]] ::std::string to_string() const {
        return rt::bignum::to_dec(magnitude());
    }

    [[nodiscard]] ::std::optional<::std::uint64_t> to_uint64() const noexcept {
        return is_word() ? ::std::optional(word_) : ::std::nullopt;
    }
    [[nodiscard]] double to_double() const noexcept {
        return is_word() ? static_cast<double>(word_)
                         : rt::bignum::to_double(big_);
    }
    [[nodiscard]] rt::bignum::BigUInt magnitude() const {
        return is_word() ? rt::bignum::from_u64(word_) : big_;
    }

    friend Nat operator+(const Nat &a, const Nat &b) {
        ::std::uint64_t r = 0;
        if (words(a, b) && !__builtin_add_overflow(a.word_, b.word_, &r)) {
            return r;
        }
        return Nat(rt::bignum::add(a.magnitude(), b.magnitude()));
    }
    friend Nat operator-(const Nat &a, const Nat &b) {
        if (words(a, b)) {
            return a.word_ < b.word_ ? 0U : a.word_ - b.word_;
        }
        return Nat(rt::bignum::sub_trunc(a.magnitude(), b.magnitude()));
    }
    friend Nat operator*(const Nat &a, const Nat &b) {
        ::std::uint64_t r = 0;
        if (words(a, b) && !__builtin_mul_overflow(a.word_, b.word_, &r)) {
            return r;
        }
        return Nat(rt::bignum::mul(a.magnitude(), b.magnitude()));
    }
    friend Nat operator/(const Nat &a, const Nat &b) {
        if (words(a, b)) {
            return b.word_ == 0 ? 0U : a.word_ / b.word_;
        }
        return divmod(a, b).first;
    }
    friend Nat operator%(const Nat &a, const Nat &b) {
        if (words(a, b)) {
            return b.word_ == 0 ? a.word_ : a.word_ % b.word_;
        }
        return divmod(a, b).second;
    }

    friend bool operator==(const Nat &a, const Nat &b) noexcept {
        return (a <=> b) == 0;
    }
    friend ::std::strong_ordering operator<=>(const Nat &a,
                                              const Nat &b) noexcept {
        if (words(a, b)) {
            return a.word_ <=> b.word_;
        }
        if (a.is_word() || b.is_word()) {
            return a.is_word() ? ::std::strong_ordering::less
                               : ::std::strong_ordering::greater;
        }
        return rt::bignum::cmp(a.big_, b.big_) <=> 0;
    }

  private:
    [[nodiscard]] bool is_word() const noexcept { return big_.is_zero(); }
    [[nodiscard]] static bool words(const Nat &a, const Nat &b) noexcept {
        return a.is_word() && b.is_word();
    }
    [[nodiscard]] static ::std::pair<Nat, Nat> divmod(const Nat &a,
                                                      const Nat &b) {
        rt::bignum::BigUInt q;
        rt::bignum::BigUInt r;
        rt::bignum::divmod(a.magnitude(), b.magnitude(), q, r);
        return {Nat(::std::move(q)), Nat(::std::move(r))};
    }

    ::std::uint64_t word_ = 0;
    // The value when it has more than 64 bits, otherwise 0.
    rt::bignum::BigUInt big_;
};

// An integer of any size. `/` and `%` are those of Lean: the remainder is never
// negative. `tdiv` and `tmod` round toward 0, as C++ does.
class Int {
  public:
    Int() noexcept = default;
    template <NativeInteger T> Int(T value) {
        if constexpr (::std::unsigned_integral<T>) {
            if (!::std::in_range<::std::int64_t>(value)) {
                big_ = {false, rt::bignum::from_u64(value)};
                return;
            }
        }
        word_ = static_cast<::std::int64_t>(value);
    }
    Int(const Nat &value) : Int(rt::bignum::BigInt{false, value.magnitude()}) {}
    explicit Int(rt::bignum::BigInt value) {
        value.normalize();
        if (!rt::bignum::to_i64(value, word_)) {
            word_ = 0;
            big_ = ::std::move(value);
        }
    }

    // Reads decimal digits with an optional `-`.
    [[nodiscard]] static Int parse(::std::string_view text) {
        rt::bignum::BigInt value;
        if (!rt::bignum::parse_int(text, value)) {
            throw ValidationError("", "expected the digits of an integer");
        }
        return Int(::std::move(value));
    }
    [[nodiscard]] ::std::string to_string() const {
        return rt::bignum::to_dec(big());
    }

    [[nodiscard]] ::std::optional<::std::int64_t> to_int64() const noexcept {
        return is_word() ? ::std::optional(word_) : ::std::nullopt;
    }
    [[nodiscard]] double to_double() const noexcept {
        return is_word() ? static_cast<double>(word_)
                         : rt::bignum::to_double(big_);
    }
    [[nodiscard]] rt::bignum::BigInt big() const {
        return is_word() ? rt::bignum::from_i64(word_) : big_;
    }

    friend Int operator-(const Int &a) { return Int() - a; }
    friend Int operator+(const Int &a, const Int &b) {
        ::std::int64_t r = 0;
        if (words(a, b) && !__builtin_add_overflow(a.word_, b.word_, &r)) {
            return r;
        }
        return Int(rt::bignum::add(a.big(), b.big()));
    }
    friend Int operator-(const Int &a, const Int &b) {
        ::std::int64_t r = 0;
        if (words(a, b) && !__builtin_sub_overflow(a.word_, b.word_, &r)) {
            return r;
        }
        return Int(rt::bignum::sub(a.big(), b.big()));
    }
    friend Int operator*(const Int &a, const Int &b) {
        ::std::int64_t r = 0;
        if (words(a, b) && !__builtin_mul_overflow(a.word_, b.word_, &r)) {
            return r;
        }
        return Int(rt::bignum::mul(a.big(), b.big()));
    }
    friend Int operator/(const Int &a, const Int &b) {
        return Int(rt::bignum::ediv(a.big(), b.big()));
    }
    friend Int operator%(const Int &a, const Int &b) {
        return Int(rt::bignum::emod(a.big(), b.big()));
    }
    [[nodiscard]] friend Int tdiv(const Int &a, const Int &b) {
        return Int(rt::bignum::tdiv(a.big(), b.big()));
    }
    [[nodiscard]] friend Int tmod(const Int &a, const Int &b) {
        return Int(rt::bignum::tmod(a.big(), b.big()));
    }

    friend bool operator==(const Int &a, const Int &b) noexcept {
        return (a <=> b) == 0;
    }
    friend ::std::strong_ordering operator<=>(const Int &a,
                                              const Int &b) noexcept {
        if (words(a, b)) {
            return a.word_ <=> b.word_;
        }
        // The big one is further from 0 than every number of 64 bits.
        if (a.is_word()) {
            return b.big_.negative ? ::std::strong_ordering::greater
                                   : ::std::strong_ordering::less;
        }
        if (b.is_word()) {
            return a.big_.negative ? ::std::strong_ordering::less
                                   : ::std::strong_ordering::greater;
        }
        return rt::bignum::cmp(a.big_, b.big_) <=> 0;
    }

  private:
    [[nodiscard]] bool is_word() const noexcept { return big_.is_zero(); }
    [[nodiscard]] static bool words(const Int &a, const Int &b) noexcept {
        return a.is_word() && b.is_word();
    }

    ::std::int64_t word_ = 0;
    // The value when it does not fit in 64 bits, otherwise 0.
    rt::bignum::BigInt big_;
};

/* Recursive types */

namespace detail {

struct BoxNode {
    void (*destroy)(BoxNode *) noexcept;
    ::std::atomic<::std::size_t> owners{1};
    BoxNode *next = nullptr;
};

// The nodes that wait for their destruction on this thread. The destructor of a
// node appends the nodes that it owned instead of destroying them, so a deep
// value needs no deep call stack.
struct BoxQueue {
    BoxNode *head = nullptr;
    bool running = false;
};
inline thread_local constinit BoxQueue box_queue{};

inline void release(BoxNode *node) noexcept {
    if (node == nullptr ||
        node->owners.fetch_sub(1, ::std::memory_order_acq_rel) != 1) {
        return;
    }
    BoxQueue &queue = box_queue;
    node->next = queue.head;
    queue.head = node;
    if (queue.running) {
        return;
    }
    queue.running = true;
    while (queue.head != nullptr) {
        BoxNode *const first = queue.head;
        queue.head = first->next;
        first->destroy(first);
    }
    queue.running = false;
}

} // namespace detail

// A field whose type contains itself; `T` can be incomplete where a `Box<T>` is
// declared. The value does not change, so copies share it. A box that was moved
// from can only be assigned or destroyed.
template <class T> class Box {
  public:
    explicit Box(T value) : node_(new Node(::std::move(value))) {}
    Box(const Box &other) noexcept : node_(other.node_) {
        if (node_ != nullptr) {
            node_->owners.fetch_add(1, ::std::memory_order_relaxed);
        }
    }
    Box(Box &&other) noexcept : node_(::std::exchange(other.node_, nullptr)) {}
    Box &operator=(Box other) noexcept {
        ::std::swap(node_, other.node_);
        return *this;
    }
    ~Box() { detail::release(node_); }

    // Whether the value was moved to another box.
    [[nodiscard]] bool empty() const noexcept { return node_ == nullptr; }
    [[nodiscard]] const T &operator*() const noexcept {
        return static_cast<const Node *>(node_)->value;
    }
    [[nodiscard]] const T *operator->() const noexcept { return &**this; }

    friend bool operator==(const Box &a, const Box &b) {
        return a.node_ == b.node_ || (!a.empty() && !b.empty() && *a == *b);
    }

  private:
    struct Node : detail::BoxNode {
        explicit Node(T &&v)
            : detail::BoxNode{&destroy_node}, value(::std::move(v)) {}
        static void destroy_node(detail::BoxNode *node) noexcept {
            delete static_cast<Node *>(node);
        }
        T value;
    };

    detail::BoxNode *node_;
};

} // namespace abi1
} // namespace leanfran

#endif
