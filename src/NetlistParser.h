// FROZEN CONTRACT FILE: do not change public members without PM approval (see AGENTS.md).
// Owner: briefs/04-netlist-parser.md
#pragma once

#include <iosfwd>
#include <string>

#include "Circuit.h"

namespace dcsim {

/// Reads the text format described in docs/NETLIST_FORMAT.md and builds a Circuit.
///
/// The parser only deals with syntax and single-line problems. Whole-circuit problems (no
/// ground, floating nodes...) are Circuit::validate()'s job, which Simulator calls later.
class NetlistParser {
public:
    NetlistParser() = delete;

    /// Throws SimulationError ("cannot open file ...") if the file cannot be read,
    /// and ParseError for problems inside the file.
    static Circuit parseFile(const std::string& path);

    /// Throws ParseError. Line numbers start at 1 and count blank and comment lines too.
    static Circuit parseStream(std::istream& input);

    /// Convenience for tests: parses text held in a string.
    static Circuit parseString(const std::string& text);
};

}  // namespace dcsim
