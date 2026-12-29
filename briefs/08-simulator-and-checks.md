# 🎛️ Brief 08: Simulator and self-checks

| | |
|---|---|
| **Team** | Solver (3 of 3) |
| **Branch** | `<your-name>/simulator`, for example `ama-b/simulator`. Your agent creates it before your first commit (see the box below). |
| **Owner** | ______________________ |
| **Deadline** | ______________________ |
| **Depends on** | Briefs 01, 02, 03 (real components and `Circuit`), 06 (`LinearSolver`) and 07 (`MnaSystem`) for your *tests*. You can write the code straight away against the headers. |
| **Others depend on you** | 05, 09, 10 |

## 🤖 Start here (instructions for your AI agent)

1. **Ask the human for the GitHub repo URL first**, then clone it. Never guess it.
2. Read, in this order: `AGENTS.md`, `docs/CONTRACT.md`, `docs/STYLE.md`, then this brief.
3. **Work on a branch named after your human** (see the box right below this list). Never commit to `main`.
4. Run `make test` once before changing anything. It should pass (your functions are stubs that throw `not implemented yet`).
5. Work only inside **Files you own**. The `.h` files are frozen: if one is wrong, raise a CONTRACT CHANGE REQUEST in your PR instead of editing it.
6. Build and test often with `make test`. Push and open a pull request into `main` titled `[Brief 08] Simulator and checks` when the **Definition of done** is fully ticked.
7. Explain things simply to your human: they are a student and must be able to explain every line of this module.

### 🌿 Before your first commit: the branch must carry your human's name

Run this check **before every `git commit` and every `git push`**:

1. Run `git branch --show-current`.
2. If the answer is `main`, or any branch that does not start with your human's name, **stop. Do not commit yet.**
3. **Ask your human for their first name.** If two teammates might share it, add the first letter of the surname: "Ama Boateng" becomes `ama-b`. Use lowercase letters, digits and hyphens only.
4. Create the branch and switch to it: `git checkout -b <name>/simulator`, for example `git checkout -b ama-b/simulator`. If it already exists, just `git checkout ama-b/simulator`.
5. Now commit. Push the first time with `git push -u origin <name>/simulator`, then open the pull request from that branch into `main`.

**Already committed on `main` by mistake?** Nothing is lost. Run `git switch -c <name>/simulator` (the new branch keeps your commits), then `git branch -f main origin/main` (puts your local `main` back as it was). Carry on from step 5.

Never push to `main`, never force-push, and never use another person's branch.

## 🎯 Your mission

You are the **conductor**. Two jobs:

1. **`Simulator`** runs the whole solving pipeline: validate the circuit, ask every component to stamp its equations, solve, and package the answer as a `Solution`.
2. **`Checks`** is the program's lie detector. After solving, it re-checks the answer with two laws of physics that must always be true. If either fails, something is wrong in somebody's code, and the user is told.

This is where polymorphism shows: your loop calls `component->stamp(system)` on resistors, batteries and current sources without caring which is which.

## 📦 Files you own

| File | Purpose |
|---|---|
| `src/Simulator.cpp` | `Simulator::run` |
| `src/Checks.cpp` | `checkKcl`, `checkPowerBalance`, `runAllChecks` |
| `tests/test_simulator.cpp` | new, you create it |
| `tests/test_checks.cpp` | new, you create it |
| `docs/report-sections/08-simulator-and-checks.md` | your 150 to 250 word report section |

Read (do not edit): `src/Simulator.h`, `src/Checks.h`, `src/Circuit.h`, `src/Component.h`, `src/MnaSystem.h`, `src/LinearSolver.h`, `src/Solution.h`.

## 🔌 What you must provide (exact behaviour)

### `Solution Simulator::run() const`

Exactly these steps, in this order:

1. `circuit_.validate()`
2. `N = circuit_.nodeCount() - 1` and `M = circuit_.voltageSourceCount()`, then `MnaSystem system(N, M)`
3. For every component: `component->stamp(system)`
4. `x = LinearSolver::solve(system.matrix(), system.rhs())`
5. `return system.toSolution(x)`

Errors from the steps pass through untouched (they already carry the right message). If you want to add a helpful hint to the singular-system message, catch `SimulationError`, and re-throw one that **still contains** `cannot be solved` and `singular`.

### `CheckResult checkKcl(circuit, solution, tolerance = 1e-9)`

**Kirchhoff's current law:** at every non-ground node, the currents *leaving* through all components add up to zero.

- Current leaves node `n` through a component as `+current()` if `n == nodeA()`, and `-current()` if `n == nodeB()`.
- `worstError` = the largest `|sum|` over all non-ground nodes (0 if there are none).
- `passed` = `worstError <= tolerance * scale`, where `scale = max(1.0, largest |current| in the circuit)`.
- `name` = `kKclCheckName`.

### `CheckResult checkPowerBalance(circuit, solution, tolerance = 1e-9)`

**Conservation of energy:** the powers absorbed by all components add up to zero (what batteries supply, resistors use).

- `worstError` = `|sum of power()|`.
- `passed` = `worstError <= tolerance * scale`, where `scale = max(1.0, largest |power|)`.
- `name` = `kPowerBalanceCheckName`.

### `std::vector<CheckResult> runAllChecks(circuit, solution)`

Returns `{ checkKcl(...), checkPowerBalance(...) }` in that order, with default tolerances.

## ⭐ How good it must be

