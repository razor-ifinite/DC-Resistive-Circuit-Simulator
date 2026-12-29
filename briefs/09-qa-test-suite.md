# ✅ Brief 09: QA and the integration test suite

| | |
|---|---|
| **Team** | QA and Docs (1 of 2) |
| **Branch** | `<your-name>/qa-suite`, for example `ama-b/qa-suite`. Your agent creates it before your first commit (see the box below). |
| **Owner** | ______________________ |
| **Deadline** | ______________________ |
| **Depends on** | Nothing to *write* the circuits and expected answers (you can start on day one). Everything must be merged to *run* the tests. |
| **Others depend on you** | Everyone: you are how the team knows the whole thing works. |

## 🤖 Start here (instructions for your AI agent)

1. **Ask the human for the GitHub repo URL first**, then clone it. Never guess it.
2. Read, in this order: `AGENTS.md`, `docs/CONTRACT.md`, `docs/STYLE.md`, **`docs/NETLIST_FORMAT.md`**, then this brief.
3. **Work on a branch named after your human** (see the box right below this list). Never commit to `main`.
4. Run `make test` once before changing anything. It should pass.
5. Work only inside **Files you own**. The `.h` files are frozen: if one is wrong, raise a CONTRACT CHANGE REQUEST in your PR instead of editing it.
6. Build and test often with `make test`. Push and open a pull request into `main` titled `[Brief 09] QA suite` when the **Definition of done** is fully ticked. Because you depend on everyone, expect to open it in two stages: data first, then the passing tests once the other briefs are merged.
7. Explain things simply to your human: they are a student and must be able to explain every line of this module.

### 🌿 Before your first commit: the branch must carry your human's name

Run this check **before every `git commit` and every `git push`**:

1. Run `git branch --show-current`.
2. If the answer is `main`, or any branch that does not start with your human's name, **stop. Do not commit yet.**
3. **Ask your human for their first name.** If two teammates might share it, add the first letter of the surname: "Ama Boateng" becomes `ama-b`. Use lowercase letters, digits and hyphens only.
4. Create the branch and switch to it: `git checkout -b <name>/qa-suite`, for example `git checkout -b ama-b/qa-suite`. If it already exists, just `git checkout ama-b/qa-suite`.
5. Now commit. Push the first time with `git push -u origin <name>/qa-suite`, then open the pull request from that branch into `main`.

**Already committed on `main` by mistake?** Nothing is lost. Run `git switch -c <name>/qa-suite` (the new branch keeps your commits), then `git branch -f main origin/main` (puts your local `main` back as it was). Carry on from step 5.

Never push to `main`, never force-push, and never use another person's branch.

## 🎯 Your mission

Everyone else tests their own piece in isolation. **You test that the pieces work together**, using real circuits whose answers were worked out *independently* of our code. You are the team's safety net, and also the person who finds the bugs that nobody else can see.

You have three deliverables:

1. a library of **test circuits** (`.net` files) with **known-good answers**,
2. a C++ **integration test** that runs each circuit through the real pipeline and compares,
3. a **command-line test script** that runs the finished `dcsim` program on all the files and checks exit codes and messages.

## 📦 Files you own

| File | Purpose |
|---|---|
| `tests/circuits/*.net` | the good circuits (list below) |
| `tests/circuits/errors/*.net` | the bad circuits (list below) |
| `tests/test_integration.cpp` | C++ tests that parse, simulate and compare |
| `tests/run_cli_tests.sh` | shell script that runs `build/dcsim` on every file |
| `tests/circuits/README.md` | one line per circuit: what it shows and where the answer came from |
| `docs/report-sections/09-qa-test-suite.md` | your 150 to 250 word report section |

Brief 10 adds a `make cli-test` target that calls your script. Agree the script's name and behaviour with them (it must exit non-zero on any failure).

## 🔌 The good circuits and their answers

**These answers were computed with an independent solver (NumPy), not with our code.** Currents flow from nodeA through the component to nodeB; power is absorbed power (negative = supplying). Compare with a **relative tolerance of 1e-5** (`CHECK_NEAR(actual, expected, 1e-5 * std::fabs(expected) + 1e-12)`).

