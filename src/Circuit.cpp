// Owner: briefs/03-circuit.md
#include "Circuit.h"

#include "SimulationError.h"

namespace dcsim {

// TODO(brief 03): implement the four functions below, then delete DCSIM_NOT_IMPLEMENTED().

int Circuit::nodeIndex(const std::string& /*nodeName*/) { DCSIM_NOT_IMPLEMENTED(); }

const std::string& Circuit::nodeName(int /*index*/) const { DCSIM_NOT_IMPLEMENTED(); }

void Circuit::addComponent(std::unique_ptr<Component> /*component*/) {
    DCSIM_NOT_IMPLEMENTED();
}

void Circuit::validate() const { DCSIM_NOT_IMPLEMENTED(); }

}  // namespace dcsim
