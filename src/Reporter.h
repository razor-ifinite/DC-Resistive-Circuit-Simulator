// FROZEN CONTRACT FILE: do not change public members without PM approval (see AGENTS.md).
// Owner: briefs/05-reporter.md
#pragma once

#include <iosfwd>
#include <string>
#include <vector>

#include "Checks.h"
#include "Circuit.h"
#include "Solution.h"

namespace dcsim {

/// Prints results in the format defined in docs/CONTRACT.md section 7.
class Reporter {
public:
    /// The stream must outlive the Reporter.
    explicit Reporter(std::ostream& out) : out_(out) {}

    /// Prints the three sections below, in this order, separated by one blank line.
    void printReport(const Circuit& circuit, const Solution& solution,
                     const std::vector<CheckResult>& checks) const;

    void printNodeVoltages(const Circuit& circuit, const Solution& solution) const;
    void printComponents(const Circuit& circuit, const Solution& solution) const;
    void printChecks(const std::vector<CheckResult>& checks) const;

    /// Formats a number with an SI prefix and 3 decimals, e.g. (0.0333, "A") -> "33.300 mA".
    /// Rules and examples: docs/CONTRACT.md section 7.
    static std::string formatEngineering(double value, const std::string& unit);

private:
    std::ostream& out_;
};

}  // namespace dcsim