> ⚠️ **Never create expected values by running our own program and copying the output.** That proves nothing. Use hand calculation, an online simulator such as Falstad, LTspice, or an independent script. Write down in `tests/circuits/README.md` which one you used.

| File | Netlist | Node voltages | Component currents (A) and power (W) |
|---|---|---|---|
| `01-divider.net` | `V1 1 0 10`, `R1 1 2 100`, `R2 2 0 200` | V1=10, V2=6.66667 | V1: -0.0333333, -0.333333. R1: 0.0333333, 0.111111. R2: 0.0333333, 0.222222 |
| `02-series.net` | `V1 1 0 12`, `R1 1 2 100`, `R2 2 3 200`, `R3 3 0 300` | 12, 10, 6 | V1: -0.02, -0.24. R1: 0.02, 0.04. R2: 0.02, 0.08. R3: 0.02, 0.12 |
| `03-parallel.net` | `V1 1 0 12`, `R1 1 0 100`, `R2 1 0 200` | V1=12 | V1: -0.18, -2.16. R1: 0.12, 1.44. R2: 0.06, 0.72 |
| `04-current-source.net` | `I1 0 1 0.002`, `R1 1 0 1000` | V1=2 | I1: 0.002, -0.004. R1: 0.002, 0.004 |
| `05-bridge-balanced.net` | `V1 1 0 10`, `R1 1 2 100`, `R2 2 0 100`, `R3 1 3 100`, `R4 3 0 100`, `R5 2 3 500` | 10, 5, 5 | V1: -0.1, -1. R1..R4: 0.05, 0.25 each. **R5: 0, 0** (no bridge current) |
| `06-bridge-unbalanced.net` | `V1 1 0 10`, `R1 1 2 100`, `R2 2 0 200`, `R3 1 3 300`, `R4 3 0 100`, `R5 2 3 500` | 10, 6.23377, 2.98701 | V1: -0.061039, -0.61039. R1: 0.0376623, 0.141845. R2: 0.0311688, 0.194299. R3: 0.0233766, 0.16394. R4: 0.0298701, 0.0892225. R5: 0.00649351, 0.0210828 |
| `07-two-sources.net` | `V1 1 0 10`, `V2 3 0 5`, `R1 1 2 100`, `R2 2 3 200`, `R3 2 0 300` | V1=10, V3=5, V2=6.81818 | V1: -0.0318182, -0.318182. V2: 0.00909091, 0.0454545. R1: 0.0318182, 0.10124. R2: 0.00909091, 0.0165289. R3: 0.0227273, 0.154959 |
| `08-ladder.net` | `V1 1 0 24`, `R1 1 2 10`, `R2 2 0 40`, `R3 2 3 20`, `R4 3 0 30`, `R5 3 4 10`, `R6 4 0 60`, `R7 4 5 5`, `R8 5 0 15`, `R9 5 6 25`, `R10 6 0 50` | 24, 15.4712, 6.14917, 3.53788, 2.52705, 1.6847 | V1: -0.852881, -20.4691. R1: 0.852881, 7.27406. R2: 0.38678, 5.98394. R3: 0.466101, 4.34501. R4: 0.204972, 1.26041. R5: 0.261129, 0.681883. R6: 0.0589646, 0.20861. R7: 0.202164, 0.204352. R8: 0.16847, 0.425734. R9: 0.0336941, 0.0283822. R10: 0.0336941, 0.0567645 |
| `09-mixed-sources.net` | `V1 1 0 9`, `R1 1 2 300`, `R2 2 0 600`, `I1 0 2 0.005` | V1=9, V2=7 | V1: -0.00666667, -0.06. R1: 0.00666667, 0.0133333. R2: 0.0116667, 0.0816667. I1: 0.005, -0.035 |
| `10-zero-volt-ammeter.net` | `V1 1 0 10`, `V2 1 2 0`, `R1 2 0 100` | V1=10, V2=10 | V1: -0.1, -1. V2: 0.1, 0. R1: 0.1, 1 |

