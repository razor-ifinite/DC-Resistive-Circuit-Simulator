// FROZEN CONTRACT FILE: do not change public members without PM approval (see AGENTS.md).
// Owner: briefs/03-circuit.md
#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "Component.h"

namespace dcsim {

/// The whole circuit: its nodes and its components.
///
/// Nodes are named by text in the netlist ("1", "in", "out"...) and numbered by Circuit.
/// The node named "0" is ground and always has number 0. Every other node gets the next free
/// number (1, 2, 3...) the first time its name is seen.
class Circuit {
public:
    static constexpr int kGround = 0;

    Circuit() {
        nodeNames_.push_back("0");
        nodeIndexByName_["0"] = kGround;
    }

    /// Number for a node name. Creates the node if the name is new.
    /// Throws SimulationError if the name is empty.
    int nodeIndex(const std::string& nodeName);

    /// Name of a node. Throws std::out_of_range for an unknown number.
    const std::string& nodeName(int index) const;

    /// Number of nodes INCLUDING ground. A circuit with nodes "0", "1", "2" has nodeCount() == 3.
    int nodeCount() const noexcept { return static_cast<int>(nodeNames_.size()); }

    /// Takes ownership. Validates the component, rejects duplicate names, and gives voltage
    /// sources their index. Throws SimulationError on any problem and then leaves the circuit
    /// unchanged. Throws std::invalid_argument for a null pointer.
    void addComponent(std::unique_ptr<Component> component);

    /// All components, in the order they were added.
    const std::vector<std::unique_ptr<Component>>& components() const noexcept {
        return components_;
    }

    /// How many voltage sources have been added.
    int voltageSourceCount() const noexcept { return voltageSourceCount_; }

    /// Whole-circuit checks, run by Simulator before solving. Throws SimulationError.
    void validate() const;

private:
    std::vector<std::string> nodeNames_;
    std::unordered_map<std::string, int> nodeIndexByName_;
    std::vector<std::unique_ptr<Component>> components_;
    int voltageSourceCount_ = 0;
};

}  // namespace dcsim
