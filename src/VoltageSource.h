// FROZEN CONTRACT FILE: do not change public members without PM approval (see AGENTS.md).
// Owner: briefs/02-voltage-and-current-sources.md
#pragma once

#include <string>
#include <utility>

#include "Component.h"

namespace dcsim {

/// An ideal DC voltage source: V(plusNode) - V(minusNode) = volts.
/// nodeA() is the + terminal and nodeB() is the - terminal.
class VoltageSource : public Component {
public:
    VoltageSource(std::string name, int plusNode, int minusNode, double volts)
        : Component(std::move(name), plusNode, minusNode), volts_(volts) {}

    double volts() const noexcept { return volts_; }

    /// 0-based index among the circuit's voltage sources, or -1 until Circuit assigns it.
    int sourceIndex() const noexcept { return sourceIndex_; }

    std::string typeName() const override { return "VoltageSource"; }
    double value() const override { return volts_; }
    std::string unit() const override { return "V"; }

    bool isVoltageSource() const noexcept override { return true; }
    void setSourceIndex(int index) override { sourceIndex_ = index; }

    void validate() const override;
    void stamp(MnaStamper& stamper) const override;
    double current(const Solution& solution) const override;

private:
    double volts_;
    int sourceIndex_ = -1;
};

}  // namespace dcsim
