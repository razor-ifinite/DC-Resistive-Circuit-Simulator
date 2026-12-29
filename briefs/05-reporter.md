# 🖨️ Brief 05: Reporter (printing the results)

| | |
|---|---|
| **Team** | Input/Output (2 of 2) |
| **Branch** | `<your-name>/reporter`, for example `ama-b/reporter`. Your agent creates it before your first commit (see the box below). |
| **Owner** | ______________________ |
| **Deadline** | ______________________ |
| **Depends on** | `formatEngineering` depends on nothing. The report tests need real `Circuit` and components (Briefs 01, 02, 03). |
| **Others depend on you** | 09, 10 |

## 🤖 Start here (instructions for your AI agent)

1. **Ask the human for the GitHub repo URL first**, then clone it. Never guess it.
2. Read, in this order: `AGENTS.md`, `docs/CONTRACT.md` (especially **section 7**), `docs/STYLE.md`, then this brief.
3. **Work on a branch named after your human** (see the box right below this list). Never commit to `main`.
4. Run `make test` once before changing anything. It should pass (your functions are stubs that throw `not implemented yet`).
5. Work only inside **Files you own**. The `.h` files are frozen: if one is wrong, raise a CONTRACT CHANGE REQUEST in your PR instead of editing it.
6. Build and test often with `make test`. Push and open a pull request into `main` titled `[Brief 05] Reporter` when the **Definition of done** is fully ticked.
7. Explain things simply to your human: they are a student and must be able to explain every line of this module.

### 🌿 Before your first commit: the branch must carry your human's name

Run this check **before every `git commit` and every `git push`**:

1. Run `git branch --show-current`.
2. If the answer is `main`, or any branch that does not start with your human's name, **stop. Do not commit yet.**
3. **Ask your human for their first name.** If two teammates might share it, add the first letter of the surname: "Ama Boateng" becomes `ama-b`. Use lowercase letters, digits and hyphens only.
4. Create the branch and switch to it: `git checkout -b <name>/reporter`, for example `git checkout -b ama-b/reporter`. If it already exists, just `git checkout ama-b/reporter`.
5. Now commit. Push the first time with `git push -u origin <name>/reporter`, then open the pull request from that branch into `main`.

**Already committed on `main` by mistake?** Nothing is lost. Run `git switch -c <name>/reporter` (the new branch keeps your commits), then `git branch -f main origin/main` (puts your local `main` back as it was). Carry on from step 5.

Never push to `main`, never force-push, and never use another person's branch.

## 🎯 Your mission

The simulator is only useful if its answers are easy to read. You turn a `Solution` into a tidy report, and you write the number formatter that shows `0.033333 A` as `33.333 mA` the way an engineer would.

## 📦 Files you own

| File | Purpose |
|---|---|
| `src/Reporter.cpp` | `formatEngineering`, `printNodeVoltages`, `printComponents`, `printChecks`, `printReport` |
| `tests/test_reporter.cpp` | new, you create it |
| `docs/report-sections/05-reporter.md` | your 150 to 250 word report section |

Read (do not edit): `src/Reporter.h`, `src/Checks.h`, `src/Circuit.h`, `src/Component.h`, `src/Solution.h`.

## 🔌 What you must provide (exact behaviour)

### `static std::string formatEngineering(double value, const std::string& unit)`

Format with **3 decimals and an SI prefix** so the number sits from 1 up to (not including) 1000. Prefixes: `p n u m` (none) `k M G`. Then a space, the prefix and the unit, e.g. `"33.333 mA"`.

Rules:

1. If `|value| < 1e-12`, treat it as exactly `0` and print `0.000 <unit>` (no prefix, never `-0.000`). Tiny leftovers from rounding must not print as `0.000 pV`.
2. Pick the prefix from the size of the value. Clamp to `p` at the small end and `G` at the large end (so `3.2e12` prints `3200.000 Gohm`).
3. **Rounding can carry:** `999.9996` rounds to `1000.000`, so move up one prefix and print `1.000 kV`. Same for `0.9999996 A` which becomes `1.000 A`.
4. Keep the sign for negatives.

**All of these must hold** (they are copied from `docs/CONTRACT.md`, and are verified):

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

Tip: `std::log10`, `std::floor`, `std::pow` and `<iomanip>`'s `std::fixed` / `std::setprecision(3)` do most of the work.

### The print functions

Everything is written to the stream given to the constructor (`out_`). **Never use `std::cout` directly.**

| Function | Output |
|---|---|
| `printNodeVoltages` | Header line `=== Node voltages ===`, then one row per **non-ground** node in node-number order: `V(<node name>) = <formatted volts>` |
| `printComponents` | Header line `=== Components ===`, a column heading row `Name Type Current Power`, then one row per component in the order added: name, `typeName()`, current formatted with `A`, power formatted with `W`. When power is below `-1e-12` add ` (supplying)` after it. |
| `printChecks` | Header line `=== Checks ===`, then one row per check: `<name>: PASS` or `<name>: FAIL (worst error 1.23e-05)` (scientific notation, 2 decimals) |
| `printReport` | The three sections above in that order, **one blank line between sections**, ending with a newline and no trailing spaces |