- `run()` is about 10 lines and reads exactly like the five steps above.
- Both checks use one small shared helper for the "scale and compare" logic.
- Checks are **honest**: they must be able to *fail*. A check that always passes is worse than none. Your tests prove they can fail.
- You can explain, without notes: why checking the answer after solving catches bugs in *other people's* code, what KCL says in plain words, and why the powers add up to zero.

## 🧪 Tests you must write

Build circuits in the test **by hand in code** (not with the parser, which may not be merged yet): add components to a `Circuit` with `circuit.nodeIndex("1")` and `std::make_unique<dcsim::Resistor>(...)`.

**`tests/test_simulator.cpp`**: all expected numbers are verified by an independent solver.

| Test name | Circuit | Expected |
|---|---|---|
| `simulator_solves_the_voltage_divider` | V1 1 0 10, R1 1 2 100, R2 2 0 200 | V(1) = 10, V(2) = 6.66667, source current -0.0333333 |
| `simulator_solves_a_series_circuit` | V1 1 0 12, R1 1 2 100, R2 2 3 200, R3 3 0 300 | V = 12, 10, 6 |
| `simulator_solves_a_parallel_circuit` | V1 1 0 12, R1 1 0 100, R2 1 0 200 | source current -0.18 |
| `simulator_solves_a_current_source` | I1 0 1 0.002, R1 1 0 1000 | V(1) = 2 |
| `simulator_solves_two_voltage_sources` | V1 1 0 10, V2 3 0 5, R1 1 2 100, R2 2 3 200, R3 2 0 300 | V(2) = 6.81818, source currents -0.0318182 and 0.00909091 |
| `simulator_ground_voltage_is_always_zero` | any of the above | `voltage(0) == 0` |
| `simulator_rejects_empty_circuit` | nothing added | phrase `no components` |
| `simulator_rejects_circuit_without_ground` | V1 1 2 10, R1 1 2 100 | phrase `no ground node` |
| `simulator_rejects_floating_part` | V1 1 0 10, R1 1 0 100, R2 5 6 100 | phrase `not connected to ground` |
| `simulator_reports_conflicting_voltage_sources` | V1 1 0 10, V2 1 0 5, R1 1 0 100 | phrase `cannot be solved` and `singular` |

**`tests/test_checks.cpp`**

| Test name | What it checks |
|---|---|
| `kcl_passes_on_a_correct_solution` | solve the divider with `Simulator`, then `passed == true` and `worstError` tiny |
| `power_balance_passes_on_a_correct_solution` | same |
| `kcl_fails_when_a_node_voltage_is_wrong` | solve, then **corrupt** `solution.nodeVoltages[2] += 1.0`: `passed == false` |
| `power_balance_fails_when_a_current_is_wrong` | solve, then corrupt `sourceCurrents[0]`: `passed == false` |
| `checks_have_the_contract_names` | `name == kKclCheckName` / `kPowerBalanceCheckName` |
| `run_all_checks_returns_both_in_order` | size 2, KCL first |
| `checks_pass_on_the_larger_ladder_circuit` | 11-component ladder (the `H` circuit in Brief 09), both pass |

## ✅ Definition of done

- [ ] `make test` and the `-Werror` version both pass (your tests wait for 01, 02, 03, 06, 07: say so in your PR if they are not merged yet)
- [ ] No `DCSIM_NOT_IMPLEMENTED()` left in `Simulator.cpp` or `Checks.cpp`
- [ ] All tests above exist, including the two that prove the checks can **fail**
- [ ] Report section written: `docs/report-sections/08-simulator-and-checks.md` (150 to 250 words)
- [ ] Every commit is on a branch named after me (`<name>/simulator`), none on `main`
- [ ] Pull request opened with this list ticked

## 🚫 Do not

- Call `LinearSolver` or `MnaSystem` code from anywhere except `Simulator::run`.
- Look at a component's concrete type (`dynamic_cast`, `typeName() == "Resistor"`): the whole point is that you do not need to.
- Print anything.

---

## 🗣️ For the PM: how to explain this brief to your builder

*(The builder's AI agent can skip this section. It is only for the project manager.)*

**Say it like this (about 30 seconds):**

> "Simulator is the conductor: check the circuit makes sense, ask every part to write its equations, solve them, and package the answer. Checks is the proofreader. After the answer is found, it re-checks it against two laws of physics. If either fails, there is a bug somewhere in the team's code and the user gets warned. It's the program's lie detector."

**Make sure they leave knowing:**

1. Their files are `Simulator.cpp`, `Checks.cpp` and two test files.
2. `run()` follows exactly five steps, in order.
3. Their checks must be able to **fail**. Two tests must corrupt a solution on purpose and see the check catch it.
4. They never look at a part's concrete type. They only call `stamp()` and `current()`.
5. They build test circuits in code, not with the parser. Their tests wait for Briefs 01, 02, 03, 06 and 07.

**Their first hour:** clone, `make test`, let the agent make their named branch, then talk through the five steps of `run()` and the two checks in plain words before coding.

**Questions to ask them, and what a good answer sounds like:**

| Ask | A good answer |
|---|---|
| What does KCL say, in plain words? | What flows into a junction flows out of it. Nothing piles up or vanishes, like water at a pipe junction. |
| Why do the powers add up to zero? | Energy is conserved: what the batteries give is exactly what the resistors use. |
| Why do these checks catch *other people's* bugs? | They don't trust the solver. They re-test the final answer against basic physics. |
| Why avoid `dynamic_cast` or testing the type name? | Polymorphism: the simulator just calls `stamp()`, so a new kind of part works without changing the simulator. |

**Red flags in their pull request:** a check that can never fail; no corrupted-solution tests; code that branches on component type; anything printed.
