# 🧩 Brief 07: MnaSystem (building the equations)

| | |
|---|---|
| **Team** | Solver (2 of 3) |
| **Branch** | `<your-name>/mna-system`, for example `ama-b/mna-system`. Your agent creates it before your first commit (see the box below). |
| **Owner** | ______________________ |
| **Deadline** | ______________________ |
| **Depends on** | nothing (`Matrix` is already finished, and you test with the stamp calls directly) |
| **Others depend on you** | 08, 09 |

## 🤖 Start here (instructions for your AI agent)

1. **Ask the human for the GitHub repo URL first**, then clone it. Never guess it.
2. Read, in this order: `AGENTS.md`, `docs/CONTRACT.md` (especially **section 5**), `docs/STYLE.md`, then this brief.
3. **Work on a branch named after your human** (see the box right below this list). Never commit to `main`.
4. Run `make test` once before changing anything. It should pass (your functions are stubs that throw `not implemented yet`).
5. Work only inside **Files you own**. The `.h` files are frozen: if one is wrong, raise a CONTRACT CHANGE REQUEST in your PR instead of editing it.
6. Build and test often with `make test`. Push and open a pull request into `main` titled `[Brief 07] MnaSystem` when the **Definition of done** is fully ticked.
7. Explain things simply to your human: they are a student and must be able to explain every line of this module.

### 🌿 Before your first commit: the branch must carry your human's name

Run this check **before every `git commit` and every `git push`**:

1. Run `git branch --show-current`.
2. If the answer is `main`, or any branch that does not start with your human's name, **stop. Do not commit yet.**
3. **Ask your human for their first name.** If two teammates might share it, add the first letter of the surname: "Ama Boateng" becomes `ama-b`. Use lowercase letters, digits and hyphens only.
4. Create the branch and switch to it: `git checkout -b <name>/mna-system`, for example `git checkout -b ama-b/mna-system`. If it already exists, just `git checkout ama-b/mna-system`.
5. Now commit. Push the first time with `git push -u origin <name>/mna-system`, then open the pull request from that branch into `main`.

**Already committed on `main` by mistake?** Nothing is lost. Run `git switch -c <name>/mna-system` (the new branch keeps your commits), then `git branch -f main origin/main` (puts your local `main` back as it was). Carry on from step 5.

Never push to `main`, never force-push, and never use another person's branch.

## 🎯 Your mission

Components do not touch the matrix themselves. They say things like "I am a 0.01 siemens conductance between nodes 1 and 2" through the `MnaStamper` interface, and **you turn those statements into numbers in the right cells of the matrix** `A` and the right-hand side `b`. You are the translator between "circuit language" and "maths language".

`MnaSystem` implements `MnaStamper` (inheritance + interface), and it also converts the solver's answer back into a `Solution` that everyone else understands.

## 📦 Files you own

| File | Purpose |
|---|---|
| `src/MnaSystem.cpp` | constructor, the three `stamp...` functions, `toSolution` |
| `tests/test_mna_system.cpp` | new, you create it |
| `docs/report-sections/07-mna-system.md` | your 150 to 250 word report section |

Read (do not edit): `src/MnaSystem.h`, `src/MnaStamper.h`, `src/Matrix.h`, `src/Solution.h`.

## 🔌 What you must provide (exact behaviour)

### The layout (memorise this picture)

With `N` non-ground nodes and `M` voltage sources, the system has size `N + M`.

```
                node 1 .. node N | source 0 .. source M-1        unknown x
        row/col:  0 ..  N-1      |   N .. N+M-1                  x = [ v1 .. vN | j0 .. j(M-1) ]
```

Node `n` lives at row and column `n - 1`. Voltage source `k` lives at row and column `N + k`. **Ground (node 0) has no row or column**, so whenever a stamp touches node 0 you skip that part.

### Constructor `MnaSystem(int nonGroundNodeCount, int voltageSourceCount)`

Size `matrix_` as `(N+M) x (N+M)` of zeros and `rhs_` as `N+M` zeros. Negative counts: throw `std::invalid_argument`. (`MnaSystem(0, 0)` is legal: an empty system.)

### The three stamps

| Function | What it writes |
|---|---|
| `stampConductance(a, b, g)` | `A[a][a] += g`, `A[b][b] += g`, `A[a][b] -= g`, `A[b][a] -= g`. Skip every term that involves node 0. |
| `stampCurrentSource(from, to, amps)` | `b[to] += amps`, `b[from] -= amps`. Skip node 0. |
| `stampVoltageSource(p, n, k, volts)` | with `row = N + k`: `A[p][row] += 1`, `A[row][p] += 1`, `A[n][row] -= 1`, `A[row][n] -= 1` (skip node 0), and `b[row] = volts` |

