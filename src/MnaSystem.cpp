// Owner: briefs/07-mna-system.md
#include "MnaSystem.h"

#include "SimulationError.h"

namespace dcsim {

// TODO(brief 07): implement everything below. The constructor must size matrix_ and rhs_.
// Then delete every DCSIM_NOT_IMPLEMENTED().

MnaSystem::MnaSystem(int nonGroundNodeCount, int voltageSourceCount)
    : nodeCount_(nonGroundNodeCount), sourceCount_(voltageSourceCount), matrix_(0, 0) {
    DCSIM_NOT_IMPLEMENTED();
}

void MnaSystem::stampConductance(int /*nodeA*/, int /*nodeB*/, double /*siemens*/) {
    DCSIM_NOT_IMPLEMENTED();
}

void MnaSystem::stampCurrentSource(int /*fromNode*/, int /*toNode*/, double /*amps*/) {
    DCSIM_NOT_IMPLEMENTED();
}

void MnaSystem::stampVoltageSource(int /*plusNode*/, int /*minusNode*/, int /*sourceIndex*/,
                                   double /*volts*/) {
    DCSIM_NOT_IMPLEMENTED();
}

Solution MnaSystem::toSolution(const std::vector<double>& /*x*/) const {
    DCSIM_NOT_IMPLEMENTED();
}

}  // namespace dcsim
