# 🧱 Brief 01: Component base class and Resistor

| | |
|---|---|
| **Team** | Model (1 of 3) |
| **Branch** | `<your-name>/component-resistor`, for example `ama-b/component-resistor`. Your agent creates it before your first commit (see the box below). |
| **Owner** | ______________________ |
| **Deadline** | ______________________ |
| **Depends on** | nothing |
| **Others depend on you** | 02, 03, 05, 08, 09. Everyone's `power()` comes from your base class, so **the PM merges this brief first**. |

## 🤖 Start here (instructions for your AI agent)

1. **Ask the human for the GitHub repo URL first**, then clone it. Never guess it.
2. Read, in this order: `AGENTS.md`, `docs/CONTRACT.md`, `docs/STYLE.md`, then this brief.
3. **Work on a branch named after your human** (see the box right below this list). Never commit to `main`.
4. Run `make test` once before changing anything. It should pass (your functions are stubs that throw `not implemented yet`).
5. Work only inside **Files you own**. The `.h` files are frozen: if one is wrong, raise a CONTRACT CHANGE REQUEST in your PR instead of editing it.
6. Build and test often with `make test`. Push and open a pull request into `main` titled `[Brief 01] Component and Resistor` when the **Definition of done** is fully ticked.
7. Explain things simply to your human: they are a student and must be able to explain every line of this module.

### 🌿 Before your first commit: the branch must carry your human's name

Run this check **before every `git commit` and every `git push`**:

1. Run `git branch --show-current`.
2. If the answer is `main`, or any branch that does not start with your human's name, **stop. Do not commit yet.**
3. **Ask your human for their first name.** If two teammates might share it, add the first letter of the surname: "Ama Boateng" becomes `ama-b`. Use lowercase letters, digits and hyphens only.
4. Create the branch and switch to it: `git checkout -b <name>/component-resistor`, for example `git checkout -b ama-b/component-resistor`. If it already exists, just `git checkout ama-b/component-resistor`.
5. Now commit. Push the first time with `git push -u origin <name>/component-resistor`, then open the pull request from that branch into `main`.

**Already committed on `main` by mistake?** Nothing is lost. Run `git switch -c <name>/component-resistor` (the new branch keeps your commits), then `git branch -f main origin/main` (puts your local `main` back as it was). Carry on from step 5.

Never push to `main`, never force-push, and never use another person's branch.

## 🎯 Your mission

Every part of a circuit (resistor, battery, current source) is a **Component**. You write:

1. the one piece of behaviour that **all** components share: how much power they absorb, and
2. the most common component, the **resistor**.

A resistor obeys **Ohm's law**: the current through it is the voltage across it divided by its resistance, `I = (Va - Vb) / R`. Inside the equations the simulator solves, a resistor appears as a *conductance* `g = 1 / R` (the opposite of resistance: a big `g` means current flows easily).

## 📦 Files you own

| File | Purpose |
|---|---|
| `src/Component.cpp` | `Component::power` (default) |
| `src/Resistor.cpp` | `Resistor::validate`, `stamp`, `current` |
| `tests/test_component.cpp` | new, you create it |
| `tests/test_resistor.cpp` | new, you create it |
| `docs/report-sections/01-component-and-resistor.md` | your 150 to 250 word report section |

Read (do not edit): `src/Component.h`, `src/Resistor.h`, `src/MnaStamper.h`, `src/Solution.h`, `src/SimulationError.h`, `tests/FakeStamper.h`.

## 🔌 What you must provide (exact behaviour)

### `double Component::power(const Solution& solution) const`

Power **absorbed** by the component, in watts:

```
power = (V(nodeA) - V(nodeB)) * current(solution)
```

Use `solution.voltageAcross(nodeA(), nodeB())`. Positive means the component uses power (a resistor). Negative means it delivers power (a battery that is powering the circuit). The other builders rely on this exact sign.

### `void Resistor::validate() const`

Throw `SimulationError` when `ohms()` is **zero, negative, NaN or infinite**. The message is `"<name>: resistance must be greater than zero"` (for example `R1: resistance must be greater than zero`). It must contain `must be greater than zero`. Use `std::isfinite`.

### `void Resistor::stamp(MnaStamper& stamper) const`

1. Call `validate()` first, so you can never divide by zero.
2. Call `stamper.stampConductance(nodeA(), nodeB(), 1.0 / ohms())` **exactly once**.

### `double Resistor::current(const Solution& solution) const`

```
current = (V(nodeA) - V(nodeB)) / ohms
```

Positive when the current flows from nodeA to nodeB (see the sign conventions in `docs/CONTRACT.md` section 3).

## ⭐ How good it must be

- Each function is short (under about 10 lines) and has one job.
- No duplicated logic and no magic numbers.
- The class is already `const`-correct in the header. Keep it that way.
- Error messages are specific: they contain the component's name and the reason.
- You can explain, without notes: what a conductance is, why the stamp subtracts from the off-diagonal entries (ask your agent to draw the 2 by 2 picture), and why `power()` is `virtual` in the base class.

## 🧪 Tests you must write

