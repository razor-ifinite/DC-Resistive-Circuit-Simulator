# 📥 Brief 04: Netlist parser

| | |
|---|---|
| **Team** | Input/Output (1 of 2) |
| **Branch** | `<your-name>/parser`, for example `ama-b/parser`. Your agent creates it before your first commit (see the box below). |
| **Owner** | ______________________ |
| **Deadline** | ______________________ |
| **Depends on** | Briefs 01, 02, 03 (real `Resistor`, sources and `Circuit`) for your *tests*. You can write the parser itself straight away. |
| **Others depend on you** | 09, 10 |

## 🤖 Start here (instructions for your AI agent)

1. **Ask the human for the GitHub repo URL first**, then clone it. Never guess it.
2. Read, in this order: `AGENTS.md`, `docs/CONTRACT.md`, `docs/STYLE.md`, **`docs/NETLIST_FORMAT.md`**, then this brief.
3. **Work on a branch named after your human** (see the box right below this list). Never commit to `main`.
4. Run `make test` once before changing anything. It should pass (your functions are stubs that throw `not implemented yet`).
5. Work only inside **Files you own**. The `.h` files are frozen: if one is wrong, raise a CONTRACT CHANGE REQUEST in your PR instead of editing it.
6. Build and test often with `make test`. Push and open a pull request into `main` titled `[Brief 04] Netlist parser` when the **Definition of done** is fully ticked.
7. Explain things simply to your human: they are a student and must be able to explain every line of this module.

### 🌿 Before your first commit: the branch must carry your human's name

Run this check **before every `git commit` and every `git push`**:

1. Run `git branch --show-current`.
2. If the answer is `main`, or any branch that does not start with your human's name, **stop. Do not commit yet.**
3. **Ask your human for their first name.** If two teammates might share it, add the first letter of the surname: "Ama Boateng" becomes `ama-b`. Use lowercase letters, digits and hyphens only.
4. Create the branch and switch to it: `git checkout -b <name>/parser`, for example `git checkout -b ama-b/parser`. If it already exists, just `git checkout ama-b/parser`.
5. Now commit. Push the first time with `git push -u origin <name>/parser`, then open the pull request from that branch into `main`.

**Already committed on `main` by mistake?** Nothing is lost. Run `git switch -c <name>/parser` (the new branch keeps your commits), then `git branch -f main origin/main` (puts your local `main` back as it was). Carry on from step 5.

Never push to `main`, never force-push, and never use another person's branch.

## 🎯 Your mission

Turn a text file like

```
V1 1 0 10
R1 1 2 100
R2 2 0 200
```

into a `Circuit` full of `Resistor`, `VoltageSource` and `CurrentSource` objects, and give **clear, line-numbered error messages** when the file is wrong. Users will type these files by hand, so friendly errors matter as much as the happy path.

## 📦 Files you own

| File | Purpose |
|---|---|
| `src/NetlistParser.cpp` | `parseFile`, `parseStream`, `parseString` |
| `tests/test_parser.cpp` | new, you create it |
| `docs/report-sections/04-netlist-parser.md` | your 150 to 250 word report section |

Read (do not edit): `src/NetlistParser.h`, `src/Circuit.h`, `src/Resistor.h`, `src/VoltageSource.h`, `src/CurrentSource.h`, `src/SimulationError.h`, `docs/NETLIST_FORMAT.md`.

## 🔌 What you must provide (exact behaviour)

### The three entry points

| Function | Behaviour |
|---|---|
| `parseFile(path)` | Open the file. If it cannot be opened throw `SimulationError("cannot open file '<path>'")`. Otherwise `parseStream`. |
| `parseStream(input)` | The real work, below. |
| `parseString(text)` | Put the text in a `std::istringstream` and call `parseStream`. |

### What `parseStream` does with each line

Do these steps **in this order** for every line (line numbers start at 1 and count blank and comment lines):

