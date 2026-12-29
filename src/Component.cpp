// Owner: briefs/01-component-and-resistor.md
#include "Component.h"

#include "SimulationError.h"

namespace dcsim {

// TODO(brief 01): default power = (V(nodeA) - V(nodeB)) * current(solution).
double Component::power(const Solution& /*solution*/) const { DCSIM_NOT_IMPLEMENTED(); }

}  // namespace dcsim