Use `FakeStamper` so your tests need nobody else's code. Build `Solution` objects by hand: `Solution s; s.nodeVoltages = {0.0, 10.0, 6.6667};`.

**`tests/test_resistor.cpp`**

| Test name | What it checks |
|---|---|
| `resistor_reports_its_identity` | `name()`, `nodeA()`, `nodeB()`, `ohms()`, `value()`, `unit()` is `"ohm"`, `typeName()` is `"Resistor"`, `isVoltageSource()` is false |
| `resistor_stamps_one_conductance` | 100 ohm between nodes 1 and 2 gives exactly one `stampConductance(1, 2, 0.01)` and nothing else on the fake |
| `resistor_to_ground_stamps_with_node_zero` | 200 ohm between 2 and 0 gives `(2, 0, 0.005)` |
| `resistor_current_follows_ohms_law` | 100 ohm, V(1) = 10, V(2) = 6.6667 gives about 0.033333 A |
| `resistor_current_is_negative_when_flow_is_b_to_a` | swap the node voltages and the sign flips |
| `resistor_power_is_i_squared_r` | same case: power about 0.11111 W (via the inherited `power`) |
| `resistor_rejects_zero_ohms` | `CHECK_THROWS_WITH(..., SimulationError, "must be greater than zero")` |
| `resistor_rejects_negative_ohms` | same phrase |
| `resistor_rejects_nan_and_infinity` | `std::nan("")` and `std::numeric_limits<double>::infinity()` |
| `resistor_stamp_refuses_invalid_value` | `stamp` on a 0 ohm resistor throws and the fake saw no calls |

**`tests/test_component.cpp`**: write a tiny test double inside the file:

```cpp
class FixedCurrentComponent : public dcsim::Component { /* current() returns a number you choose */ };
```

| Test name | What it checks |
|---|---|
| `component_power_is_voltage_times_current` | V(1) = 5, V(2) = 2, current 0.5 A gives 1.5 W |
| `component_power_is_negative_when_delivering` | current flowing from the low-voltage node to the high-voltage node gives negative power |
| `component_is_not_a_voltage_source_by_default` | `isVoltageSource()` false and `setSourceIndex(3)` does nothing |

## ✅ Definition of done

- [ ] `make test` and `make test CXXFLAGS="-std=c++17 -Wall -Wextra -Wpedantic -Werror -O2"` both pass
- [ ] No `DCSIM_NOT_IMPLEMENTED()` left in `Component.cpp` or `Resistor.cpp`
- [ ] All tests above exist and pass, using `FakeStamper` and hand-built `Solution`s
- [ ] Messages contain the phrase from the contract
- [ ] Report section written: `docs/report-sections/01-component-and-resistor.md` (150 to 250 words: what your module does, one design decision, one thing you learned)
- [ ] Every commit is on a branch named after me (`<name>/component-resistor`), none on `main`
- [ ] Pull request opened with this list ticked

## 🚫 Do not

- Edit any `.h` file, `Makefile`, or another builder's files.
- Print anything (`std::cout`) from your code.
- Copy expected numbers out of your own program's output. Calculate them by hand.

---

## 🗣️ For the PM: how to explain this brief to your builder

*(The builder's AI agent can skip this section. It is only for the project manager.)*

**Say it like this (about 30 seconds):**

> "Every part in a circuit, whether it's a resistor, a battery or anything else, answers the same few questions: what's your name, which two points are you connected to, how much current goes through you, how much power do you use. Your job is the shared part, the power, and the first real part, the resistor. Think of a resistor as a narrow pipe: the narrower it is, the less water flows for the same pressure. That is all Ohm's law says: current = voltage difference ÷ resistance. Your branch also merges first, so the others are waiting on you, please aim to finish early."

**Make sure they leave knowing:**

1. Their files are `Component.cpp`, `Resistor.cpp` and two test files. Nothing else.
2. Four functions to finish: `Component::power`, and `validate`, `stamp`, `current` for the resistor.
3. They test alone with `FakeStamper`. They do not need anyone else's code.
4. They never edit a `.h` file. If one looks wrong, they tell you.

**Their first hour:** clone the repo, run `make test`, give the brief to the agent, let the agent make their named branch, and ask it to explain Ohm's law and "conductance" in plain words *before* any code is written.

**Questions to ask them, and what a good answer sounds like:**

| Ask | A good answer |
|---|---|
| What is a conductance? | The opposite of resistance, 1 ÷ R. A big conductance means current flows easily. The equations use it because it adds up neatly. |
| Why does `power()` live in the base class? | Every part's power is voltage across it × current through it, so one shared version works for all. A part could still override it. |
| What does negative power mean? | The part is *giving* energy to the circuit, like a battery powering it, instead of using it. |
| What if the resistance is 0? | `validate()` rejects it with a clear message, so we never divide by zero. |

**Red flags in their pull request:** a `.h` file changed; the sign of power flipped; tests that don't use `FakeStamper`; `DCSIM_NOT_IMPLEMENTED` still in the files; expected numbers copied from the program's own output.