Add comments at the top of each file (what it shows) and write it in the format from `docs/NETLIST_FORMAT.md`. Also add two files that test the *format*: `11-format-stress.net` (comments, blank lines, tabs, `r1`/`v1` lower case, scientific notation `1e2`, CRLF line endings) with the same circuit as `01-divider.net`, so it must give the same answers.

## 🔌 The bad circuits (`tests/circuits/errors/`)

Each file starts with the line `# expect: <phrase>` naming the text the error message must contain. The CLI must exit with code **1** and print the message after `error: ` on stderr. (These were all verified against a reference build.)

| File | Content | Phrase |
|---|---|---|
| `empty.net` | only a comment | `no components` |
| `no-ground.net` | `V1 1 2 10`, `R1 1 2 100` | `no ground node` |
| `floating-island.net` | `V1 1 0 10`, `R1 1 0 100`, `R2 5 6 100` | `not connected to ground` |
| `zero-ohm.net` | `V1 1 0 10`, `R1 1 0 0` | `must be greater than zero` |
| `negative-ohm.net` | `V1 1 0 10`, `R1 1 0 -5` | `must be greater than zero` |
| `duplicate-name.net` | `V1 1 0 10`, `R1 1 0 5`, `R1 1 0 6` | `duplicate component name` |
| `same-node.net` | `V1 1 0 10`, `R1 1 1 5` | `both terminals` |
| `too-few-fields.net` | `V1 1 0 10`, `R1 1 0` | `expected 4 fields` |
| `too-many-fields.net` | `V1 1 0 10 extra` | `expected 4 fields` |
| `unknown-type.net` | `V1 1 0 10`, `X1 1 0 5` | `unknown component type` |
| `bad-value.net` | `V1 1 0 ten` | `invalid value` |
| `nan-value.net` | `V1 1 0 nan` | `invalid value` |
| `conflicting-sources.net` | `V1 1 0 10`, `V2 1 0 5`, `R1 1 0 100` | `cannot be solved` |
| `voltage-loop.net` | `V1 1 0 10`, `V2 2 1 5`, `V3 2 0 15`, `R1 1 0 100` | `cannot be solved` |
| `current-sources-only-node.net` | `V1 1 0 10`, `R1 1 0 100`, `I1 0 2 0.01`, `I2 2 0 0.02` | `cannot be solved` |

Also check that the **line number** is right for errors that have one: in `too-few-fields.net` the message must start with `line 2:`.

## 🧪 The tests you must write

**`tests/test_integration.cpp`** (always run from the repo root, so paths like `tests/circuits/01-divider.net` work):

| Test name | What it checks |
|---|---|
| `integration_good_circuits_match_known_answers` | for each good circuit: `parseFile`, `Simulator(circuit).run()`, compare every node voltage and every component's `current()` and `power()` with the table |
| `integration_all_self_checks_pass_on_good_circuits` | `runAllChecks` reports `passed == true` for every good circuit |
| `integration_format_stress_file_equals_the_divider` | `11-format-stress.net` gives the same solution as `01-divider.net` |
| `integration_bad_circuits_give_the_expected_message` | for each file in `errors/`: read the `# expect:` line, parse and run, expect a `SimulationError` whose message contains the phrase |
| `integration_parse_errors_report_line_numbers` | `too-few-fields.net` gives a `ParseError` with `lineNumber() == 2` |
| `integration_reporter_prints_the_divider_numbers` | run the divider through `Reporter` into a string and check it contains `6.667 V`, `33.333 mA`, `-333.333 mW`, `(supplying)`, and two `PASS` |
| `integration_circuit_is_independent_of_component_order` | the divider with its lines in reverse order gives the same voltages (node numbers differ, so compare by *name*) |
| `integration_stress_ladder_of_300_sections_solves_fast` | generate the netlist text in the test (`V1`, then a chain of 300 series 1 ohm resistors with a 1000 ohm resistor from each node to ground), parse, solve, checks pass, and the whole test finishes in under 2 seconds |

**`tests/run_cli_tests.sh`** (a plain `bash` script, run from the repo root after `make`):

