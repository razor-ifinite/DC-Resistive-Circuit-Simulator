// FROZEN CONTRACT FILE: do not change public members without PM approval (see AGENTS.md).
// Owner: briefs/08-simulator-and-checks.md
#pragma once

#include <string>
#include <vector>

#include "Circuit.h"
#include "Solution.h"

namespace dcsim {

/// Exact names, because Reporter prints them and tests look for them.
inline constexpr const char* kKclCheckName = "KCL at every node";
inline constexpr const char* kPowerBalanceCheckName = "Power supplied = power used";

/// Outcome of one self-check.
struct CheckResult {
    std::string name;
    bool passed = false;
    /// Largest violation found: amps for the KCL check, watts for the power balance check.
    double worstError = 0.0;
};

/// Kirchhoff's current law: at every non-ground node, the currents leaving through all
/// components add up to zero. Current "leaving" node n through a component is +current() if
/// n is its nodeA and -current() if n is its nodeB.
CheckResult checkKcl(const Circuit& circuit, const Solution& solution, double tolerance = 1e-9);

/// Conservation of energy: the powers absorbed by all components add up to zero.
CheckResult checkPowerBalance(const Circuit& circuit, const Solution& solution,
                              double tolerance = 1e-9);

/// Runs both checks, KCL first.
std::vector<CheckResult> runAllChecks(const Circuit& circuit, const Solution& solution);

}  // namespace dcsim