Real output for the divider (alignment is yours to make tidy, but the words and numbers must be there):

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

## ⭐ How good it must be

- Neat columns: use `std::left`, `std::setw` and compute widths from the longest name if you can. Long component or node names must not break the layout.
- One small private-style helper per job in an anonymous namespace (`prefixFor`, `padRight`...). No function over about 40 lines.
- No hard-coded component types: print `component->typeName()` and `component->unit()` so a new component type would just work.
- You can explain, without notes: what an SI prefix is, why `formatEngineering` handles the "rounds up to 1000" case, and why the reporter takes an `std::ostream&` instead of printing to the screen directly (so tests can capture the text).

## 🧪 Tests you must write

For the print tests, build a small `Circuit` by hand (or ask the PM which merged briefs you can use), build a `Solution` by hand, print into a `std::ostringstream`, and check the text **contains** the expected words and numbers (`out.find("6.667 V") != std::string::npos`). Do not compare whole outputs character for character.

| Test name | What it checks |
|---|---|
| `format_matches_every_example_in_the_contract` | all 17 rows of the table above |
| `format_keeps_the_sign` | `-0.5 A` gives `-500.000 mA` |
| `format_never_prints_negative_zero` | `-0.0` and `-1e-13` give `0.000 V` |
| `format_clamps_to_the_smallest_and_largest_prefix` | `1e-20` gives `0.000`, and `5e15` gives `5000000.000 Gohm` |
| `report_node_rows_skip_ground_and_use_node_names` | row for `V(1)`, no row for `V(0)`. Use names like `in` and `out` to prove names are used. |
| `report_lists_every_component_in_order` | names appear in the order added |
| `report_shows_supplying_for_negative_power` | a source row contains `(supplying)`, a resistor row does not |
| `report_prints_pass_and_fail_checks` | one passing and one failing `CheckResult` |
| `report_sections_are_separated_by_blank_lines` | `\n\n=== Components ===` and `\n\n=== Checks ===` appear |
| `report_output_has_no_trailing_spaces` | no line ends with a space, and the text ends with `\n` |
| `report_handles_long_names` | a 20-character component name still prints its numbers |

## ✅ Definition of done

- [ ] `make test` and the `-Werror` version both pass
- [ ] No `DCSIM_NOT_IMPLEMENTED()` left in `Reporter.cpp`
- [ ] All 17 contract examples pass in `format_matches_every_example_in_the_contract`
- [ ] Report section written: `docs/report-sections/05-reporter.md` (150 to 250 words)
- [ ] Every commit is on a branch named after me (`<name>/reporter`), none on `main`
- [ ] Pull request opened with this list ticked

## 🚫 Do not

- Print to `std::cout` or `std::cerr` directly.
- Change the section headers or the check names: tests in other briefs look for them.
- Round values yourself before formatting: pass the raw `double` to `formatEngineering`.

---

## 🗣️ For the PM: how to explain this brief to your builder

*(The builder's AI agent can skip this section. It is only for the project manager.)*

**Say it like this (about 30 seconds):**

> "The reporter is the screen of the calculator. The solver gives raw numbers like 0.0333333, but engineers want to read '33.333 mA'. You make the numbers readable and lay the results out in three tidy sections. The reporter writes to whatever stream it is handed, so a test can capture the text instead of someone staring at a screen."

**Make sure they leave knowing:**

1. Their files are `Reporter.cpp` and `test_reporter.cpp`.
2. `formatEngineering` must pass **all 17 rows** of the table in their brief. That table is the specification.
3. They never use `std::cout` directly. They write to the stream the Reporter was given.
4. The exact column widths are theirs to choose, but the words and numbers must appear.
5. The formatter needs nobody else's code. The report-printing tests need Briefs 01 to 03 merged.

**Their first hour:** clone, `make test`, let the agent make their named branch, then start with `formatEngineering` and its 17-row test. It is small, self-contained and quick to finish.

**Questions to ask them, and what a good answer sounds like:**

| Ask | A good answer |
|---|---|
| What is an SI prefix? | A shorthand for powers of 1000: milli is a thousandth, kilo is a thousand, micro is a millionth, and so on. |
| Why does 999.9996 need special handling? | Rounded to 3 decimals it would print `1000.000 V`, which breaks the "between 1 and 1000" rule, so it moves up to `1.000 kV`. |
| Why take an `ostream&` instead of printing directly? | A test can pass a string stream and check the text, and `main` can decide where output goes. |
| What does "(supplying)" mean? | The power is negative, so that part is giving energy to the circuit. |

**Red flags in their pull request:** `std::cout` in `Reporter.cpp`; trailing spaces at the end of lines; `-0.000` appearing; component types hard-coded instead of using `typeName()`; tests that compare the whole output character for character.
