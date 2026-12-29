// Owner: briefs/02-voltage-and-current-sources.md
#include "CurrentSource.h"

#include "SimulationError.h"

namespace dcsim {

// TODO(brief 02): implement the three functions below, then delete DCSIM_NOT_IMPLEMENTED().

void CurrentSource::validate() const { DCSIM_NOT_IMPLEMENTED(); }

void CurrentSource::stamp(MnaStamper& /*stamper*/) const { DCSIM_NOT_IMPLEMENTED(); }

double CurrentSource::current(const Solution& /*solution*/) const { DCSIM_NOT_IMPLEMENTED(); }

}  // namespace dcsim
