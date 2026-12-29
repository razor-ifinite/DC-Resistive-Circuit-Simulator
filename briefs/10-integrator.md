# 🧰 Brief 10: Integrator (command line, build, CI, README, report)

| | |
|---|---|
| **Team** | QA and Docs (2 of 2) |
| **Branch** | `<your-name>/integrator`, for example `ama-b/integrator`. Your agent creates it before your first commit (see the box below). |
| **Owner** | ______________________ |
| **Deadline** | ______________________ |
| **Depends on** | Build files and docs: nothing. The final `main` behaviour needs Briefs 01 to 08 merged. |
| **Others depend on you** | The PM and everyone: you keep `main` building and you make the project presentable. |

## 🤖 Start here (instructions for your AI agent)

1. **Ask the human for the GitHub repo URL first**, then clone it. Never guess it.
2. Read, in this order: `AGENTS.md`, `docs/CONTRACT.md` (**sections 7 and 8**), `docs/STYLE.md`, then this brief.
3. **Work on a branch named after your human** (see the box right below this list). Never commit to `main`.
4. Run `make test` once before changing anything. It should pass.
5. Work only inside **Files you own**. The `.h` files are frozen: if one is wrong, raise a CONTRACT CHANGE REQUEST in your PR instead of editing it.
6. Build and test often with `make test`. Push and open a pull request into `main` titled `[Brief 10] Integrator` when the **Definition of done** is fully ticked. You will probably open several smaller pull requests over time. That is fine and encouraged.
7. Explain things simply to your human: they are a student and must be able to explain every line of this module.

### 🌿 Before your first commit: the branch must carry your human's name

Run this check **before every `git commit` and every `git push`**:

1. Run `git branch --show-current`.
2. If the answer is `main`, or any branch that does not start with your human's name, **stop. Do not commit yet.**
3. **Ask your human for their first name.** If two teammates might share it, add the first letter of the surname: "Ama Boateng" becomes `ama-b`. Use lowercase letters, digits and hyphens only.
4. Create the branch and switch to it: `git checkout -b <name>/integrator`, for example `git checkout -b ama-b/integrator`. If it already exists, just `git checkout ama-b/integrator`.
5. Now commit. Push the first time with `git push -u origin <name>/integrator`, then open the pull request from that branch into `main`.

**Already committed on `main` by mistake?** Nothing is lost. Run `git switch -c <name>/integrator` (the new branch keeps your commits), then `git branch -f main origin/main` (puts your local `main` back as it was). Carry on from step 5.

Never push to `main`, never force-push, and never use another person's branch.

## 🎯 Your mission

You make the project feel like a **finished product**:

1. the **command-line program** that people actually run (`main`),
2. a **build system** that works on every teammate's machine (Linux, macOS, Windows),
3. **continuous integration** that checks every pull request automatically,
4. the **README** and the **final report**.

You also keep an eye on the whole: after each merge, `main` must still build and pass its tests.

## 📦 Files you own

| File | Purpose |
|---|---|
| `src/main.cpp` | tiny: calls `runCli` and returns its result |
| `src/Cli.h`, `src/Cli.cpp` | **new**: the testable command-line logic (see below) |
| `tests/test_cli.cpp` | **new** |
| `Makefile` | keep it healthy; add `cli-test` and `examples` targets |
| `CMakeLists.txt` | **new**: so the project also opens in CLion, Visual Studio and VS Code |
| `.github/workflows/ci.yml` | extend the existing CI |
| `README.md` | the project front page |
| `docs/REPORT.md` | the final report, assembled from everyone's sections |
| `docs/report-sections/` | collect the 10 sections written by the builders |

## 🔌 What you must provide

### 1. The command-line logic (`src/Cli.h` and `src/Cli.cpp`)

Putting the logic in a function (instead of directly in `main`) lets us unit-test it.

```cpp
namespace dcsim {
/// Runs the program. Returns the process exit code. Writes the report to `out`, errors to `err`.
int runCli(const std::vector<std::string>& args, std::ostream& out, std::ostream& err);
}
```

