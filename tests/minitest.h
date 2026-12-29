// A tiny unit-test framework so the project needs no external libraries.
//
//   #include "minitest.h"
//
//   TEST(resistor_current_follows_ohms_law) {
//       CHECK(1 + 1 == 2);
//       CHECK_NEAR(0.1 + 0.2, 0.3, 1e-12);
//       CHECK_THROWS(std::stoi("x"), std::invalid_argument);
//       CHECK_THROWS_WITH(parse("R1 1"), dcsim::ParseError, "expected 4 fields");
//   }
//
// Test names must be unique inside one file. Prefix them with your module: resistor_..., parser_...
#pragma once

#include <cmath>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

namespace minitest {

struct TestCase {
    const char* name;
    void (*function)();
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

inline bool& currentTestFailed() {
    static bool failed = false;
    return failed;
}

struct Registrar {
    Registrar(const char* name, void (*function)()) { registry().push_back({name, function}); }
};

inline void reportFailure(const char* file, int line, const std::string& message) {
    currentTestFailed() = true;
    std::cerr << "  FAIL " << file << ":" << line << "  " << message << '\n';
}

/// Runs every registered test. Returns 0 if all passed, 1 otherwise.
inline int runAll() {
    std::size_t failed = 0;
    for (const TestCase& test : registry()) {
        currentTestFailed() = false;
        try {
            test.function();
        } catch (const std::exception& error) {
            reportFailure(test.name, 0, std::string("unexpected exception: ") + error.what());
        } catch (...) {
            reportFailure(test.name, 0, "unexpected exception of unknown type");
        }
        std::cout << (currentTestFailed() ? "[FAIL] " : "[ ok ] ") << test.name << '\n';
        if (currentTestFailed()) {
            ++failed;
        }
    }
    std::cout << (registry().size() - failed) << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}

}  // namespace minitest

#define TEST(name)                                                         \
    static void test_##name();                                             \
    static ::minitest::Registrar registrar_##name(#name, &test_##name);    \
    static void test_##name()

#define CHECK(condition)                                                                 \
    do {                                                                                 \
        if (!(condition)) {                                                              \
            ::minitest::reportFailure(__FILE__, __LINE__, "CHECK(" #condition ")");     \
        }                                                                                \
    } while (false)

#define CHECK_NEAR(actual, expected, tolerance)                                          \
    do {                                                                                 \
        const double actual_ = (actual);                                                 \
        const double expected_ = (expected);                                             \
        if (!(std::fabs(actual_ - expected_) <= (tolerance))) {                          \
            ::minitest::reportFailure(                                                   \
                __FILE__, __LINE__,                                                      \
                std::string("CHECK_NEAR(" #actual ", " #expected ") got ") +             \
                    std::to_string(actual_) + " but expected " + std::to_string(expected_)); \
        }                                                                                \
    } while (false)

#define CHECK_THROWS(expression, ExceptionType)                                          \
    do {                                                                                 \
        bool threw_ = false;                                                             \
        try {                                                                            \
            (void)(expression);                                                          \
        } catch (const ExceptionType&) {                                                 \
            threw_ = true;                                                               \
        } catch (...) {                                                                  \
        }                                                                                \
        if (!threw_) {                                                                   \
            ::minitest::reportFailure(__FILE__, __LINE__,                                \
                                      "CHECK_THROWS(" #expression ", " #ExceptionType ")"); \
        }                                                                                \
    } while (false)

/// Like CHECK_THROWS, and the exception's message must also contain `phrase`.
#define CHECK_THROWS_WITH(expression, ExceptionType, phrase)                             \
    do {                                                                                 \
        bool matched_ = false;                                                           \
        try {                                                                            \
            (void)(expression);                                                          \
        } catch (const ExceptionType& error_) {                                          \
            matched_ = std::string(error_.what()).find(phrase) != std::string::npos;     \
        } catch (...) {                                                                  \
        }                                                                                \
        if (!matched_) {                                                                 \
            ::minitest::reportFailure(                                                   \
                __FILE__, __LINE__,                                                      \
                "CHECK_THROWS_WITH(" #expression ", " #ExceptionType ", " #phrase ")");  \
        }                                                                                \
    } while (false)