| Step | Action | On failure: `ParseError(line, ...)` message must contain |
|---|---|---|
| 1 | Cut off everything from the first `#`. | n/a |
| 2 | Split into fields on whitespace (spaces, tabs; a trailing `\r` from Windows files must not matter). | n/a |
| 3 | No fields left? Skip the line. | n/a |
| 4 | Exactly 4 fields? | `expected 4 fields` e.g. `"expected 4 fields (name node node value) but found 3"` |
| 5 | Name is a letter followed by letters, digits or `_`? | `invalid component name` |
| 6 | First letter (either case) is `R`, `V` or `I`? | `unknown component type` e.g. `"unknown component type 'X' (expected R, V or I)"` |
| 7 | Value is a finite decimal number (see below)? | `invalid value` e.g. `"invalid value 'ten' for V1"` |
| 8 | Get node numbers with `circuit.nodeIndex(...)`, build the component with `std::make_unique`, call `circuit.addComponent(...)`. | n/a |

**Value rule:** accept only plain decimals with an optional exponent: `100`, `4.7`, `1e3`, `-2.5e-3`, `+5`. Reject everything else, including `nan`, `inf`, `0x10`, `10k`, `1,5`. A simple approach: check the token only contains digits and `+ - . e E`, then use `std::strtod` and make sure the *whole* token was consumed and the result is finite.

**Step 8 error re-wrapping:** `addComponent` and the components' `validate()` throw plain `SimulationError` (for example `R1: resistance must be greater than zero`, `duplicate component name "R1"`). Catch it and re-throw as `ParseError(lineNumber, e.what())` so the user sees `line 3: duplicate component name "R1"`. Do not wrap a `ParseError` twice.

### Things the parser must **not** do

- Call `circuit.validate()`. Whole-circuit problems are found later by the `Simulator`. (An empty file parses fine into an empty circuit.)
- Print anything.
- Create the component before the checks in steps 4 to 7 pass.

## ⭐ How good it must be

- **No giant function.** Split into small helpers in an anonymous namespace: `stripComment`, `splitFields`, `isValidName`, `parseValue`, `makeComponent`. `parseStream` reads like a recipe.
- Every error message contains the offending text in quotes and the line number (the `ParseError` class adds the line number for you).
- It must survive nasty input without crashing: an empty file, a file with only comments, a line of 10,000 characters, binary junk, a final line with no newline.
- You can explain, without notes: why parsing is split into small steps, what `std::strtod` does with the end pointer, and why we use `std::unique_ptr` and `std::make_unique`.

## 🧪 Tests you must write

Use `NetlistParser::parseString` for almost all of them. (Until Briefs 01 to 03 are merged, write the tests and run them against a local copy of their stubs filled in, or tell the PM they are waiting.)

| Test name | What it checks |
|---|---|
| `parser_reads_the_voltage_divider` | 3 components, names, types, values, node names via `circuit.nodeName(c->nodeA())` |
| `parser_assigns_nodes_in_order_of_appearance` | `"1"` gets 1, `"2"` gets 2, `"0"` stays 0 |
| `parser_reads_all_three_component_types` | `typeName()` of each |
| `parser_ignores_comments_and_blank_lines` | whole-line and trailing `#` comments |
| `parser_accepts_tabs_and_extra_spaces` | `"R1\t1   2\t\t100"` |
| `parser_accepts_windows_line_endings` | text with `\r\n` |
| `parser_accepts_missing_final_newline` | last line has no `\n` |
| `parser_type_letter_is_case_insensitive` | `r1`, `v1`, `i1` |
| `parser_reads_scientific_notation` | `1e3`, `-2.5e-3`, `+5` |
| `parser_empty_text_gives_empty_circuit` | no components, no throw |
| `parser_rejects_wrong_field_count` | 3 fields and 5 fields: phrase `expected 4 fields` |
| `parser_rejects_bad_component_name` | `1R`, `R-1`: phrase `invalid component name` |
| `parser_rejects_unknown_component_type` | `X1`: phrase `unknown component type` |
| `parser_rejects_bad_values` | `ten`, `10k`, `nan`, `inf`, `0x10`, `1e`: phrase `invalid value` |
| `parser_rejects_zero_and_negative_resistance` | phrase `must be greater than zero`, as a `ParseError` |
| `parser_rejects_duplicate_names` | phrase `duplicate component name`, as a `ParseError` |
| `parser_rejects_component_on_a_single_node` | `R1 1 1 100`: phrase `both terminals` |
| `parser_errors_carry_the_right_line_number` | error on line 4 after two comments and a blank line: `lineNumber() == 4` and message starts with `line 4:` |
| `parser_file_not_found` | `parseFile("no/such/file.net")` throws `SimulationError` with `cannot open file` |
| `parser_reads_the_example_file` | `parseFile("examples/01-voltage-divider.net")` gives 3 components (tests run from the repo root) |

