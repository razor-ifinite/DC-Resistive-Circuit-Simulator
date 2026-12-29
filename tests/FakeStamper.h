// A fake MnaStamper that just records what it was asked to do. Use it to unit-test a Component's
// stamp() without needing the real MnaSystem. Shared helper: do not change it, ask the PM.
#pragma once

#include <vector>

#include "MnaStamper.h"

struct ConductanceCall {
    int nodeA;
    int nodeB;
    double siemens;
};

struct CurrentSourceCall {
    int fromNode;
    int toNode;
    double amps;
};

struct VoltageSourceCall {
    int plusNode;
    int minusNode;
    int sourceIndex;
    double volts;
};

class FakeStamper : public dcsim::MnaStamper {
public:
    void stampConductance(int nodeA, int nodeB, double siemens) override {
        conductances.push_back({nodeA, nodeB, siemens});
    }
    void stampCurrentSource(int fromNode, int toNode, double amps) override {
        currentSources.push_back({fromNode, toNode, amps});
    }
    void stampVoltageSource(int plusNode, int minusNode, int sourceIndex, double volts) override {
        voltageSources.push_back({plusNode, minusNode, sourceIndex, volts});
    }

    std::vector<ConductanceCall> conductances;
    std::vector<CurrentSourceCall> currentSources;
    std::vector<VoltageSourceCall> voltageSources;
};
