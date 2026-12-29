# 🧮 Brief 06: Linear solver (Gaussian elimination)

| | |
|---|---|
| **Team** | Solver (1 of 3) |
| **Branch** | `<your-name>/linear-solver`, for example `ama-b/linear-solver`. Your agent creates it before your first commit (see the box below). |
| **Owner** | ______________________ |
| **Deadline** | ______________________ |
| **Depends on** | nothing (`Matrix` is already finished in the skeleton) |
| **Others depend on you** | 08, 09 |

## 🤖 Start here (instructions for your AI agent)

1. **Ask the human for the GitHub repo URL first**, then clone it. Never guess it.
2. Read, in this order: `AGENTS.md`, `docs/CONTRACT.md`, `docs/STYLE.md`, then this brief.
3. **Work on a branch named after your human** (see the box right below this list). Never commit to `main`.
4. Run `make test` once before changing anything. It should pass (your function is a stub that throws `not implemented yet`).
5. Work only inside **Files you own**. The `.h` files are frozen: if one is wrong, raise a CONTRACT CHANGE REQUEST in your PR instead of editing it.
6. Build and test often with `make test`. Push and open a pull request into `main` titled `[Brief 06] Linear solver` when the **Definition of done** is fully ticked.
7. Explain things simply to your human: they are a student and must be able to explain every line of this module.

### 🌿 Before your first commit: the branch must carry your human's name

Run this check **before every `git commit` and every `git push`**:

1. Run `git branch --show-current`.
2. If the answer is `main`, or any branch that does not start with your human's name, **stop. Do not commit yet.**
3. **Ask your human for their first name.** If two teammates might share it, add the first letter of the surname: "Ama Boateng" becomes `ama-b`. Use lowercase letters, digits and hyphens only.
4. Create the branch and switch to it: `git checkout -b <name>/linear-solver`, for example `git checkout -b ama-b/linear-solver`. If it already exists, just `git checkout ama-b/linear-solver`.
5. Now commit. Push the first time with `git push -u origin <name>/linear-solver`, then open the pull request from that branch into `main`.

**Already committed on `main` by mistake?** Nothing is lost. Run `git switch -c <name>/linear-solver` (the new branch keeps your commits), then `git branch -f main origin/main` (puts your local `main` back as it was). Carry on from step 5.

Never push to `main`, never force-push, and never use another person's branch.

## 🎯 Your mission

This is the maths engine. After all the components have written their equations into a matrix, someone has to **solve `A · x = b`** for the unknown voltages and currents. You write that solver using **Gaussian elimination with partial pivoting**, and you make sure an unsolvable circuit gives a clear error instead of garbage numbers.

## 📦 Files you own

| File | Purpose |
|---|---|
| `src/LinearSolver.cpp` | `LinearSolver::solve` |
| `tests/test_linear_solver.cpp` | new, you create it |
| `tests/test_matrix.cpp` | already exists (5 tests). Extend it with more cases if you find gaps. |
| `src/Matrix.cpp` | already finished. You may fix a **bug** you find in it (explain it in your PR). Do not change its behaviour otherwise. |
| `docs/report-sections/06-linear-solver.md` | your 150 to 250 word report section |

Read (do not edit): `src/LinearSolver.h`, `src/Matrix.h`, `src/SimulationError.h`.

## 🔌 What you must provide (exact behaviour)

```cpp
static std::vector<double> LinearSolver::solve(Matrix a, std::vector<double> b);
```

Arguments are **by value on purpose**: you may change your own copies freely, and the caller's matrix stays untouched.

| Situation | Behaviour |
|---|---|
| `a` is not square, or `b.size() != a.rows()` | throw `std::invalid_argument` |
| An empty system (0 by 0) | return an empty vector |
| A pivot smaller than `kPivotTolerance` (1e-12) in absolute value | throw `SimulationError` whose message contains **both** `cannot be solved` **and** `singular`, e.g. `"circuit cannot be solved: the equations are singular (check for open circuits, loops of voltage sources, or parts of the circuit that are not connected)"` |
| Otherwise | return `x` with `A · x = b` |

### The algorithm

For each column `col` from left to right:

1. **Find the pivot:** among rows `col` to the bottom, pick the row whose entry in this column has the **largest absolute value**.
2. If that largest value is below `kPivotTolerance`, the system is singular: throw.
3. **Swap** that row into position `col` (`a.swapRows`, and swap the same two entries of `b`).
4. **Eliminate:** for every row below, subtract `factor × pivot row`, where `factor = a(row, col) / a(col, col)`, from the row and from `b`.

Then **back-substitute** from the last row up: `x[i] = (b[i] - sum of a(i, c) * x[c] for c > i) / a(i, i)`.

### Worked trace: a system that *needs* the row swap

`[[0, 1], [1, 0]] · x = [3, 2]`: the top-left entry is 0, so without pivoting you would divide by zero.

| Step | Matrix | b | What happens |
|---|---|---|---|
| start | `[0 1; 1 0]` | `[3, 2]` | column 0: largest entry is in row 1 |
| swap rows 0 and 1 | `[1 0; 0 1]` | `[2, 3]` | already upper-triangular, nothing to eliminate |
| back-substitute | | | `x[1] = 3 / 1 = 3`, then `x[0] = (2 - 0) / 1 = 2` |
| answer | | | `x = [2, 3]` ✅ |

