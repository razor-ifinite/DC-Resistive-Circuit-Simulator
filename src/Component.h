// FROZEN CONTRACT FILE: do not change without PM approval (see AGENTS.md, "Changing the contract").
#pragma once

#include <string>
#include <utility>

#include "MnaStamper.h"
#include "Solution.h"

namespace dcsim {

/// Anything with two terminals that can be placed in a circuit.
///
/// Sign convention (used everywhere, see docs/CONTRACT.md):
///  - current() is the current flowing from nodeA THROUGH the component to nodeB.
///  - power() is the power ABSORBED by the component: positive = uses power,
///    negative = delivers power (a battery that is supplying the circuit).
class Component {
public:
    Component(std::string name, int nodeA, int nodeB)
        : name_(std::move(name)), nodeA_(nodeA), nodeB_(nodeB) {}
    virtual ~Component() = default;

    // Components are polymorphic: copying one would slice it.
    Component(const Component&) = delete;
    Component& operator=(const Component&) = delete;

    const std::string& name() const noexcept { return name_; }
    int nodeA() const noexcept { return nodeA_; }
    int nodeB() const noexcept { return nodeB_; }

    /// "Resistor", "VoltageSource" or "CurrentSource".
    virtual std::string typeName() const = 0;

    /// The component's value in base units (ohms, volts or amps).
    virtual double value() const = 0;

    /// "ohm", "V" or "A".
    virtual std::string unit() const = 0;

    /// Throws SimulationError if the value makes no physical sense (see docs/CONTRACT.md).
    virtual void validate() const = 0;

    /// Adds this component's equations to the system.
    virtual void stamp(MnaStamper& stamper) const = 0;

    /// Current from nodeA through the component to nodeB, in amps.
    virtual double current(const Solution& solution) const = 0;

    /// Power absorbed, in watts. Default: (V(nodeA) - V(nodeB)) * current(solution).
    virtual double power(const Solution& solution) const;

    /// True only for voltage sources, which need an extra row in the equations.
    virtual bool isVoltageSource() const noexcept { return false; }

    /// Called by Circuit::addComponent on voltage sources, with 0, 1, 2, ... in order added.
    virtual void setSourceIndex(int /*index*/) {}

private:
    std::string name_;
    int nodeA_;
    int nodeB_;
};

}  // namespace dcsim
