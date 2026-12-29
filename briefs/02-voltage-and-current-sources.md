# 🔋 Brief 02: Voltage source and Current source

| | |
|---|---|
| **Team** | Model (2 of 3) |
| **Branch** | `<your-name>/sources`, for example `ama-b/sources`. Your agent creates it before your first commit (see the box below). |
| **Owner** | ______________________ |
| **Deadline** | ______________________ |
| **Depends on** | Brief 01 for the inherited `power()`: the PM merges 01 first. You can write all your code and most tests before that. |
| **Others depend on you** | 03, 04, 05, 08, 09 |

## 🤖 Start here (instructions for your AI agent)

1. **Ask the human for the GitHub repo URL first**, then clone it. Never guess it.
2. Read, in this order: `AGENTS.md`, `docs/CONTRACT.md`, `docs/STYLE.md`, then this brief.
3. **Work on a branch named after your human** (see the box right below this list). Never commit to `main`.
4. Run `make test` once before changing anything. It should pass (your functions are stubs that throw `not implemented yet`).
5. Work only inside **Files you own**. The `.h` files are frozen: if one is wrong, raise a CONTRACT CHANGE REQUEST in your PR instead of editing it.
6. Build and test often with `make test`. Push and open a pull request into `main` titled `[Brief 02] Voltage and current sources` when the **Definition of done** is fully ticked.
7. Explain things simply to your human: they are a student and must be able to explain every line of this module.

### 🌿 Before your first commit: the branch must carry your human's name

Run this check **before every `git commit` and every `git push`**:

1. Run `git branch --show-current`.
2. If the answer is `main`, or any branch that does not start with your human's name, **stop. Do not commit yet.**
3. **Ask your human for their first name.** If two teammates might share it, add the first letter of the surname: "Ama Boateng" becomes `ama-b`. Use lowercase letters, digits and hyphens only.
4. Create the branch and switch to it: `git checkout -b <name>/sources`, for example `git checkout -b ama-b/sources`. If it already exists, just `git checkout ama-b/sources`.
5. Now commit. Push the first time with `git push -u origin <name>/sources`, then open the pull request from that branch into `main`.

**Already committed on `main` by mistake?** Nothing is lost. Run `git switch -c <name>/sources` (the new branch keeps your commits), then `git branch -f main origin/main` (puts your local `main` back as it was). Carry on from step 5.

Never push to `main`, never force-push, and never use another person's branch.

## 🎯 Your mission

Circuits need something to push the current around. You write both kinds of source:

- **Voltage source** (a battery): holds a fixed voltage between its two terminals, `V(+) - V(-) = volts`, and lets whatever current is needed flow.
- **Current source**: pushes a fixed current, and lets whatever voltage is needed appear across it.

A voltage source is the tricky one. Its current is **not known in advance**, so the equations get an *extra unknown* for it. That is why it carries a **source index** (0, 1, 2...) which `Circuit` gives it when it is added.

## 📦 Files you own

| File | Purpose |
|---|---|
| `src/VoltageSource.cpp` | `validate`, `stamp`, `current` |
| `src/CurrentSource.cpp` | `validate`, `stamp`, `current` |
| `tests/test_voltage_source.cpp` | new, you create it |
| `tests/test_current_source.cpp` | new, you create it |
| `docs/report-sections/02-voltage-and-current-sources.md` | your 150 to 250 word report section |

Read (do not edit): `src/VoltageSource.h`, `src/CurrentSource.h`, `src/Component.h`, `src/MnaStamper.h`, `src/Solution.h`, `tests/FakeStamper.h`.

## 🔌 What you must provide (exact behaviour)

### VoltageSource (nodeA = `+` terminal, nodeB = `-` terminal)

| Function | Behaviour |
|---|---|
| `validate()` | Throw `SimulationError("<name>: voltage must be a finite number")` if `volts()` is NaN or infinite. **0 V and negative voltages are valid.** |
| `stamp(stamper)` | If `sourceIndex() < 0` throw `SimulationError("<name>: voltage source has no index (add it to a Circuit first)")`. Otherwise call `stamper.stampVoltageSource(nodeA(), nodeB(), sourceIndex(), volts())` exactly once. |
| `current(solution)` | Same index check, then `solution.sourceCurrent(sourceIndex())`. This is the current from `+` through the source to `-`, so it is **negative when the source is supplying power**. |

The inherited `power()` then gives `volts * current`, which is negative when supplying. Example: the 10 V divider source has current -0.033333 A and power -0.33333 W.

### CurrentSource (nodeA = `from`, nodeB = `to`)

| Function | Behaviour |
|---|---|
| `validate()` | Throw `SimulationError("<name>: current must be a finite number")` if `amps()` is NaN or infinite. 0 and negative are valid. |
| `stamp(stamper)` | Call `stamper.stampCurrentSource(nodeA(), nodeB(), amps())` exactly once. |
| `current(solution)` | Simply `amps()`: the current from nodeA through the source to nodeB. |

Example: `I1 0 1 0.002` feeding `R1 1 0 1000` puts 2 V across the resistor. The source's `power()` is `(V(0) - V(1)) * 0.002 = -0.004 W`, negative, so it is supplying.

## ⭐ How good it must be

