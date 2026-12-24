// Calls the functions of the fixture, which `driver.hpp` lists.
//   driver --inputs           writes the lines <function> <argument>...
//   driver < lines            writes <line> = <result>
//   driver --traps < lines    runs each line in a process of its own and writes
//   <line> = <result or diagnostic>
#include <sys/wait.h>
#include <unistd.h>

#include <algorithm>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "driver.hpp"
#include "src/fixture.cpp"

namespace {

template <class T> struct Underlying {
    using type = T;
};
template <class T>
    requires std::is_enum_v<T>
struct Underlying<T> {
    using type = std::underlying_type_t<T>;
};
template <class T> using Integer = typename Underlying<T>::type;

template <class T> std::string text(T value) {
    if constexpr (std::is_signed_v<Integer<T>>)
        return std::to_string(static_cast<long long>(value));
    else
        return std::to_string(static_cast<unsigned long long>(value));
}

template <class T> T parse(const std::string &word) {
    if constexpr (std::is_same_v<T, bool>)
        return word == "1";
    else if constexpr (std::is_signed_v<Integer<T>>)
        return static_cast<T>(static_cast<Integer<T>>(std::stoll(word)));
    else
        return static_cast<T>(static_cast<Integer<T>>(std::stoull(word)));
}

template <class R, class... A>
std::string call(R (*function)(A...), std::istringstream &words) {
    std::tuple<A...> arguments{[&] {
        std::string word;
        words >> word;
        return parse<A>(word);
    }()...};
    return text(std::apply(function, arguments));
}

template <class T> std::vector<std::string> values() {
    using I = Integer<T>;
    if constexpr (std::is_same_v<T, bool>) {
        return {"0", "1"};
    } else {
        using Limits = std::numeric_limits<I>;
        std::vector<long double> wanted = {
            0,  1,  2,   3,   5,   6,   7,    11,    12,    31,    32,
            63, 64, 100, 127, 128, 255, 1000, 32767, 46341, 65535, 65536};
        for (long double v : std::vector<long double>(wanted))
            wanted.push_back(-v);
        wanted.insert(wanted.end(),
                      {Limits::max(), Limits::max() - 1.0L, Limits::min(),
                       Limits::min() + 1.0L, 2147483647.0L, 2147483648.0L,
                       -2147483648.0L, -2147483649.0L, 4294967295.0L});
        std::sort(wanted.begin(), wanted.end());
        wanted.erase(std::unique(wanted.begin(), wanted.end()), wanted.end());
        std::vector<std::string> words;
        for (long double v : wanted)
            if (v >= Limits::min() && v <= Limits::max())
                words.push_back(text(static_cast<I>(v)));
        return words;
    }
}

template <class R, class... A>
void inputs(const std::string &name, R (*)(A...)) {
    std::vector<std::string> lines = {name};
    (
        [&] {
            std::vector<std::string> longer;
            for (const std::string &line : lines)
                for (const std::string &value : values<A>())
                    longer.push_back(line + " " + value);
            lines = std::move(longer);
        }(),
        ...);
    // At most 900 lines, spread over all of them.
    const std::size_t step = lines.size() / 900 + 1;
    for (std::size_t i = 0; i < lines.size(); i += step)
        std::cout << lines[i] << '\n';
}

std::string evaluate(const std::string &line) {
    std::istringstream words(line);
    std::string name;
    words >> name;
#define CALL(id, function)                                                     \
    if (name == id)                                                            \
        return call(&function, words);
    MODEL_FUNCTIONS(CALL)
#undef CALL
    return "unknown";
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
    if (start == std::string::npos)
        return "crash";
    const std::size_t first = start + marker.size();
    return "!" + output.substr(first, output.find('\n', start) - first);
}

} // namespace

int main(int argc, char **argv) {
    const std::string mode = argc > 1 ? argv[1] : "";
    if (mode == "--inputs") {
#define INPUTS(id, function) inputs(id, &function);
        MODEL_FUNCTIONS(INPUTS)
#undef INPUTS
        return 0;
    }
    for (std::string line; std::getline(std::cin, line);)
        std::cout << line << " = "
                  << (mode == "--traps" ? trapped(line) : evaluate(line))
                  << '\n';
    return 0;
}
