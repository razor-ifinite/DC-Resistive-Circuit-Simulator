// FROZEN CONTRACT FILE: do not change without PM approval (see AGENTS.md, "Changing the contract").
#pragma once

#include <stdexcept>
#include <string>

namespace dcsim {

/// Base class for every error the simulator reports to the user.
/// The message is shown to the user as written, so make it clear and specific.
class SimulationError : public std::runtime_error {
public:
    explicit SimulationError(const std::string& message) : std::runtime_error(message) {}
};

/// An error found while reading a netlist. The message always starts with "line N: ".
class ParseError : public SimulationError {
public:
    ParseError(int lineNumber, const std::string& message)
        : SimulationError("line " + std::to_string(lineNumber) + ": " + message),
          lineNumber_(lineNumber) {}

    /// 1-based line number in the netlist file.
    int lineNumber() const noexcept { return lineNumber_; }

private:
    int lineNumber_;
};

}  // namespace dcsim

/// Body for functions nobody has written yet. DELETE this line when you implement the function.
#define DCSIM_NOT_IMPLEMENTED() \
    throw ::dcsim::SimulationError(std::string("not implemented yet: ") + __func__)
