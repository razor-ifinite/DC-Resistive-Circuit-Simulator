// Owner: briefs/10-integrator.md
// This is a bare-bones starting point. Brief 10 turns it into the finished command-line tool
// (usage text, exit codes, friendly errors). See docs/CONTRACT.md section 8.
#include <exception>
#include <iostream>

#include "Checks.h"
#include "Circuit.h"
#include "NetlistParser.h"
#include "Reporter.h"
#include "SimulationError.h"
#include "Simulator.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: dcsim <netlist-file>\n";
        return 2;
    }
    try {
        dcsim::Circuit circuit = dcsim::NetlistParser::parseFile(argv[1]);
        dcsim::Solution solution = dcsim::Simulator(circuit).run();
        dcsim::Reporter(std::cout).printReport(circuit, solution,
                                               dcsim::runAllChecks(circuit, solution));
        return 0;
    } catch (const dcsim::SimulationError& error) {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "internal error: " << error.what() << '\n';
        return 3;
    }
}
