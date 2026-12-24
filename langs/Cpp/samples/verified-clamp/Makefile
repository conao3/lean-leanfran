# LEANFRAN_CPP_LIB is the library of leanfran-cpp, and CPPFLAGS has the directory of its headers.
include leanfran-cpp/leanfran.mk

LEANFRAN_CPP_LIB ?= -lleanfran_cpp
CPPFLAGS ?= -I../../include
LDLIBS = $(LEANFRAN_CPP_LIB)

.PHONY: run
run:
	$(CXX) -std=c++20 -Wall -Wextra -Werror $(CPPFLAGS) $(LEANFRAN_CPP_CPPFLAGS) \
		src/main.cpp src/clamp.cpp $(LEANFRAN_CPP_SOURCES) $(LDFLAGS) $(LDLIBS) -o .leanfran/cpp/clamp-demo
	.leanfran/cpp/clamp-demo
