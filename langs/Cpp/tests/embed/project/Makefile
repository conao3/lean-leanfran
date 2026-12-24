# RUNTIME is the installation directory of leanfran-cpp.
CXX ?= c++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -Werror
BUILD := build
.PHONY: all
include generated\ code/leanfran.mk
all: $(BUILD)/app

objects := $(patsubst src/%.cpp,$(BUILD)/%.o,$(wildcard src/*.cpp))
$(BUILD)/%.o: src/%.cpp $(LEANFRAN_CPP_HEADERS) $(wildcard src/*.hpp)
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) $(LEANFRAN_CPP_CPPFLAGS) -I'$(RUNTIME)/include' -c $< -o $@
# `$^` would lose the escapes of the spaces.
$(BUILD)/app: $(objects) $(LEANFRAN_CPP_SOURCES)
	$(CXX) $(CXXFLAGS) $(LEANFRAN_CPP_CPPFLAGS) -I'$(RUNTIME)/include' $(objects) $(LEANFRAN_CPP_SOURCES) \
		'$(RUNTIME)/lib/libleanfran_cpp.a' -o $@
