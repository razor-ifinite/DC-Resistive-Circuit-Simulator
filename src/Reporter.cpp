// Owner: briefs/05-reporter.md
#include "Reporter.h"

#include <ostream>

#include "SimulationError.h"

namespace dcsim {

// TODO(brief 05): implement everything below, then delete every DCSIM_NOT_IMPLEMENTED().

void Reporter::printReport(const Circuit& /*circuit*/, const Solution& /*solution*/,
                           const std::vector<CheckResult>& /*checks*/) const {
    DCSIM_NOT_IMPLEMENTED();
}

void Reporter::printNodeVoltages(const Circuit& /*circuit*/, const Solution& /*solution*/) const {
    DCSIM_NOT_IMPLEMENTED();
}

void Reporter::printComponents(const Circuit& /*circuit*/, const Solution& /*solution*/) const {
    DCSIM_NOT_IMPLEMENTED();
}

void Reporter::printChecks(const std::vector<CheckResult>& /*checks*/) const {
    DCSIM_NOT_IMPLEMENTED();
}

std::string Reporter::formatEngineering(double /*value*/, const std::string& /*unit*/) {
    DCSIM_NOT_IMPLEMENTED();
}

}  // namespace dcsim
