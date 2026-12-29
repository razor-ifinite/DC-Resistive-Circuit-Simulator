# 📜 The Contract

This file is the **single source of truth** for how the ten pieces of the simulator fit together. If a brief and this file ever disagree, this file wins (and tell the PM).

Everything here was checked by building a complete throwaway version of the program against these headers and comparing it with an independent solution on ten test circuits.

---

## 1. The pipeline

```
 netlist file ──► NetlistParser ──► Circuit ──► Simulator ──► Solution ──► Reporter ──► screen
   (text)          (brief 04)      (brief 03)   (brief 08)                 (brief 05)
                                       │            │
                                       │            ├─ Circuit::validate()            (brief 03)
                                       │            ├─ Component::stamp() ─► MnaSystem (briefs 01, 02, 07)
                                       │            ├─ LinearSolver::solve()          (brief 06)
                                       │            └─ MnaSystem::toSolution()        (brief 07)
                                       └─ Checks::runAllChecks()  (brief 08) ─► Reporter
```

`main.cpp` (brief 10) wires these together. Nobody else's code calls `main`.

## 2. Vocabulary and numbering

| Term | Meaning |
|---|---|
| **Node** | A point where components connect. Named by text in the netlist (`1`, `in`, `out`). |
| **Ground** | The node named `0`. Always node number `0`. Its voltage is always 0.0 V. |
| **Node number** | Ground is `0`. Every other node gets `1, 2, 3...` in order of first appearance in the file. |
| **Source index** | Voltage sources are numbered `0, 1, 2...` in the order they were added to the `Circuit`. |
| **nodeA / nodeB** | The two terminals of a component. For a voltage source nodeA is `+` and nodeB is `-`. For a current source nodeA is `from` and nodeB is `to`. |

Node names are case-sensitive: `A` and `a` are different nodes. Component names are case-sensitive too.

## 3. Sign conventions (decided once, used everywhere)

| Quantity | Convention |
|---|---|
| `Component::current()` | Flows from **nodeA, through the component, to nodeB**. |
| `Component::power()` | Power **absorbed** by the component. Positive = uses power. Negative = delivers power. |
| Voltage source current | Solved variable `j` is the current from `+` through the source to `-`. A source that is powering the circuit has a **negative** `j`. |
| Current source | `amps` flows out of `from`, through the source, into `to`. |

Example (the voltage divider): V1 has current **-33.333 mA** and power **-333.333 mW**, so the report says it is supplying. R1 and R2 have **+33.333 mA** and positive power.

Two always-true facts used by the self-checks:

- At every non-ground node, the currents *leaving* through all components add up to 0. Current leaves node `n` through a component as `+current()` if `n` is its nodeA, and `-current()` if `n` is its nodeB.
- The powers absorbed by all components add up to 0.

## 4. Who owns what

| Brief | Module | Files |
|---|---|---|
| 01 | `Component` (default `power`), `Resistor` | `Component.cpp`, `Resistor.cpp` |
| 02 | `VoltageSource`, `CurrentSource` | `VoltageSource.cpp`, `CurrentSource.cpp` |
| 03 | `Circuit` | `Circuit.cpp` |
| 04 | `NetlistParser` | `NetlistParser.cpp` |
| 05 | `Reporter` | `Reporter.cpp` |
| 06 | `LinearSolver` (plus extra `Matrix` tests) | `LinearSolver.cpp` |
| 07 | `MnaSystem` | `MnaSystem.cpp` |
| 08 | `Simulator`, `Checks` | `Simulator.cpp`, `Checks.cpp` |
| 09 | QA test suite | `tests/circuits/`, `tests/test_integration.cpp`, `tests/run_cli_tests.sh` |
| 10 | Command line, build, CI, README, report | `main.cpp`, `Makefile`, `CMakeLists.txt`, `README.md`, `docs/REPORT.md` |

**Written by the PM's skeleton, already complete and frozen:** every `.h` file, `Matrix.cpp`, `tests/minitest.h`, `tests/FakeStamper.h`, `tests/test_smoke.cpp`.

