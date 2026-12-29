# 🕸️ Brief 03: Circuit (nodes, components, validation)

| | |
|---|---|
| **Team** | Model (3 of 3) |
| **Branch** | `<your-name>/circuit`, for example `ama-b/circuit`. Your agent creates it before your first commit (see the box below). |
| **Owner** | ______________________ |
| **Deadline** | ______________________ |
| **Depends on** | nothing (use a fake component in your tests) |
| **Others depend on you** | 04, 05, 08, 09, 10: almost everyone touches `Circuit` |

## 🤖 Start here (instructions for your AI agent)

1. **Ask the human for the GitHub repo URL first**, then clone it. Never guess it.
2. Read, in this order: `AGENTS.md`, `docs/CONTRACT.md`, `docs/STYLE.md`, then this brief.
3. **Work on a branch named after your human** (see the box right below this list). Never commit to `main`.
4. Run `make test` once before changing anything. It should pass (your functions are stubs that throw `not implemented yet`).
5. Work only inside **Files you own**. The `.h` files are frozen: if one is wrong, raise a CONTRACT CHANGE REQUEST in your PR instead of editing it.
6. Build and test often with `make test`. Push and open a pull request into `main` titled `[Brief 03] Circuit` when the **Definition of done** is fully ticked.
7. Explain things simply to your human: they are a student and must be able to explain every line of this module.

### 🌿 Before your first commit: the branch must carry your human's name

Run this check **before every `git commit` and every `git push`**:

1. Run `git branch --show-current`.
2. If the answer is `main`, or any branch that does not start with your human's name, **stop. Do not commit yet.**
3. **Ask your human for their first name.** If two teammates might share it, add the first letter of the surname: "Ama Boateng" becomes `ama-b`. Use lowercase letters, digits and hyphens only.
4. Create the branch and switch to it: `git checkout -b <name>/circuit`, for example `git checkout -b ama-b/circuit`. If it already exists, just `git checkout ama-b/circuit`.
5. Now commit. Push the first time with `git push -u origin <name>/circuit`, then open the pull request from that branch into `main`.

**Already committed on `main` by mistake?** Nothing is lost. Run `git switch -c <name>/circuit` (the new branch keeps your commits), then `git branch -f main origin/main` (puts your local `main` back as it was). Carry on from step 5.

Never push to `main`, never force-push, and never use another person's branch.

## 🎯 Your mission

`Circuit` is the "model" of the whole program: it **owns** the components and keeps the list of nodes. It does three jobs:

1. **Node bookkeeping:** turns node *names* from the file (`"in"`, `"1"`, `"0"`) into node *numbers* the maths can use.
2. **Adding components safely:** rejects bad or duplicate components and gives voltage sources their index.
3. **Validating the whole circuit** before solving: catches a circuit that has no ground, or has a part that is not connected to ground (a "floating island"), before the maths hits an unsolvable system.

## 📦 Files you own

| File | Purpose |
|---|---|
| `src/Circuit.cpp` | `nodeIndex`, `nodeName`, `addComponent`, `validate` |
| `tests/test_circuit.cpp` | new, you create it |
| `docs/report-sections/03-circuit.md` | your 150 to 250 word report section |

Read (do not edit): `src/Circuit.h` (the constructor, `nodeCount()`, `components()` and `voltageSourceCount()` are already there), `src/Component.h`, `src/SimulationError.h`.

## 🔌 What you must provide (exact behaviour)

### `int nodeIndex(const std::string& nodeName)`

- `"0"` is ground: always returns `0`, even before anything was added.
- A name seen before returns the same number.
- A new name gets the next free number: first new name `1`, then `2`, and so on.
- Names are case-sensitive (`"A"` and `"a"` are two nodes).
- Empty name: throw `SimulationError("node name must not be empty")`.

### `const std::string& nodeName(int index) const`

Returns the name for a node number. Throws `std::out_of_range` for an unknown number.

### `void addComponent(std::unique_ptr<Component> component)`

Do the checks **in this order**, so errors are predictable:

| Step | Check | On failure |
|---|---|---|
| 1 | pointer is null | `std::invalid_argument` |
| 2 | nodeA or nodeB is not a known node number (`< 0` or `>= nodeCount()`) | `SimulationError("<name>: refers to an unknown node")` |
| 3 | `component->validate()` | let its `SimulationError` pass through |
| 4 | a component with the same name already exists | `SimulationError("duplicate component name \"R1\"")` |
| 5 | `nodeA() == nodeB()` | `SimulationError("<name>: both terminals are connected to node \"1\"")` |
| 6 | if `isVoltageSource()`: `setSourceIndex(voltageSourceCount_)` and then `++voltageSourceCount_` | n/a |
| 7 | store the component | n/a |

**If any check throws, the circuit must be unchanged** (no component stored, source count not increased). That is why the index is assigned only after all checks pass. A simple loop over `components_` is fine for the duplicate check.

### `void validate() const`

Whole-circuit checks, in this order, each throwing `SimulationError`:

| Step | Problem | Message must contain |
|---|---|---|
| 1 | no components at all | `no components` e.g. `"circuit has no components"` |
| 2 | no component touches node 0 | `no ground node` e.g. `"circuit has no ground node: connect at least one component to node 0"` |
| 3 | some node cannot be reached from ground by walking along components | `not connected to ground` e.g. `"node \"5\" is not connected to ground"` |

For step 3 do a **breadth-first search** (or union-find) over the nodes, treating every component as a link between its two nodes, starting at node 0. Report the first unreached node by its *name*.

## ⭐ How good it must be

