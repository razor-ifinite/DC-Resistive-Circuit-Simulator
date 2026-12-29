# ✨ Style and quality bar

The goal is code a lecturer can read quickly and a student can explain line by line. **Clear beats clever.**

## Language and tools

- **C++17**, standard library only. Compiles with `g++` and `clang++`.
- Warnings are errors: `-Wall -Wextra -Wpedantic -Werror`.
- `.clang-format` is in the repo root. If you have clang-format installed, run it on your files before committing.

## Naming

| Thing | Style | Example |
|---|---|---|
| Classes, structs | `PascalCase` | `VoltageSource` |
| Functions, variables | `camelCase` | `stampConductance`, `nodeCount` |
| Private data members | `camelCase_` with trailing underscore | `ohms_` |
| Constants | `kPascalCase` | `kPivotTolerance` |
| Namespaces | lowercase | `dcsim` |
| Files | match the class | `Resistor.h`, `Resistor.cpp` |
| Tests | `module_what_it_checks` | `resistor_rejects_zero_ohms` |

Use real words. `resistance`, not `r`. `nodeCount`, not `nc`. Single letters are fine only for loop counters and for matrix maths (`row`, `col`, `i`, `j`).

## Files

- `#pragma once` in every header. Include what you use. Group includes: own header first, then standard library, then project headers.
- Everything lives in `namespace dcsim { ... }`.
- No `using namespace std;` anywhere. Write `std::`.
- Helpers used only in one `.cpp` go in an **anonymous namespace** at the top of that file.

## Writing functions

- One job per function. If it needs more than about 40 lines, split it.
- **`const` everything you can**: methods that do not change the object, parameters taken by reference, local variables.
- Pass big things (`std::string`, `std::vector`, `Matrix`) by `const&`, unless the contract says by value.
- Use `std::size_t` for sizes and indices into containers. Use `static_cast` for conversions you mean.
- Use `override` on every overriding function. Use `nullptr`, never `NULL`.
- No raw `new` / `delete`. Use `std::unique_ptr`, `std::make_unique`, and standard containers.
- No global variables. No `std::exit`. No `goto`.
- No "magic numbers": give constants a name (`kPivotTolerance`, not `1e-12` scattered around).
- Compare floating-point numbers with a tolerance, never with `==` (zero checks like `value == 0.0` are the one exception).

## Comments

- Every public function in a header already has a `///` comment. Keep it true.
- In `.cpp` files comment the **why**, not the what. `// partial pivoting: the largest entry keeps rounding errors small` is useful. `// increment i` is noise.
- Keep a short comment at the top of each `.cpp` saying what the file does.

## Errors

- User mistakes (bad file, bad circuit) → throw `SimulationError` or `ParseError` with a clear message. See the table in `docs/CONTRACT.md` section 6.
- Programmer mistakes (bad index, null pointer) → `std::out_of_range`, `std::invalid_argument`.
- Library code **never prints** and never calls `exit`. Only `main.cpp` and `Reporter` write to streams.
- Leave the object usable if something throws (do not half-modify it).

## OOP checklist (this project is graded on it 🎓)

Show these clearly in your own module and be ready to explain them:

| Concept | Where it shows up |
|---|---|
| Abstraction | `Component`, `MnaStamper` hide *how* things work behind a small interface |
| Inheritance | `Resistor`, `VoltageSource`, `CurrentSource` extend `Component`; `MnaSystem` implements `MnaStamper` |
| Polymorphism | `Simulator` calls `component->stamp(...)` without knowing the concrete type |
| Encapsulation | Private data, public getters, no public mutable state |
| Composition | `Circuit` owns its components; `Simulator` uses `Circuit`, `MnaSystem` and `LinearSolver` |
| Exceptions | `SimulationError` and `ParseError` |
| RAII / smart pointers | `std::unique_ptr<Component>` in `Circuit` |

## Tests

- Use `tests/minitest.h` (`TEST`, `CHECK`, `CHECK_NEAR`, `CHECK_THROWS`, `CHECK_THROWS_WITH`).
- One behaviour per test, with a name that reads like a sentence.
- Test the normal case, the edges (0, 1, many; first and last), and every error in the contract that your module is responsible for.
- Expected numbers come from **hand calculation or an independent tool**, never from running your own code and copying the output.
- Tests must not depend on the current time, random numbers, or files outside the repo.

## The quality bar, in one line

> If a classmate who has not seen your code can read it, run `make test`, and explain what each function does, it is good enough.
