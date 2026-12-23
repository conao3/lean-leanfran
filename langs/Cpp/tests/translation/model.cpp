// Runs the operations of LeanCppLib.Cpp as C++20.
//   model --inputs           writes the lines <type> <operation> <a> <b>
//   model < lines            writes <line> = <result>
//   model --traps < lines    runs each line in a process of its own and writes
//   <line> = <result or diagnostic>
#include <sys/wait.h>
#include <unistd.h>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace {

template <class T> std::string text(T value) {
    if constexpr (std::numeric_limits<T>::is_signed)
        return std::to_string(static_cast<long long>(value));
    else
        return std::to_string(static_cast<unsigned long long>(value));
}

template <class T> T parse(const std::string &word) {
    if constexpr (std::numeric_limits<T>::is_signed)
        return static_cast<T>(std::stoll(word));
    else
        return static_cast<T>(std::stoull(word));
}

template <class T>
std::string run(const std::string &op, T a, const std::string &word) {
    if (op == "shl")
        return text<T>(a << std::stoi(word));
    if (op == "shr")
        return text<T>(a >> std::stoi(word));
    volatile T right = parse<T>(word);
    const T b = right;
    if (op == "add")
        return text<T>(a + b);
    if (op == "sub")
        return text<T>(a - b);
    if (op == "mul")
        return text<T>(a * b);
    if (op == "neg")
        return text<T>(-a);
    if (op == "div")
        return text<T>(a / b);
    if (op == "mod")
        return text<T>(a % b);
    if (op == "and")
        return text<T>(a & b);
    if (op == "or")
        return text<T>(a | b);
    if (op == "xor")
        return text<T>(a ^ b);
    if (op == "not")
        return text<T>(~a);
    if (op == "eq")
        return text(a == b);
    if (op == "ne")
        return text(a != b);
    if (op == "lt")
        return text(a < b);
    if (op == "le")
        return text(a <= b);
    if (op == "gt")
        return text(a > b);
    if (op == "ge")
        return text(a >= b);
    if (op == "i8")
        return text(static_cast<std::int8_t>(a));
    if (op == "u8")
        return text(static_cast<std::uint8_t>(a));
    if (op == "i16")
        return text(static_cast<std::int16_t>(a));
    if (op == "u16")
        return text(static_cast<std::uint16_t>(a));
    if (op == "i32")
        return text(static_cast<std::int32_t>(a));
    if (op == "u32")
        return text(static_cast<std::uint32_t>(a));
    if (op == "i64")
        return text(static_cast<std::int64_t>(a));
    if (op == "u64")
        return text(static_cast<std::uint64_t>(a));
    if (op == "size")
        return text(static_cast<std::size_t>(a));
    if (op == "ptrdiff")
        return text(static_cast<std::ptrdiff_t>(a));
    if (op == "bool")
        return text(static_cast<T>(static_cast<bool>(a)));
    if (op == "land")
        return text(a && a / b != b);
    if (op == "lor")
        return text(a || b / a != b);
    std::cerr << "unknown operation " << op << "\n";
    std::exit(2);
}

std::string evaluate(const std::string &line) {
    std::istringstream words(line);
    std::string kind, op, a, b;
    words >> kind >> op >> a >> b;
    if (op == "loop") {
        long long n = std::stoll(a);
        while (n > 0)
            n -= std::stoll(b);
        return std::to_string(n);
    }
    if (kind == "i32")
        return run(op, parse<std::int32_t>(a), b);
    if (kind == "u32")
        return run(op, parse<std::uint32_t>(a), b);
    if (kind == "i64")
        return run(op, parse<std::int64_t>(a), b);
    return run(op, parse<std::uint64_t>(a), b);
}

std::string trapped(const std::string &line) {
    int channel[2];
    if (pipe(channel) != 0)
        std::exit(2);
    const pid_t child = fork();
    if (child == 0) {
        dup2(channel[1], 2);
        close(channel[0]);
        close(channel[1]);
        std::cerr << evaluate(line);
        std::cerr.flush();
        _exit(0);
    }
    close(channel[1]);
    std::string output;
    char buffer[4096];
    for (ssize_t n; (n = read(channel[0], buffer, sizeof buffer)) > 0;)
        output.append(buffer, static_cast<std::size_t>(n));
    close(channel[0]);
    int status = 0;
    waitpid(child, &status, 0);
    if (status == 0)
        return output;
    const std::string marker = "runtime error: ";
    const std::size_t start = output.find(marker);
    return start == std::string::npos
               ? "crash"
               : "!" + output.substr(start + marker.size(),
                                     output.find('\n', start) - start -
                                         marker.size());
}

template <class T> void inputs(const std::string &kind) {
    using Limits = std::numeric_limits<T>;
    const int width = Limits::digits + (Limits::is_signed ? 1 : 0);
    std::vector<T> values = {0,     1,     2,     3,    7,     100,
                             127,   128,   255,   256,  32767, 32768,
                             65535, 65536, 46340, 46341};
    values.insert(values.end(),
                  {Limits::max(), static_cast<T>(Limits::max() - 1),
                   static_cast<T>(Limits::max() / 2),
                   static_cast<T>(Limits::max() / 2 + 1), Limits::min(),
                   static_cast<T>(Limits::min() + 1)});
    if (Limits::is_signed)
        for (int n : {-1, -2, -3, -7, -128, -129, -32768, -32769, -46341})
            values.push_back(static_cast<T>(n));
    for (T a : values) {
        for (const char *op :
             {"add", "sub", "mul", "div", "mod", "and", "or", "xor", "eq", "ne",
              "lt", "le", "gt", "ge", "land", "lor"})
            for (T b : values)
                std::cout << kind << ' ' << op << ' ' << text(a) << ' '
                          << text(b) << '\n';
        for (const char *op : {"shl", "shr"})
            for (int count : {-2147483647, -1, 0, 1, 2, 7, 15, 30, 31,
                              width - 1, width, width + 1, 2147483647})
                std::cout << kind << ' ' << op << ' ' << text(a) << ' ' << count
                          << '\n';
        for (const char *op : {"neg", "not", "i8", "u8", "i16", "u16", "i32",
                               "u32", "i64", "u64", "size", "ptrdiff", "bool"})
            std::cout << kind << ' ' << op << ' ' << text(a) << " 0\n";
    }
}

} // namespace

int main(int argc, char **argv) {
    const std::string mode = argc > 1 ? argv[1] : "";
    if (mode == "--inputs") {
        inputs<std::int32_t>("i32");
        inputs<std::uint32_t>("u32");
        inputs<std::int64_t>("i64");
        inputs<std::uint64_t>("u64");
        for (int n = 0; n <= 100; n += 9)
            std::cout << "i64 loop " << n << " 1\n";
        std::cout << "i64 loop 100 0\n";
        return 0;
    }
    for (std::string line; std::getline(std::cin, line);)
        std::cout << line << " = "
                  << (mode == "--traps" ? trapped(line) : evaluate(line))
                  << '\n';
    return 0;
}
