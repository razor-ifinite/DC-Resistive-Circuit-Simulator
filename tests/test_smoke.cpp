// Proves the test framework itself works. Nobody owns this file; leave it alone.
#include <stdexcept>

#include "minitest.h"

TEST(smoke_framework_runs) {
    CHECK(1 + 1 == 2);
    CHECK_NEAR(0.1 + 0.2, 0.3, 1e-12);
    CHECK_THROWS(throw std::runtime_error("boom"), std::runtime_error);
    CHECK_THROWS_WITH(throw std::runtime_error("boom goes the test"), std::runtime_error, "goes");
}
