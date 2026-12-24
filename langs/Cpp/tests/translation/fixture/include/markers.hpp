#ifndef FIXTURE_MARKERS_HPP
#define FIXTURE_MARKERS_HPP

#ifdef LEANFRAN_SCANNING
#define LEANFRAN_MODEL(...) [[clang::annotate("leanfran:model")]]
#else
#define LEANFRAN_MODEL(...)
#endif

#endif
