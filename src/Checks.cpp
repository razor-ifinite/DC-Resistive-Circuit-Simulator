// Owner: briefs/08-simulator-and-checks.md
#include "Checks.h"

#include "SimulationError.h"

namespace dcsim {

// TODO(brief 08): implement the three functions below, then delete DCSIM_NOT_IMPLEMENTED().

CheckResult checkKcl(const Circuit& /*circuit*/, const Solution& /*solution*/,
                     double /*tolerance*/) {
    DCSIM_NOT_IMPLEMENTED();
}

CheckResult checkPowerBalance(const Circuit& /*circuit*/, const Solution& /*solution*/,
                              double /*tolerance*/) {
    DCSIM_NOT_IMPLEMENTED();
}

std::vector<CheckResult> runAllChecks(const Circuit& /*circuit*/, const Solution& /*solution*/) {
    DCSIM_NOT_IMPLEMENTED();
}

}  // namespace dcsim