## ✅ Definition of done

- [ ] `make test` and the `-Werror` version both pass
- [ ] No `DCSIM_NOT_IMPLEMENTED()` left in `NetlistParser.cpp`
- [ ] All tests above exist (say in your PR if some wait for Briefs 01 to 03 to be merged)
- [ ] Every error phrase in the contract's table for the parser is covered by a test
- [ ] Report section written: `docs/report-sections/04-netlist-parser.md` (150 to 250 words)
- [ ] Every commit is on a branch named after me (`<name>/parser`), none on `main`
- [ ] Pull request opened with this list ticked

## 🚫 Do not

- Edit `NETLIST_FORMAT.md` or any header. If the format needs a change, raise a CONTRACT CHANGE REQUEST.
- Add support for suffixes like `10k` (that is an optional stretch goal the PM schedules later).
- Use `std::stod`/`std::stoi` without handling their exceptions: prefer `std::strtod`.

---

## 🗣️ For the PM: how to explain this brief to your builder

*(The builder's AI agent can skip this section. It is only for the project manager.)*

**Say it like this (about 30 seconds):**

> "The parser is a strict receptionist reading a form, line by line. Every line must give a name, two connection points and a value. If anything is off it says exactly which line and why, like 'line 3: expected 4 fields', instead of crashing. It never does maths and never prints anything. It only turns text into a Circuit."

**Make sure they leave knowing:**

1. Their files are `NetlistParser.cpp` and `test_parser.cpp`, and they must read `docs/NETLIST_FORMAT.md` first.
2. Each line is checked in a **fixed order** (the 8-step table in their brief) and each failure has its own message phrase.
3. The parser must **not** call `validate()`. Whole-circuit checks come later.
4. They can write the parser straight away, but their tests need Briefs 01 to 03 merged.
5. Values like `10k` are **rejected** on purpose for now.

**Their first hour:** clone, `make test`, let the agent make their named branch, then open `docs/NETLIST_FORMAT.md` together and try three example lines by hand: which are valid and why?

**Questions to ask them, and what a good answer sounds like:**

| Ask | A good answer |
|---|---|
| Why is parsing split into many small steps? | Each step has one job and one error message, so errors are precise and each helper is easy to test. |
| What does `strtod`'s end pointer tell you? | Where it stopped reading. If it did not reach the end of the word, there is junk left, like the `k` in `10k`, so the value is invalid. |
| Why `unique_ptr` and `make_unique`? | The circuit takes ownership of each part, and the memory is freed automatically. No manual `delete`. |
| Why doesn't the parser check for a ground node? | It only sees one line at a time. "Is there a ground?" is a whole-circuit question, so `Circuit::validate` answers it later. |

**Red flags in their pull request:** it calls `validate()`; it prints anything; it accepts `10k`; no test checks the line number; one giant 100-line function; it crashes on an empty file or a Windows (CRLF) file.