(`[node]` above means that node's row or column, `node - 1`.)

Errors: a node number below 0 or above `N`, or a source index below 0 or at/above `M`, throws `std::out_of_range`. Use the bounds-checked `Matrix` accessors and add your own explicit checks for `rhs_`.

### `Solution toSolution(const std::vector<double>& x) const`

- `x.size() != size()` throws `std::invalid_argument`.
- `nodeVoltages` has `N + 1` entries: `[0]` is `0.0` (ground), `[n] = x[n - 1]`.
- `sourceCurrents` has `M` entries: `[k] = x[N + k]`.

### Worked example to test against

The divider (`V1 1 0 10`, `R1 1 2 100`, `R2 2 0 200`) has `N = 2`, `M = 1`. Stamping it with these calls...

```
stampVoltageSource(1, 0, 0, 10.0)
stampConductance(1, 2, 0.01)
stampConductance(2, 0, 0.005)
```

...must produce exactly this system:

```
|  0.01   -0.01    1 |       |  0 |
| -0.01    0.015   0 |  x =  |  0 |
|  1       0       0 |       | 10 |
```

## ⭐ How good it must be

- One small private-style helper for "row index of node n, or 'skip' for ground" (for example a function returning `std::optional<std::size_t>`, or a simple `if (node > 0)` helper) so the stamp functions read like the table above.
- No duplicated index arithmetic scattered through the file.
- Clear error messages for the programmer mistakes (say which node or index was wrong).
- You can explain, without notes: why the matrix has an extra row per voltage source, why ground is left out, and how a resistor stamp makes KCL (current in = current out) true.

## 🧪 Tests you must write

Only `Matrix` and `MnaSystem` are needed: no other builder's code.

| Test name | What it checks |
|---|---|
| `mna_new_system_is_all_zeros_with_the_right_size` | `MnaSystem(3, 2)`: `size() == 5`, matrix 5 by 5, `rhs()` has 5 zeros |
| `mna_empty_system_is_allowed` | `MnaSystem(0, 0)` has size 0 |
| `mna_rejects_negative_counts` | `std::invalid_argument` |
| `mna_conductance_between_two_nodes` | `g = 0.01` between 1 and 2 in a 2-node system gives `[[0.01,-0.01],[-0.01,0.01]]` |
| `mna_conductance_to_ground_touches_only_the_diagonal` | `g = 0.005` between 2 and 0: only `A[1][1] == 0.005` |
| `mna_conductances_accumulate` | two parallel resistors add their `g` |
| `mna_current_source_fills_the_right_hand_side` | `from 0 to 1, 0.002 A`: `rhs[0] == +0.002`. And `from 1 to 2`: `rhs[0] -= amps` and `rhs[1] += amps`. |
| `mna_voltage_source_adds_row_column_and_voltage` | the 4 entries and `rhs[N+k] == volts` |
| `mna_voltage_source_with_minus_node_not_ground` | both `-1` entries appear |
| `mna_second_voltage_source_uses_the_next_row` | source index 1 uses row/col `N + 1` |
| `mna_divider_matches_the_contract_example` | the three stamp calls above give the exact 3 by 3 matrix and `rhs = [0, 0, 10]` |
| `mna_out_of_range_node_or_index_throws` | node 9 in a 2-node system, source index 5 with `M = 1`: `std::out_of_range` |
| `mna_to_solution_unpacks_x` | `x = [10, 6.667, -0.0333]` with `N = 2`: `nodeVoltages == {0, 10, 6.667}`, `sourceCurrents == {-0.0333}` |
| `mna_to_solution_rejects_wrong_length` | `std::invalid_argument` |

## ✅ Definition of done

- [ ] `make test` and the `-Werror` version both pass
- [ ] No `DCSIM_NOT_IMPLEMENTED()` left in `MnaSystem.cpp`
- [ ] All tests above exist and pass
- [ ] The divider test uses the exact numbers in this brief
- [ ] Report section written: `docs/report-sections/07-mna-system.md` (150 to 250 words)
- [ ] Every commit is on a branch named after me (`<name>/mna-system`), none on `main`
- [ ] Pull request opened with this list ticked

## 🚫 Do not

- Edit `MnaStamper.h`: other builders' tests already use it.
- Solve anything here. You only *build* the system. `LinearSolver` solves it.
- Print anything.

---

## 🗣️ For the PM: how to explain this brief to your builder

*(The builder's AI agent can skip this section. It is only for the project manager.)*

**Say it like this (about 30 seconds):**

> "The parts don't write into the big grid of equations themselves. They announce what they are, like 'I'm a conductance between point 1 and point 2', and MnaSystem puts the numbers in the right boxes. Picture a form-filler who knows the layout: one row and column for each connection point, plus one extra for each battery. Ground is left out, because it is the 0 volt reference."

**Make sure they leave knowing:**

1. Their files are `MnaSystem.cpp` and `test_mna_system.cpp`.
2. The layout picture in their brief: node `n` lives at row and column `n − 1`, battery `k` at `N + k`.
3. Every stamp must **skip ground** (node 0).
4. They only *build* the equations. `LinearSolver` solves them.
5. Their tests need only `Matrix` and `MnaSystem`, so they are fully independent. The tests must include the exact divider matrix from the contract.

**Their first hour:** clone, `make test`, let the agent make their named branch, then draw the 3×3 divider matrix on paper together and decide which stamp call fills which box.

**Questions to ask them, and what a good answer sounds like:**

| Ask | A good answer |
|---|---|
| Why an extra row for each voltage source? | Its current is an unknown, so we need one more equation: voltage at + minus voltage at − equals the battery voltage. |
| Why is ground left out? | It is defined as 0 V, so it isn't an unknown, and its equation would be redundant. |
| How does a resistor stamp make "current in = current out" true? | Each node's row says the current leaving through its resistors equals the current injected. The stamp adds `g·(Va − Vb)` to one row and the opposite to the other. |
| Which row is node 3? | Row 2, because node `n` lives at `n − 1`. |

**Red flags in their pull request:** off-by-one mistakes; ground not skipped; the right-hand side not set for a voltage source; the divider test doesn't match the contract numbers.