- Each function is under about 8 lines. Share the "finite number" check logic only if it stays simple (a small helper in an anonymous namespace is fine).
- Messages include the component's name and a clear reason.
- You can explain, without notes: why a voltage source needs an extra equation, what the source index is for, and why a supplying battery has a negative current in our convention.

## 🧪 Tests you must write

Use `FakeStamper` and hand-built `Solution`s. Tests marked ⏳ call `power()` and pass only after Brief 01 is merged. Write them anyway.

**`tests/test_voltage_source.cpp`**

| Test name | What it checks |
|---|---|
| `voltage_source_reports_its_identity` | name, nodes (+ is nodeA), `volts()`, `value()`, `unit()` is `"V"`, `typeName()` is `"VoltageSource"` |
| `voltage_source_is_a_voltage_source` | `isVoltageSource()` true, `sourceIndex()` is -1 until `setSourceIndex(2)` then 2 |
| `voltage_source_stamps_once_with_its_index` | after `setSourceIndex(1)`, one call `(plus, minus, 1, volts)` on the fake |
| `voltage_source_stamp_requires_an_index` | stamping with no index throws `SimulationError` and the fake saw nothing |
| `voltage_source_current_reads_from_solution` | `sourceCurrents = {0.5, -0.25}`, index 1 gives -0.25 |
| `voltage_source_current_requires_an_index` | throws `SimulationError` with no index |
| `voltage_source_accepts_zero_and_negative_volts` | both validate fine |
| `voltage_source_rejects_nan_and_infinity` | `CHECK_THROWS_WITH(..., SimulationError, "must be a finite number")` |
| ⏳ `voltage_source_power_is_negative_when_supplying` | nodes (1, 0), `nodeVoltages = {0, 10}`, `sourceCurrents = {-0.033333}` gives about -0.33333 W |

**`tests/test_current_source.cpp`**

| Test name | What it checks |
|---|---|
| `current_source_reports_its_identity` | name, nodes (from is nodeA), `amps()`, `value()`, `unit()` is `"A"`, `typeName()` is `"CurrentSource"`, `isVoltageSource()` false |
| `current_source_stamps_once` | one call `(from, to, amps)` on the fake |
| `current_source_current_is_its_value` | returns `amps()` whatever the `Solution` holds |
| `current_source_accepts_zero_and_negative_amps` | both validate fine |
| `current_source_rejects_nan_and_infinity` | phrase `must be a finite number` |
| ⏳ `current_source_power_is_negative_when_supplying` | from node 0 to node 1, 0.002 A, `nodeVoltages = {0, 2}` gives -0.004 W |

## ✅ Definition of done

- [ ] `make test` and the `-Werror` version both pass (⏳ tests may wait for Brief 01 to be merged: say so in your PR)
- [ ] No `DCSIM_NOT_IMPLEMENTED()` left in either `.cpp`
- [ ] All tests above exist
- [ ] Report section written: `docs/report-sections/02-voltage-and-current-sources.md` (150 to 250 words)
- [ ] Every commit is on a branch named after me (`<name>/sources`), none on `main`
- [ ] Pull request opened with this list ticked

## 🚫 Do not

- Edit any `.h` file or anyone else's files.
- Assign source indices yourself: `Circuit` does that through `setSourceIndex`.
- Print anything from your code.

---

## 🗣️ For the PM: how to explain this brief to your builder

*(The builder's AI agent can skip this section. It is only for the project manager.)*

**Say it like this (about 30 seconds):**

> "A circuit needs something to push the current. A voltage source is a battery: it holds a fixed 'pressure difference' between its two ends and supplies whatever flow is needed. A current source is the opposite: it forces a fixed flow and lets the pressure be whatever it has to be. The battery is the tricky one. Nobody knows how much current it supplies until the whole circuit is solved, so the equations get one extra unknown for each battery, and each battery carries a number, its index, saying which extra equation is its own."

**Make sure they leave knowing:**

1. Their files are `VoltageSource.cpp`, `CurrentSource.cpp` and two test files.
2. `Circuit` gives out the source index. They never assign it.
3. A battery that is powering the circuit shows a **negative** current. That is on purpose, it is the team's agreed rule.
4. 0 V and negative values are valid. NaN and infinity are not.
5. The tests marked ⏳ need Brief 01 merged first. They should write them anyway.

**Their first hour:** clone, `make test`, let the agent make their named branch, then ask it to explain "why does a battery add an extra equation?" in plain words before coding.

**Questions to ask them, and what a good answer sounds like:**

| Ask | A good answer |
|---|---|
| Why does a voltage source need an extra equation? | Its current is not known in advance, so it is a new unknown, and every unknown needs its own equation: voltage at + minus voltage at − equals the battery voltage. |
| What is the source index for? | A label (0, 1, 2…) saying which extra row and column belong to this battery. `Circuit` assigns it when the battery is added. |
| Why is a supplying battery's current negative? | We measure current going in at + and out at −. A working battery pushes current *out* of +, so it reads negative, and its power is negative too: it is delivering. |
| Is a 0 V source pointless? | No. Put it in a wire and its current is the current in that wire, a built-in ammeter. |

**Red flags in their pull request:** they set the index themselves; `stamp` doesn't complain when the index is missing; no tests for 0 V, negative or NaN; the power tests expect a positive number for a supplying source.