| Case | Expectation |
|---|---|
| every good circuit | exit code `0`, output contains `=== Node voltages ===` and ends the checks section with `PASS` twice |
| every file in `errors/` | exit code `1`, stderr starts with `error:` and contains the expected phrase, stdout is empty |
| no arguments | exit code `2` and a usage line on stderr |
| a file that does not exist | exit code `1` and `cannot open file` |
| prints `ALL CLI TESTS PASSED` or lists failures | and exits `0` / non-zero accordingly |

## 🐞 Your job as the team's bug hunter

When something fails, do **not** fix other people's code. Write a clear bug report as a GitHub issue: the netlist that fails, the expected output, the actual output, and which module you think is responsible (the pipeline diagram in `docs/CONTRACT.md` section 1 helps). Your issue should let the owner reproduce it in one minute.

Also try to **break** the program with ugly input: an enormous resistance (`1e30`), a tiny one (`1e-9`), a 1000-node chain, a file with a UTF-8 byte-order mark, a very long line. Record what happens in `tests/circuits/README.md` and open an issue for anything that crashes.

## ⭐ How good it must be

- Every number in the table is used by at least one test. Every error row is tested twice (C++ and CLI).
- Tests never depend on the order they run in, the time of day, or a machine-specific path.
- A failure message says *which circuit* and *which value* disagreed (`CHECK_NEAR` prints actual and expected: add the circuit name in a comment or a helper that reports it).
- You can explain, without notes: why expected answers must come from an independent source, what an integration test finds that a unit test cannot, and what "KCL passes" tells you about the solver.

## ✅ Definition of done

- [ ] All 11 good files and all 15 error files exist with header comments
- [ ] `tests/circuits/README.md` records the source of every expected answer
- [ ] `tests/test_integration.cpp` has all 8 tests, and they pass once Briefs 01 to 08 are merged
- [ ] `tests/run_cli_tests.sh` exists, is executable, and passes once Brief 10 is merged
- [ ] At least 3 genuine "try to break it" experiments are recorded
- [ ] Report section written: `docs/report-sections/09-qa-test-suite.md` (150 to 250 words)
- [ ] Every commit is on a branch named after me (`<name>/qa-suite`), none on `main`
- [ ] Pull request(s) opened with this list ticked

## 🚫 Do not

- Fix bugs in other builders' files. Report them.
- Copy expected values from our program's output.
- Put absolute paths in the tests.

---

## 🗣️ For the PM: how to explain this brief to your builder

*(The builder's AI agent can skip this section. It is only for the project manager.)*

**Say it like this (about 30 seconds):**

> "Everyone else tests their own part alone. You're the examiner who tests the whole machine with real circuits. The answers must be worked out *independently*, not by our program, or you'd be marking our own homework. You also try to break it with nasty input, and when you find a bug you report it clearly instead of fixing other people's code."

**Make sure they leave knowing:**

1. They can start **today**: writing the circuit files and expected answers needs no working code.
2. Expected numbers never come from running our program. Hand calculation, Falstad, LTspice or an independent script only, and the source is written down in `tests/circuits/README.md`.
3. They compare with a relative tolerance of 1e-5.
4. Bugs go in as GitHub issues (netlist, expected, actual, suspected module). They do not edit other people's files.
5. They coordinate with Builder 10 on `make cli-test`.

**Their first hour:** clone, `make test`, let the agent make their named branch, then create the first two circuit files (the divider and the series circuit) and check the answers in the brief by hand.

**Questions to ask them, and what a good answer sounds like:**

| Ask | A good answer |
|---|---|
| Why must expected answers come from somewhere else? | If they come from our program, its bugs get copied into the tests and everything passes while being wrong. |
| What is an integration test, compared with a unit test? | A unit test checks one part alone. An integration test checks the parts working together, like test-driving the car instead of testing each part on a bench. |
| What does "KCL passes" tell you? | The solved numbers obey a basic law at every node, so the equations and the solver agree with each other. |
| What makes a good bug report? | The failing netlist, the expected result, the actual result, the suspected module, and steps anyone can repeat in a minute. |

**Red flags in their pull request:** expected numbers noted as "from running the program"; absolute file paths; changes in other builders' files; no error-circuit tests; the circuits README missing.