### The real system your solver will meet

The voltage divider from `docs/CONTRACT.md` section 5 gives this matrix. Your solver must return `x ≈ [10, 6.666667, -0.033333]`:

```
|  0.01   -0.01    1 |       |  0 |
| -0.01    0.015   0 |  x =  |  0 |
|  1       0       0 |       | 10 |
```

## ⭐ How good it must be

- `solve` is under about 40 lines. Split into `findPivotRow`, `eliminateBelow`, `backSubstitute` in an anonymous namespace.
- Named constant for the tolerance (it already exists in the header). No other magic numbers.
- Correct on the case that breaks naive solvers: **a zero on the diagonal**.
- You can explain, without notes: why we pick the *largest* pivot (it keeps rounding errors small), what "singular" means in circuit terms (an open circuit, or two ideal voltage sources fighting over the same nodes), and why the arguments are passed by value.

## 🧪 Tests you must write

For every test of `solve`, also check the answer by multiplying back: `a.multiply(x)` must equal `b` within about `1e-9`. Keep a copy of the original matrix in the test for that.

| Test name | What it checks |
|---|---|
| `solver_solves_one_by_one` | `[4] x = [8]` gives 2 |
| `solver_solves_two_by_two` | `[[2,1],[1,3]] x = [5,10]` gives `[1, 3]` |
| `solver_solves_three_by_three` | a system with a known integer answer you work out by hand |
| `solver_needs_row_swap_for_zero_on_the_diagonal` | the worked trace above gives `[2, 3]` |
| `solver_picks_the_largest_pivot` | `[[1e-10, 1], [1, 1]] x = [1, 2]` gives about `[1, 1]` (a bad pivot choice loses accuracy) |
| `solver_solves_the_voltage_divider_matrix` | the 3 by 3 above gives `[10, 6.666667, -0.033333]` |
| `solver_solves_a_larger_diagonally_dominant_system` | 6 by 6 with `x = [1,2,3,4,5,6]`: build `b = A·x` by hand-coded multiplication, solve, compare |
| `solver_leaves_the_callers_matrix_untouched` | call `solve` on a copy; the original `Matrix` is unchanged |
| `solver_reports_singular_duplicate_rows` | phrase `cannot be solved` **and** phrase `singular` |
| `solver_reports_singular_zero_row` | a row of zeros |
| `solver_reports_singular_zero_matrix` | all zeros |
| `solver_rejects_non_square_matrix` | `std::invalid_argument` |
| `solver_rejects_wrong_sized_vector` | `std::invalid_argument` |
| `solver_empty_system_returns_empty_vector` | 0 by 0 |

Add 3 or more extra `Matrix` tests to `tests/test_matrix.cpp` (for example `swapRows` with the same row twice, `multiply` on a non-square matrix, `toString` containing a known value).

## ✅ Definition of done

- [ ] `make test` and the `-Werror` version both pass
- [ ] No `DCSIM_NOT_IMPLEMENTED()` left in `LinearSolver.cpp`
- [ ] All tests above exist and pass
- [ ] Report section written: `docs/report-sections/06-linear-solver.md` (150 to 250 words)
- [ ] Every commit is on a branch named after me (`<name>/linear-solver`), none on `main`
- [ ] Pull request opened with this list ticked

## 🚫 Do not

- Use an external maths library (Eigen etc.) or `std::inverse`-style shortcuts: this module is the maths.
- Compute the matrix inverse. Elimination plus back-substitution only.
- Print anything. Report problems by throwing.

---

## 🗣️ For the PM: how to explain this brief to your builder

*(The builder's AI agent can skip this section. It is only for the project manager.)*

**Say it like this (about 30 seconds):**

> "This is the maths engine. After the parts have written their equations into a big grid, the solver finds the answers, just like the simultaneous equations from school: use one equation to remove a variable from the others, repeat, then work backwards. Two extras. Always divide by the biggest number available, because that keeps rounding errors tiny and avoids dividing by zero. And if the equations have no single answer, say so clearly instead of printing nonsense."

**Make sure they leave knowing:**

1. `Matrix` is already finished. They own `LinearSolver.cpp`, its tests, and extra tests for `Matrix`.
2. The arguments are taken **by value** on purpose.
3. The singular-system error must contain **both** `cannot be solved` and `singular`.
4. No external maths library and no matrix inverse. Elimination plus back-substitution only.
5. Every solver test also checks the answer by multiplying back (`A·x` must equal `b`).

**Their first hour:** clone, `make test`, let the agent make their named branch, then solve a 2×2 system on paper together, including the `[[0,1],[1,0]]` example from the brief that needs a row swap.

**Questions to ask them, and what a good answer sounds like:**

| Ask | A good answer |
|---|---|
| What is pivoting, and why the largest number? | Swapping rows so the number we divide by is the biggest in its column. Small divisors blow up rounding errors, and a zero would crash. |
| What does "singular" mean for a circuit? | The equations don't pin down one answer: an open circuit, a floating part, or two ideal batteries disagreeing. |
| Why are the arguments passed by value? | The solver can scribble on its own copies while the caller's matrix stays untouched. |
| How do you know the answer is right? | Multiply the matrix by the answer and compare with the right-hand side. |

**Red flags in their pull request:** it uses an inverse or an outside library; no test with a zero on the diagonal; no singular tests; `Matrix` behaviour changed rather than a bug fixed.
