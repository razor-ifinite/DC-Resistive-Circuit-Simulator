# Build with:   make          (builds build/dcsim)
# Run tests:    make test     (builds and runs build/run_tests)
# Clean up:     make clean
#
# Needs a C++17 compiler (g++ or clang++) and GNU make.
# On Windows use MSYS2/MinGW or WSL (see README.md).

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2 -g
CPPFLAGS += -Isrc -MMD -MP

BUILD := build

# Everything in src/ except main.cpp is the "library" that both the program and the tests use.
LIB_SRCS  := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
LIB_OBJS  := $(LIB_SRCS:src/%.cpp=$(BUILD)/src/%.o)
MAIN_OBJ  := $(BUILD)/src/main.o
TEST_SRCS := $(wildcard tests/*.cpp)
TEST_OBJS := $(TEST_SRCS:tests/%.cpp=$(BUILD)/tests/%.o)

.PHONY: all test clean

all: $(BUILD)/dcsim

$(BUILD)/dcsim: $(LIB_OBJS) $(MAIN_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD)/run_tests: $(LIB_OBJS) $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(BUILD)/run_tests
	./$(BUILD)/run_tests

$(BUILD)/src/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD)/tests/%.o: tests/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)

-include $(LIB_OBJS:.o=.d) $(MAIN_OBJ:.o=.d) $(TEST_OBJS:.o=.d)
