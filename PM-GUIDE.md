# 🧭 PM guide: running the DC Circuit Simulator project

For the project manager. You do not write code. You hand out the briefs, keep the team in step, and validate and merge the work.

---

## 1. What is in this folder

| Path | What it is |
|---|---|
| `briefs/01…10-*.md` | **One brief per builder.** Hand each builder their file. |
| `AGENTS.md`, `CLAUDE.md` | Rules every builder's AI agent reads automatically |
| `docs/CONTRACT.md` | How the 10 pieces fit together (the "contract") |
| `docs/NETLIST_FORMAT.md` | The input file format |
| `docs/STYLE.md` | The C++ style and quality bar |
| `src/*.h` | The **frozen interfaces**: this is what lets 10 people work in parallel and still connect |
| `src/*.cpp` | Starter files. Matrix is finished; the rest are stubs for builders to replace. |
| `tests/` | A tiny test framework plus tests. Builders add their own test files here. |
| `Makefile`, `.github/workflows/ci.yml` | Build and automatic checking |
| `examples/01-voltage-divider.net` | The day-one target: when everything is merged this circuit must give V(2) = 6.667 V |

The skeleton already builds and passes its tests. Every builder starts from a working project.

## 2. Setting up the repository (once)

1. Create an empty repository on GitHub (no README, no .gitignore: this folder has them).
2. On a computer with Git, in this folder:

```
git init
git add .
git commit -m "Project skeleton: contract, briefs and build"
git branch -M main
git remote add origin <YOUR-REPO-URL>
git push -u origin main
```

3. Add your teammates as collaborators (repo Settings → Collaborators).
4. Protect `main` (repo Settings → Branches → add a rule for `main`): require a pull request before merging, and require the status check **build-and-test** to pass. The check name appears after the first CI run. This stops anyone breaking `main` by accident.
5. Open the **Actions** tab and confirm the first run is green ✅.

## 3. Assigning the briefs

