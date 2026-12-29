# AGENTS.md: rules for every AI coding agent working in this repo

You are helping one of **10 student builders** on a team project: a **DC resistive circuit simulator in C++17**. Each builder owns one small, separate piece. The pieces are written in parallel by different people and must plug together without the builders needing to talk to each other, so **the interfaces were fixed in advance** (the `src/*.h` headers and `docs/CONTRACT.md`).

The program reads a text file describing resistors and DC sources, solves the circuit with Modified Nodal Analysis, and prints every voltage, current and power. No hardware is involved.

## Your first steps (every session)

1. If the repo is not on this machine yet, **ask the human for the GitHub repo URL**, then clone it. Never guess a URL.
2. Ask which brief is theirs (a file in `briefs/`) and read it fully.
3. Read `docs/CONTRACT.md` and `docs/STYLE.md`. Parser, reporter and QA briefs also need `docs/NETLIST_FORMAT.md`.
4. **Branch in your human's name, before the first commit.** Run `git branch --show-current`. If it is `main`, or does not start with your human's name, stop. Ask for their first name (add a surname initial if two teammates might share it, e.g. `ama-b`), then run `git checkout -b <name>/<slug>`. The slug is in your brief, so the branch looks like `ama-b/parser`. Never commit to `main`.
5. Run `make test`. It must pass before you change anything (your functions are stubs that throw `not implemented yet`).

## Golden rules

1. **Stay in your lane.** Edit only the files listed under "Files you own" in your brief.
2. **The headers are the contract.** Do not edit any `src/*.h`. You may add private helpers inside your own `.cpp` (in an anonymous namespace). If a header really is wrong, see "Changing the contract" below.
3. **Do not depend on unfinished code from others in your unit tests.** Use test doubles: `tests/FakeStamper.h`, or a tiny fake class inside your test file. Your tests must pass on your branch by themselves, unless your brief says a dependency is needed.
4. **C++17 and the standard library only.** No Boost, Eigen, GoogleTest or other downloads.
5. **Zero warnings** under `-Wall -Wextra -Wpedantic -Werror`. CI enforces this.
6. **Replace every `DCSIM_NOT_IMPLEMENTED()`** in your files, and delete the `TODO` comments you resolved.
7. **Every public function you write has tests** in your own test file, using `tests/minitest.h`. `make test` must be green.
8. **Follow `docs/STYLE.md`.** It describes naming, comments, error handling and the quality bar.
9. **Match the contract's wording exactly** where it fixes behaviour: sign conventions, node numbering, error-message phrases, report layout.
10. **Be honest.** If the brief is unclear or something cannot be done, say so. Do not invent behaviour that other modules would not expect.
11. **Teach as you go.** The human is a student who must be able to explain every line of their module to a lecturer. Keep code simple and readable, and explain your choices in plain language.

## Build and test

```
make                      # builds build/dcsim
make test                 # builds and runs all unit tests
./build/dcsim examples/01-voltage-divider.net
make clean
```

Always run `make test` from the repository root. CI builds with `-Werror`; reproduce it locally with
`make test CXXFLAGS="-std=c++17 -Wall -Wextra -Wpedantic -Werror -O2"`.

## Git workflow

- **Every branch starts with the builder's name:** `<name>/<slug>`. Never push to `main`, never force-push, never use someone else's branch. Check `git branch --show-current` before every commit and push.
- Small commits with clear messages: `Resistor: implement stamp and current`.
- Before opening your pull request, bring your branch up to date: `git fetch origin` then `git merge origin/main`, fix any conflicts, run `make test` again.
- Push your branch and open a **pull request into `main`** titled `[Brief NN] <short title>`.
- In the PR description write: what you built, how you tested it, anything the PM should know. Tick the Definition of done from your brief.
- Do **not** merge your own PR. The PM merges.

## Changing the contract

Never edit a frozen header yourself. If you think one must change, finish what you can, then add a section **CONTRACT CHANGE REQUEST** to your PR description: what is wrong, what change you propose, and which other briefs it affects. The PM decides, updates the contract for everyone and tells the team.

## Definition of done (all briefs)

- [ ] `make` and `make test` pass with `-Werror`
- [ ] No `DCSIM_NOT_IMPLEMENTED()` left in your files
- [ ] Your tests cover the cases listed in your brief
- [ ] Style checked against `docs/STYLE.md`
- [ ] Short report section written (`docs/report-sections/NN-<slug>.md`, 150 to 250 words)
- [ ] Every commit is on a branch named after your human (`<name>/<slug>`), none on `main`
- [ ] Pull request opened with the checklist ticked
