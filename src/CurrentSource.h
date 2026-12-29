// FROZEN CONTRACT FILE: do not change public members without PM approval (see AGENTS.md).
// Owner: briefs/02-voltage-and-current-sources.md
#pragma once

#include <string>
#include <utility>

#include "Component.h"

namespace dcsim {

/// An ideal DC current source. `amps` flows out of fromNode (nodeA), through the source,
/// and into toNode (nodeB).
class CurrentSource : public Component {
public:
    CurrentSource(std::string name, int fromNode, int toNode, double amps)
        : Component(std::move(name), fromNode, toNode), amps_(amps) {}

    double amps() const noexcept { return amps_; }

    std::string typeName() const override { return "CurrentSource"; }
    double value() const override { return amps_; }
    std::string unit() const override { return "A"; }

    void validate() const override;
    void stamp(MnaStamper& stamper) const override;
    double current(const Solution& solution) const override;

private:
    double amps_;
};

}  // namespace dcsim
