// Tests for MnaSystem. Owner: brief 07.
#include <cstddef>
#include <stdexcept>
#include <vector>

#include "MnaSystem.h"
#include "minitest.h"

using dcsim::MnaSystem;
using dcsim::Solution;

namespace {

// Compares every cell of A and every entry of b with hand-worked values.
void checkSystem(const MnaSystem& system, const std::vector<std::vector<double>>& a,
                 const std::vector<double>& b) {
    CHECK(system.matrix().rows() == a.size());
    CHECK(system.rhs().size() == b.size());
    if (system.matrix().rows() != a.size() || system.rhs().size() != b.size()) {
        return;
    }
    for (std::size_t row = 0; row < a.size(); ++row) {
        for (std::size_t col = 0; col < a.size(); ++col) {
            CHECK_NEAR(system.matrix()(row, col), a[row][col], 1e-12);
        }
        CHECK_NEAR(system.rhs()[row], b[row], 1e-12);
    }
}

}  // namespace

TEST(mna_new_system_is_all_zeros_with_the_right_size) {
    const MnaSystem system(3, 2);
    CHECK(system.size() == 5);
    checkSystem(system, std::vector<std::vector<double>>(5, std::vector<double>(5, 0.0)),
                std::vector<double>(5, 0.0));
}

TEST(mna_empty_system_is_allowed) {
    const MnaSystem system(0, 0);
    CHECK(system.size() == 0);
}

TEST(mna_rejects_negative_counts) {
    CHECK_THROWS(MnaSystem(-1, 0), std::invalid_argument);
    CHECK_THROWS(MnaSystem(0, -1), std::invalid_argument);
    CHECK_THROWS(MnaSystem(-1, 3), std::invalid_argument);
}

TEST(mna_conductance_between_two_nodes) {
    MnaSystem system(2, 0);
    system.stampConductance(1, 2, 0.01);
    checkSystem(system, {{0.01, -0.01}, {-0.01, 0.01}}, {0, 0});
}

TEST(mna_conductance_to_ground_touches_only_the_diagonal) {
    MnaSystem system(2, 0);
    system.stampConductance(2, 0, 0.005);
    checkSystem(system, {{0, 0}, {0, 0.005}}, {0, 0});
}

TEST(mna_conductances_accumulate) {
    MnaSystem system(2, 0);
    system.stampConductance(1, 2, 0.01);
    system.stampConductance(1, 2, 0.02);
    checkSystem(system, {{0.03, -0.03}, {-0.03, 0.03}}, {0, 0});
}

TEST(mna_current_source_fills_the_right_hand_side) {
    MnaSystem fromGround(2, 0);
    fromGround.stampCurrentSource(0, 1, 0.002);
    checkSystem(fromGround, {{0, 0}, {0, 0}}, {0.002, 0});

    MnaSystem betweenNodes(2, 0);
    betweenNodes.stampCurrentSource(1, 2, 0.002);
    checkSystem(betweenNodes, {{0, 0}, {0, 0}}, {-0.002, 0.002});
}

TEST(mna_voltage_source_adds_row_column_and_voltage) {
    MnaSystem system(1, 1);
    system.stampVoltageSource(1, 0, 0, 5.0);
    checkSystem(system, {{0, 1}, {1, 0}}, {0, 5});
}

TEST(mna_voltage_source_with_minus_node_not_ground) {
    MnaSystem system(2, 1);
    system.stampVoltageSource(1, 2, 0, 9.0);
    checkSystem(system, {{0, 0, 1}, {0, 0, -1}, {1, -1, 0}}, {0, 0, 9});
}

TEST(mna_second_voltage_source_uses_the_next_row) {
    MnaSystem system(1, 2);
    system.stampVoltageSource(1, 0, 1, 3.0);
    checkSystem(system, {{0, 0, 1}, {0, 0, 0}, {1, 0, 0}}, {0, 0, 3});
}

TEST(mna_divider_matches_the_contract_example) {
    MnaSystem system(2, 1);
    system.stampVoltageSource(1, 0, 0, 10.0);
    system.stampConductance(1, 2, 0.01);
    system.stampConductance(2, 0, 0.005);
    checkSystem(system, {{0.01, -0.01, 1}, {-0.01, 0.015, 0}, {1, 0, 0}}, {0, 0, 10});
}

TEST(mna_out_of_range_node_or_index_throws) {
    MnaSystem system(2, 1);
    CHECK_THROWS(system.stampConductance(1, 9, 0.01), std::out_of_range);
    CHECK_THROWS(system.stampConductance(-1, 1, 0.01), std::out_of_range);
    CHECK_THROWS(system.stampCurrentSource(1, 9, 1.0), std::out_of_range);
    CHECK_THROWS(system.stampVoltageSource(9, 0, 0, 1.0), std::out_of_range);
    CHECK_THROWS(system.stampVoltageSource(1, 0, 5, 1.0), std::out_of_range);
    CHECK_THROWS(system.stampVoltageSource(1, 0, -1, 1.0), std::out_of_range);
    // A rejected stamp must not leave half of itself behind.
    checkSystem(system, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, 0, 0});
}

TEST(mna_to_solution_unpacks_x) {
    const MnaSystem system(2, 1);
    const Solution solution = system.toSolution({10.0, 6.667, -0.0333});
    CHECK(solution.nodeVoltages.size() == 3);
    CHECK(solution.sourceCurrents.size() == 1);
    CHECK_NEAR(solution.voltage(0), 0.0, 0.0);
    CHECK_NEAR(solution.voltage(1), 10.0, 1e-12);
    CHECK_NEAR(solution.voltage(2), 6.667, 1e-12);
    CHECK_NEAR(solution.sourceCurrent(0), -0.0333, 1e-12);
}

TEST(mna_to_solution_rejects_wrong_length) {
    const MnaSystem system(2, 1);
    CHECK_THROWS(system.toSolution({1.0, 2.0}), std::invalid_argument);
    CHECK_THROWS(system.toSolution({1.0, 2.0, 3.0, 4.0}), std::invalid_argument);
}
