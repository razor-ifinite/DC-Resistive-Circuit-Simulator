// FROZEN CONTRACT FILE: do not change without PM approval (see AGENTS.md, "Changing the contract").
#pragma once

namespace dcsim {

/// The only thing a Component may do to the equation system.
/// MnaSystem implements it. Unit tests can use a fake (see tests/FakeStamper.h).
///
/// Node numbers: 0 is ground, other nodes are 1, 2, 3, ... Ground has no row or column in the
/// matrix, so stamping a component that touches node 0 only changes the entries of its other node.
class MnaStamper {
public:
    virtual ~MnaStamper() = default;

    /// A conductance of `siemens` (= 1 / ohms) between two nodes.
    virtual void stampConductance(int nodeA, int nodeB, double siemens) = 0;

    /// An ideal current source: `amps` flows out of `fromNode`, through the source,
    /// and into `toNode`.
    virtual void stampCurrentSource(int fromNode, int toNode, double amps) = 0;

    /// An ideal voltage source: V(plusNode) - V(minusNode) = volts.
    /// `sourceIndex` is 0-based, in the order the sources were added to the Circuit.
    virtual void stampVoltageSource(int plusNode, int minusNode, int sourceIndex,
                                    double volts) = 0;
};

}  // namespace dcsim