| Brief | Module | Team | Builder (fill in) | Branch (your agent puts the builder's name first) |
|---|---|---|---|---|
| 01 | Component base + Resistor | 🧱 Model | | `<name>/component-resistor` |
| 02 | Voltage + Current sources | 🧱 Model | | `<name>/sources` |
| 03 | Circuit | 🧱 Model | | `<name>/circuit` |
| 04 | Netlist parser | 📥 Input/Output | | `<name>/parser` |
| 05 | Reporter | 📥 Input/Output | | `<name>/reporter` |
| 06 | Linear solver | 🧮 Solver | | `<name>/linear-solver` |
| 07 | MnaSystem | 🧮 Solver | | `<name>/mna-system` |
| 08 | Simulator + Checks | 🧮 Solver | | `<name>/simulator` |
| 09 | QA test suite | ✅ QA and Docs | | `<name>/qa-suite` |
| 10 | Integrator (CLI, build, CI, README, report) | ✅ QA and Docs | | `<name>/integrator` |

Fill in the **Deadline** line at the top of each brief before you send it.

**Branches carry the builder's name.** Every brief makes the builder's AI agent ask for the builder's first name and create a branch such as `ama-b/parser` *before the first commit*. On GitHub's branch list you then see at a glance who is working on what, and nobody commits to `main` by accident.

**Message to send each builder** (with their brief attached):

> Hi! You are Builder NN on the DC Circuit Simulator. Clone the repo (link below), open your brief in `briefs/`, and give it to your AI agent. The agent will ask you for the repo link first. Your agent will ask your first name and make a branch in your name (like `ama-b/parser`). Never work on `main`. When your Definition of done is ticked, open a pull request. Don't edit the `.h` files: if you think one is wrong, tell me. Reply with done / next / stuck at each check-in.
> Repo: ______

### How to hand over a brief (about 5 minutes per builder)

The last section of every brief, **"For the PM: how to explain this brief to your builder"**, is written for you. Use it like this:

1. Send the builder their brief file and the shared docs (`AGENTS.md`, `CONTRACT.md`, and `NETLIST_FORMAT.md` if their brief says so).
2. Read the **30-second pitch** out loud or paste it in the chat. It uses everyday pictures (pipes, phone books, receptionists) so the builder understands the *why* before the code.
3. Go through **"Make sure they leave knowing"**. Those 4 to 6 points are what they must not get wrong.
4. Ask them to clone the repo and run `make test` right now, and to tell their agent their first name so it makes their branch.
5. Agree the deadline and the check-in time. Later, when you review their pull request, ask the questions in the table. The **good answers** column tells you what a correct answer sounds like, so you can judge without being a C++ expert.

## 4. Merge order

Merging in this order keeps `main` green and lets later builders test against real code.

| Wave | Briefs | Why |
|---|---|---|
| **1a** | **01** | Everyone's `power()` comes from it |
| **1b** | 02, 03, 06, 07 (any order) | Independent of each other |
| **2** | 04, 05, 08 | Their tests need the real components, `Circuit`, `LinearSolver` and `MnaSystem` |
| **3** | 10 (main), then 09 | They need everything. Both can push build files and test data earlier. |

Builders in waves 2 and 3 can start immediately: they write against the frozen headers. Only their *tests* wait for earlier waves.

**The day-one target:** once waves 1 and 2 are merged, `main` should run

```
make && ./build/dcsim examples/01-voltage-divider.net
```

and print V(1) = 10.000 V, V(2) = 6.667 V and two PASS lines. This was proved on a throwaway reference build, so it is achievable.

## 5. How to validate a pull request (about 3 minutes)

1. ✅ **CI is green** (the tick next to the PR). If it is red, send it back: the log shows what failed.
2. 📁 **Only the builder's own files changed** (PR → Files changed). Compare with "Files you own" in their brief. Headers, Makefile or someone else's file in the list is a red flag.
3. 🧪 **Tests exist.** There should be a new `tests/test_*.cpp`. Ask the builder to run `make test` and show you.
4. 🧹 **No `DCSIM_NOT_IMPLEMENTED`** left in their files. In the PR search box: `DCSIM_NOT_IMPLEMENTED`.
5. 📝 **Report section** added under `docs/report-sections/`.
6. 🗣️ **Ask one question** from the "You can explain, without notes" line in their brief. A student who cannot answer it has not understood their own module yet.
7. Merge with **"Create a merge commit"** (not squash), then tell the next builder in the order to merge `main` into their branch.

## 6. Checkpoints (fill in the dates)

| When | Goal |
|---|---|
| ____ | Repo set up, briefs handed out, everyone has cloned and run `make test` |
| ____ | **Wave 1** merged (01, 02, 03, 06, 07) |
| ____ | **Wave 2** merged (04, 05, 08) |
| ____ | **Day-one target works** on `main`. Builder 09 starts running the full suite. |
| ____ | All briefs merged, QA bug list empty |
| ____ | README, report and presentation finished |

**Check-in message:**

> Quick check, reply with one line each: **done** (what you finished), **next** (what you are doing now), **stuck** (anything blocking you, even small).

## 7. If something goes wrong

| Problem | What to do |
|---|---|
| CI is red on a PR | Send the builder the failed step from the Actions log. Common cause: a compiler warning (we treat warnings as errors). |
| Two builders edited the same file | Almost always one of them left their own files. Ask them to undo the change to the other file and merge `main` again. |
| A builder thinks a header or the contract is wrong | They write a **CONTRACT CHANGE REQUEST** in the PR. You decide. If you agree: change the header, `docs/CONTRACT.md` and affected briefs in **one** pull request, merge it first, and tell everyone to merge `main` into their branch. |
| `main` stops building after a merge | Revert that merge on GitHub (the PR page has a **Revert** button), tell the builder, and fix it on their branch. |
| A builder is stuck | Look at which brief they own and who depends on it (top of each brief). Unblock the ones others are waiting for first. |
| Builder 09 reports a bug | Builder 09 opens an issue naming the module. Pass it to that module's owner. |

## 8. Why this setup works

- **Frozen headers** mean nobody waits for anybody. The interfaces were fixed first and the whole pipeline was checked end to end before the briefs were written.
- **Each builder owns separate files**, so merge conflicts are rare.
- **Every module has tests it can pass alone**, using the `FakeStamper` or a test double, so a builder always knows when they are finished.
- **Independent checks** (Builder 09's circuits, and the program's own KCL and power checks) catch mistakes that unit tests of a single module cannot.