## 5. The maths: Modified Nodal Analysis (MNA)

With **N** non-ground nodes and **M** voltage sources we solve `A · x = b`, a square system of size `N + M`.

```
x = [ v1  v2 ... vN | j0  j1 ... j(M-1) ]
      node voltages    voltage-source currents
```

Node `n` (1 to N) uses row and column `n - 1`. Voltage source `k` uses row and column `N + k`. Ground has no row or column: when a stamp touches node 0, skip that part.

### What each component adds ("stamps")

| Component | Stamp |
|---|---|
| **Resistor** between a, b. Let `g = 1/R` | `A[a][a] += g`, `A[b][b] += g`, `A[a][b] -= g`, `A[b][a] -= g` |
| **Current source** `amps` from f to t | `b[t] += amps`, `b[f] -= amps` |
| **Voltage source** + at p, - at n, value `E`, index `k` | `A[p][N+k] += 1`, `A[n][N+k] -= 1`, `A[N+k][p] += 1`, `A[N+k][n] -= 1`, `b[N+k] = E` |

(Here `[node]` means that node's row or column, `node - 1`, and any term that touches node 0 is skipped.)

### Worked example (`examples/01-voltage-divider.net`)

```
V1 1 0 10      N = 2 nodes (1, 2), M = 1 source  →  3 x 3 system
R1 1 2 100     g1 = 0.01
R2 2 0 200     g2 = 0.005
```

```
|  0.01   -0.01    1 |   | v1 |     |  0 |            v1 = 10.000 V
| -0.01    0.015   0 | × | v2 |  =  |  0 |      →     v2 =  6.667 V
|  1       0       0 |   | j0 |     | 10 |            j0 = -0.033333 A   (negative: V1 is supplying)
```

Afterwards: current through R1 = (10 - 6.667) / 100 = 33.333 mA, power R1 = 0.1111 W, R2 = 0.2222 W, V1 = -0.3333 W. The absorbed powers add up to 0. ✅

## 6. The error contract

Every error message must be a clear sentence a student can understand. Messages that concern a component **include its name**. Tests check that a message *contains* the phrase below (never the whole text), so you are free to add words around it.

| Situation | Thrown by | Type | Message must contain |
|---|---|---|---|
| File cannot be opened | `NetlistParser::parseFile` | `SimulationError` | `cannot open file` |
| Line does not have 4 fields | `NetlistParser` | `ParseError` | `expected 4 fields` |
| Component name is invalid | `NetlistParser` | `ParseError` | `invalid component name` |
| First letter is not R, V or I | `NetlistParser` | `ParseError` | `unknown component type` |
| Value is not a finite number | `NetlistParser` | `ParseError` | `invalid value` |
| Resistance is 0, negative, NaN or infinite | `Resistor::validate` | `SimulationError` | `must be greater than zero` |
| Source value is NaN or infinite | `VoltageSource` / `CurrentSource::validate` | `SimulationError` | `must be a finite number` |
| Two components share a name | `Circuit::addComponent` | `SimulationError` | `duplicate component name` |
| A component has both terminals on one node | `Circuit::addComponent` | `SimulationError` | `both terminals` |
| Empty node name | `Circuit::nodeIndex` | `SimulationError` | `node name must not be empty` |
| Circuit has no components | `Circuit::validate` | `SimulationError` | `no components` |
| Nothing is connected to node 0 | `Circuit::validate` | `SimulationError` | `no ground node` |
| A node cannot reach ground | `Circuit::validate` | `SimulationError` | `not connected to ground` |
| Equations have no unique solution | `LinearSolver::solve` | `SimulationError` | `cannot be solved` **and** `singular` |

**Parser re-wrapping:** when `Circuit::addComponent` throws a plain `SimulationError` while the parser is reading line N, the parser catches it and re-throws a `ParseError(N, e.what())`. So the user sees `line 3: duplicate component name "R1"`.

**Programmer mistakes** (index out of range, null pointer, wrong vector size) are *not* user errors: throw `std::out_of_range` or `std::invalid_argument`, never `SimulationError`.

## 7. Report format

Printed to **standard output** by `Reporter::printReport`: three sections separated by one blank line. Real output of the divider:

```
=== Node voltages ===
V(1) = 10.000 V
V(2) = 6.667 V

=== Components ===
Name    Type            Current         Power
V1      VoltageSource   -33.333 mA      -333.333 mW (supplying)
R1      Resistor        33.333 mA       111.111 mW
R2      Resistor        33.333 mA       222.222 mW

=== Checks ===
KCL at every node: PASS
Power supplied = power used: PASS
```

- Node rows: every node except ground, in node-number order, written `V(<name>) = <value>`.
- Component rows: in the order the components were added.
- Add ` (supplying)` after the power when it is below `-1e-12` W.
- Check rows: `<name>: PASS`, or `<name>: FAIL (worst error 1.23e-05)`.
- **Exact spacing and column widths are not part of the contract.** Tests look for the words and numbers, so make it tidy but don't worry about being identical.

### `Reporter::formatEngineering(value, unit)`

3 decimal places, with an SI prefix chosen so the number lies from 1 up to (not including) 1000. Prefixes: `p n u m` (none) `k M G`. Values smaller than `1e-12` in size print as zero. A number that rounds up to 1000.000 moves to the next prefix. The prefix is capped at `p` and `G`.

| value | unit | result |
|---|---|---|
| `10.0` | `V` | `10.000 V` |
| `0.033333333` | `A` | `33.333 mA` |
| `-0.033333333` | `A` | `-33.333 mA` |
| `6.6666667` | `V` | `6.667 V` |
| `1500.0` | `ohm` | `1.500 kohm` |
| `2.0e-6` | `A` | `2.000 uA` |
| `0.0` | `V` | `0.000 V` |
| `1e-15` | `V` | `0.000 V` |
| `-1e-15` | `V` | `0.000 V` |
| `999.9996` | `V` | `1.000 kV` |
| `0.9999996` | `A` | `1.000 A` |
| `0.1111111` | `W` | `111.111 mW` |
| `3.2e12` | `ohm` | `3200.000 Gohm` |
| `5e-12` | `A` | `5.000 pA` |
| `1000.0` | `ohm` | `1.000 kohm` |
| `0.001` | `A` | `1.000 mA` |
| `999.0` | `ohm` | `999.000 ohm` |

## 8. Command line and exit codes

```
dcsim <netlist-file>
```

| Exit code | Meaning | Output |
|---|---|---|
| `0` | Solved, all self-checks passed | report on **stdout** |
| `1` | Problem with the input or circuit (`SimulationError`, `ParseError`) | `error: <message>` on **stderr** |
| `2` | Wrong command-line usage | usage text on **stderr** |
| `3` | Unexpected internal error (any other `std::exception`) | `internal error: <message>` on **stderr** |
| `4` | Solved, but a self-check **failed** | the report is still printed on stdout, plus a warning on stderr |

Library code (everything except `main.cpp` and `Reporter`) **never prints**. It returns values or throws.

## 9. Numeric rules

| Setting | Value | Where |
|---|---|---|
| Pivot tolerance | `1e-12` (absolute) | `LinearSolver::kPivotTolerance` |
| Self-check tolerance | `1e-9`, relative to the largest magnitude involved (with a floor of 1) | `Checks` |
| Comparing doubles in tests | `CHECK_NEAR` with an explicit tolerance. Never `==`. | all tests |
| Printed precision | 3 decimals + SI prefix | `Reporter::formatEngineering` |

## 10. Changing the contract

Only the PM changes the frozen headers or this file. A builder who finds a problem writes a **CONTRACT CHANGE REQUEST** in their PR description. The PM decides, makes the change in one pull request that updates the header, this file and any affected briefs, and tells the whole team to merge `main` into their branches.
