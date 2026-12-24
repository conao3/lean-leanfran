#ifndef LEANFRAN_CPP_EMBED_HPP
#define LEANFRAN_CPP_EMBED_HPP

// The macros of the Lean code in C++ sources. `leanfran --lang cpp sync` reads
// them without a compiler. They expand to declarations without code.

#include <string_view>

// LEANFRAN_BLOCK(name, R"lean(...)lean", dependencies...);
//
// A block of Lean code at the scope of a file, a namespace or a class. The file
// includes the generated `<name>.hpp`. The dependencies are the names of the
// blocks that this one imports. Compilation stops when the generated code is
// not that of `source`.
#ifdef LEANFRAN_SCANNING
#define LEANFRAN_BLOCK(name, source, ...) static_assert(true, "")
#else
#define LEANFRAN_BLOCK(name, source, ...)                                      \
    static_assert(::leanfran_blocks::name::matches(source),                    \
                  "leanfran: the Lean block " #name                            \
                  " is out of date; run 'leanfran --lang cpp sync'")
#endif

// Marks a function that `leanfran --lang cpp check` translates to Lean.
#ifdef __clang__
#define LEANFRAN_MODEL(...)                                                    \
    [[clang::annotate("leanfran.cpp", "model" __VA_OPT__(, ) __VA_ARGS__)]]
#else
#define LEANFRAN_MODEL(...)
#endif

#endif
