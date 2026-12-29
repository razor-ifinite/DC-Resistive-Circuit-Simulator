# 📥 Netlist format

The simulator reads a plain text file that lists the components of a circuit, one per line. The format is inspired by SPICE, the industry-standard simulator.

## A complete example

```
# Voltage divider
V1 1 0 10        # 10 V source: + at node 1, - at ground
R1 1 2 100       # 100 ohm between node 1 and node 2
R2 2 0 200       # 200 ohm between node 2 and ground
I1 0 2 0.002     # 2 mA current source: flows from ground into node 2
```

## Rules

| Rule | Details |
|---|---|
| **One component per line** | `name  nodeA  nodeB  value`, exactly 4 fields |
| **Separators** | Any mix of spaces and tabs. Windows line endings (CRLF) must work. |
| **Comments** | `#` starts a comment that runs to the end of the line. Allowed on its own line or after a component. |
| **Blank lines** | Ignored. |
| **Component name** | Starts with a letter, then letters, digits or `_`. Example: `R1`, `Rload`, `V_in`. Names must be unique. Case-sensitive. |
| **Type** | Decided by the **first letter** of the name, either case: `R` resistor, `V` voltage source, `I` current source. |
| **Nodes** | Any text without spaces: `0`, `1`, `in`, `out`. **`0` is ground.** Case-sensitive. |
| **Value** | A plain decimal number, optionally with an exponent: `100`, `4.7`, `1e3`, `-2.5e-3`. Base units only (ohms, volts, amps). No suffixes like `10k` (that is a stretch goal). `nan`, `inf`, hex like `0x10`, and empty values are invalid. |
| **Line numbers** | Count from 1 and include blank and comment lines. Errors quote them. |

## What each line means

| Line | Meaning |
|---|---|
| `R1 a b 100` | Resistor of 100 ohms between node `a` and node `b`. Direction does not matter. |
| `V1 p n 10` | Voltage source. V(p) - V(n) = 10 V. Node `p` is the **+** terminal. |
| `I1 f t 0.002` | Current source. 2 mA flows out of node `f`, through the source, into node `t`. |

## Valid and invalid examples

| Line | Result |
|---|---|
| `R1 1 2 100` | ✅ |
| `r1 1 2 100` | ✅ (type letter is case-insensitive) |
| `Rload  in  out  4.7e3   # load` | ✅ |
| `V1 1 0 -5` | ✅ (negative sources are fine) |
| `V1 1 0 0` | ✅ (a 0 V source is allowed, it acts as an ammeter) |
| `R1 1 2` | ❌ `expected 4 fields` |
| `R1 1 2 100 extra` | ❌ `expected 4 fields` |
| `X1 1 2 100` | ❌ `unknown component type` |
| `1R 1 2 100` | ❌ `invalid component name` |
| `R1 1 2 ten` | ❌ `invalid value` |
| `R1 1 2 10k` | ❌ `invalid value` |
| `R1 1 2 0` | ❌ `must be greater than zero` |
| `R1 1 2 -5` | ❌ `must be greater than zero` |
| `R1 1 1 100` | ❌ `both terminals` |
| Second line `R1 ...` when `R1` exists | ❌ `duplicate component name` |

Whole-circuit problems (no ground, a floating group of nodes) are not found by the parser. `Circuit::validate()` finds them later, so they have no line number. See the error table in `docs/CONTRACT.md`.