`args` does **not** include the program name. Behaviour (from `docs/CONTRACT.md` section 8):

| Input | Output | Exit code |
|---|---|---|
| `{ "file.net" }`, all fine | the report on `out` | `0` |
| `{ "file.net" }`, a self-check **failed** | the report on `out`, plus `warning: a self-check failed, treat these results with caution` on `err` | `4` |
| `{ "file.net" }`, a `SimulationError` / `ParseError` | `error: <message>` on `err`, nothing on `out` | `1` |
| `{ "file.net" }`, any other `std::exception` | `internal error: <message>` on `err` | `3` |
| `{}` (no arguments) or more than one file | usage text on `err` | `2` |
| `{ "--help" }` or `{ "-h" }` | usage text on `out` | `0` |

Usage text: `usage: dcsim <netlist-file>` plus one line saying what the program does and a pointer to `docs/NETLIST_FORMAT.md`.

`main.cpp` shrinks to: collect `argv[1..]` into a `std::vector<std::string>`, call `runCli(args, std::cout, std::cerr)`, return the result.

### 2. Build system

- **Makefile:** keep the existing targets working. Add `make examples` (run `dcsim` on every file in `examples/`) and `make cli-test` (calls `bash tests/run_cli_tests.sh`, written by Brief 09).
- **CMakeLists.txt:** C++17, `-Wall -Wextra -Wpedantic` on GCC/Clang and `/W4` on MSVC, a static library of everything in `src/` except `main.cpp`, the `dcsim` executable, and a `dcsim_tests` executable built from `tests/*.cpp`, registered with `enable_testing()` / `add_test()`. It must build with a plain `cmake -S . -B build && cmake --build build`.
- Test it. If you cannot run CMake yourself, ask a teammate on a different operating system to try it and report back.

### 3. Continuous integration

Extend `.github/workflows/ci.yml` so that every pull request:

1. builds with `-Werror`,
2. runs `make test`,
3. runs the example (`./build/dcsim examples/01-voltage-divider.net`) and `make cli-test` once Brief 09 is merged.

Add a build **matrix** over `ubuntu-latest` (g++ and clang++) and `macos-latest` if you can.

### 4. README.md

A front page that a stranger understands in two minutes:

- one paragraph on what the project does, and one picture-in-text (the pipeline from `docs/CONTRACT.md`)
- **How to build and run** on Linux, macOS and Windows (MSYS2/MinGW, WSL, or Visual Studio through CMake), with the real command lines
- a real **example run** with the actual output (copy it from the finished program)
- the netlist format in a short table (link to `docs/NETLIST_FORMAT.md`)
- the class overview and which OOP concepts it demonstrates (table from `docs/STYLE.md`)
- how to run the tests
- a **team table** (names and modules)
- a short "Limitations and ideas for the future" list

### 5. The final report (`docs/REPORT.md`)

