// FROZEN CONTRACT FILE: do not change public members without PM approval (see AGENTS.md).
// Owner: briefs/01-component-and-resistor.md
#pragma once

#include <string>
#include <utility>

#include "Component.h"

namespace dcsim {

/// An ideal resistor between nodeA and nodeB.
class Resistor : public Component {
public:
    Resistor(std::string name, int nodeA, int nodeB, double ohms)
        : Component(std::move(name), nodeA, nodeB), ohms_(ohms) {}

    double ohms() const noexcept { return ohms_; }

    std::string typeName() const override { return "Resistor"; }
    double value() const override { return ohms_; }
    std::string unit() const override { return "ohm"; }

    void validate() const override;
    void stamp(MnaStamper& stamper) const override;
    double current(const Solution& solution) const override;

private:
    double ohms_;
};

}  // namespace dcsim