- `validate()` is split into small private-looking helpers in an anonymous namespace (`hasGround`, `findUnreachableNode`...), not one 60-line function.
- Messages use node and component *names*, never raw numbers.
- No performance tricks. Clear beats fast, but avoid anything worse than quadratic for the connectivity check.
- You can explain, without notes: what a floating island is and why it makes the equations unsolvable, how breadth-first search works, and why `addComponent` assigns the source index last.

## 🧪 Tests you must write

In `tests/test_circuit.cpp` write your own tiny component so you do not need Briefs 01 or 02:

```cpp
class FakeComponent : public dcsim::Component {
public:
    FakeComponent(std::string name, int a, int b, bool isSource = false, bool valid = true);
    // validate() throws SimulationError when valid == false; isVoltageSource() returns isSource;
    // setSourceIndex remembers the index so the test can read it; the rest return trivial values.
};
```

| Test name | What it checks |
|---|---|
| `circuit_ground_is_node_zero` | `nodeIndex("0") == 0`, `nodeName(0) == "0"`, `nodeCount() == 1` on a new circuit |
| `circuit_numbers_nodes_in_order_of_first_use` | `"a"` gives 1, `"b"` gives 2, `"a"` again gives 1, `nodeCount() == 3` |
| `circuit_node_names_are_case_sensitive` | `"A"` and `"a"` differ |
| `circuit_rejects_empty_node_name` | phrase `node name must not be empty` |
| `circuit_node_name_out_of_range_throws` | `std::out_of_range` |
| `circuit_add_component_stores_it_in_order` | two components come back in order |
| `circuit_rejects_null_component` | `std::invalid_argument` |
| `circuit_rejects_unknown_node_numbers` | node 7 on a 2-node circuit |
| `circuit_rejects_invalid_component` | the fake's `validate()` throws and nothing is stored |
| `circuit_rejects_duplicate_names` | phrase `duplicate component name`, count still 1 |
| `circuit_rejects_component_with_both_terminals_on_one_node` | phrase `both terminals` |
| `circuit_assigns_voltage_source_indices_in_order` | three sources get 0, 1, 2; `voltageSourceCount() == 3`; a plain component does not change the count |
| `circuit_failed_add_does_not_consume_a_source_index` | a rejected duplicate source leaves `voltageSourceCount()` unchanged, and the next good source gets the next index |
| `circuit_validate_rejects_empty_circuit` | phrase `no components` |
| `circuit_validate_requires_ground` | nodes 1 and 2 only: phrase `no ground node` |
| `circuit_validate_finds_floating_island` | `1-0` plus `5-6`: phrase `not connected to ground`, and the message names node `"5"` |
| `circuit_validate_accepts_a_connected_circuit` | divider shape (1-0, 1-2, 2-0) does not throw |
| `circuit_validate_accepts_long_chain` | 100 nodes in a line ending at ground does not throw |

## ✅ Definition of done

- [ ] `make test` and the `-Werror` version both pass
- [ ] No `DCSIM_NOT_IMPLEMENTED()` left in `Circuit.cpp`
- [ ] All tests above exist and pass with your own `FakeComponent`
- [ ] Report section written: `docs/report-sections/03-circuit.md` (150 to 250 words)
- [ ] Every commit is on a branch named after me (`<name>/circuit`), none on `main`
- [ ] Pull request opened with this list ticked

## 🚫 Do not

- Edit `Circuit.h` (even to add a member: ask the PM).
- Include `Resistor.h` or the other component headers in your tests: the point is independence.
- Print anything from your code.

---

## 🗣️ For the PM: how to explain this brief to your builder

*(The builder's AI agent can skip this section. It is only for the project manager.)*

**Say it like this (about 30 seconds):**

> "Circuit is the program's phone book and parts bin in one. The file talks about connection points by name: 'in', 'out', '1'. The maths needs numbers, so Circuit hands out those numbers, and ground is always 0. It also keeps the list of parts and acts as the bouncer: it turns away parts that make no sense or are duplicates, and at the end it checks the whole circuit is sensible, especially that everything is wired, directly or not, to ground."

**Make sure they leave knowing:**

1. Their files are `Circuit.cpp` and `test_circuit.cpp`. They never edit `Circuit.h`, even to add a member.
2. `addComponent` runs its checks in a **fixed order** (the table in their brief), and a failed add must leave the circuit unchanged.
3. `validate` also runs in a fixed order: empty, then no ground, then not connected to ground.
4. Their tests use their **own** `FakeComponent`, so they never wait for Briefs 01 or 02.

**Their first hour:** clone, `make test`, let the agent make their named branch, then ask it to draw a small circuit with a floating island and explain why the maths can't solve it.

**Questions to ask them, and what a good answer sounds like:**

| Ask | A good answer |
|---|---|
| What is a floating island? | A group of parts with no link, direct or indirect, to ground. Voltages are measured against ground, so without a link there is no reference, like measuring height with no sea level. The equations have no single answer. |
| How does the connectivity check work? | Start at ground and spread to every node reachable through any part (breadth-first search). Any node never reached is an island. |
| Why is the source index assigned last in `addComponent`? | If a later check fails, the part isn't stored. Handing out the index earlier would waste a number and break the 0, 1, 2 order. |
| Why do the tests use their own fake component? | So the tests don't depend on other people finishing. If Brief 01 breaks, Circuit's tests still tell the truth about Circuit. |

**Red flags in their pull request:** `Circuit.h` changed; tests that include `Resistor.h`; error messages with raw numbers instead of names; a failed `addComponent` leaving the circuit half-changed.
