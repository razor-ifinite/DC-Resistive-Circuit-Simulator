// FROZEN CONTRACT FILE: do not change public members without PM approval (see AGENTS.md).
// Owner: briefs/08-simulator-and-checks.md
#pragma once

#include "Circuit.h"
#include "Solution.h"

namespace dcsim {

/// Ties the pipeline together: validate -> stamp -> solve -> Solution.
class Simulator {
public:
    /// The circuit must outlive the Simulator.
    explicit Simulator(const Circuit& circuit) : circuit_(circuit) {}

    /// Runs circuit.validate(), builds the MnaSystem, solves it and returns the Solution.
    /// Throws SimulationError for any invalid or unsolvable circuit.
    Solution run() const;

private:
    const Circuit& circuit_;
};

}  // namespace dcsim