Outline: Introduction · Problem and requirements · The method (nodal analysis in plain words) · Design (architecture diagram and class diagram) · OOP concepts used and where · Implementation notes · Testing and results (use Brief 09's tables) · Teamwork (who built what, how we used Git and CI) · Challenges and lessons · Conclusion.

The ten builders each write a 150 to 250 word section in `docs/report-sections/NN-<slug>.md`. **You** chase them, then assemble the sections into the "Implementation notes" and "Teamwork" parts and make the whole thing read as one voice.

## ⭐ How good it must be

- `main.cpp` is under 15 lines. `runCli` is under about 40 lines and every row of the table above has a test.
- A teammate on a fresh machine can go from `git clone` to a working `dcsim` by following only the README.
- CI turns **red** when it should: prove it by testing a pull request with a deliberate warning, then removing it.
- You can explain, without notes: the difference between a Makefile and CMake, what CI is and why it saves the team, and why `main` is kept tiny.

## 🧪 Tests you must write (`tests/test_cli.cpp`)

Use `std::ostringstream` for `out` and `err`. Tests for rows that need the real pipeline wait for Briefs 01 to 08 (say so in your PR).

| Test name | What it checks |
|---|---|
| `cli_no_arguments_prints_usage_and_returns_2` | exit 2, `usage:` in `err`, `out` empty |
| `cli_too_many_arguments_returns_2` | two file names |
| `cli_help_prints_usage_to_stdout_and_returns_0` | `--help` and `-h` |
| `cli_missing_file_returns_1_with_message` | `error:` and `cannot open file` in `err`, `out` empty |
| `cli_runs_the_voltage_divider` | exit 0, `out` contains `6.667 V` |
| `cli_bad_netlist_returns_1_and_names_the_line` | a bad file from `tests/circuits/errors/` gives exit 1 and `line 2:` |
| `cli_unsolvable_circuit_returns_1` | the conflicting-sources file |
| `cli_failed_check_returns_4_but_still_prints_the_report` | difficult to trigger with real code: use a small test hook, or document why this one is covered by reading the code |

## ✅ Definition of done

- [ ] `make`, `make test`, `make examples` pass; `cmake -S . -B build && cmake --build build` works
- [ ] `src/main.cpp` is tiny, `Cli.cpp` has tests for every row of the exit-code table
- [ ] CI runs on every PR and goes red when something is broken
- [ ] README lets a stranger build and run the project
- [ ] `docs/REPORT.md` is complete and includes all ten builders' sections
- [ ] Report section for your own part written: `docs/report-sections/10-integrator.md`
- [ ] Every commit is on a branch named after me (`<name>/integrator`), none on `main`
- [ ] Pull request(s) opened with this list ticked

## 🚫 Do not

- Edit other builders' source files. If `main` is broken because of someone else's module, tell the PM who and why (the pipeline diagram helps).
- Edit the frozen headers.
- Put secrets or personal paths in CI files.

---

## 🗣️ For the PM: how to explain this brief to your builder

*(The builder's AI agent can skip this section. It is only for the project manager.)*

**Say it like this (about 30 seconds):**

> "You're the site manager. The program has to be easy to run, easy to build on any laptop, and checked automatically. You write the front door (main and a small command-line function), the build instructions (a Makefile and a CMake file), the robot that tests every pull request (CI), the README, and you assemble the final report from everyone's paragraphs. You keep `main` healthy: after each merge it must still build and pass."

**Make sure they leave knowing:**

1. Their main work is `Cli.h` / `Cli.cpp` (new), a tiny `main.cpp`, `Makefile`, `CMakeLists.txt`, CI, `README.md` and `docs/REPORT.md`.
2. The exit-code table in their brief is the specification, and each row gets a test.
3. CI must **turn red when something is wrong**. They prove it with a deliberate warning, then remove it.
4. They chase all ten report sections and make the final report read as one voice.
5. They test the README steps on a fresh clone, ideally on a second operating system.
6. Most of their work can start immediately. Only the final behaviour needs everyone else merged.

**Their first hour:** clone, `make test`, let the agent make their named branch, then write `CMakeLists.txt`, since it needs nobody else's code.

**Questions to ask them, and what a good answer sounds like:**

| Ask | A good answer |
|---|---|
| Makefile or CMake, what's the difference? | A Makefile is a recipe list for the `make` tool. CMake writes the recipes for many tools and operating systems, including Visual Studio. |
| What is CI? | A robot that builds and tests every pull request automatically, so mistakes are caught before they reach `main`. |
| Why keep `main` tiny? | The logic sits in a function that can be unit-tested. `main` itself cannot. |
| What do the exit codes mean? | 0 fine, 1 bad input or circuit, 2 wrong usage, 3 internal error, 4 solved but a self-check failed. |

**Red flags in their pull request:** edits to other people's source files; CI never shown going red; README steps nobody has tried on a fresh clone; logic left inside `main`.
