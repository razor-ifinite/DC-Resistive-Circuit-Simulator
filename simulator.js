// Browser demo of the DC resistive circuit simulator (Modified Nodal Analysis).
// It follows the team's netlist format, but it is NOT the C++ program.
"use strict";

const NUMBER = /^[+-]?(\d+(\.\d*)?|\.\d+)([eE][+-]?\d+)?$/;
const PIVOT_TOLERANCE = 1e-12;

function parse(text) {
  const parts = [];
  const names = new Set();
  const nodes = ["0"];
  text.split("\n").forEach((line, i) => {
    const fields = line.split("#")[0].trim().split(/\s+/).filter(Boolean);
    if (fields.length === 0) return;
    const fail = (message) => { throw new Error(`line ${i + 1}: ${message}`); };
    if (fields.length !== 4) fail("expected 4 fields: name node node value");
    const [name, first, second, raw] = fields;
    if (!/^[A-Za-z][A-Za-z0-9_]*$/.test(name)) fail(`invalid component name "${name}"`);
    const type = name[0].toUpperCase();
    if (!"RVI".includes(type)) fail(`unknown component type "${name}" (use R, V or I)`);
    const value = Number(raw);
    if (!NUMBER.test(raw) || !Number.isFinite(value)) fail(`invalid value "${raw}"`);
    if (type === "R" && value <= 0) fail(`resistance of ${name} must be greater than zero`);
    if (names.has(name)) fail(`duplicate component name "${name}"`);
    if (first === second) fail(`${name} has both terminals on node ${first}`);
    names.add(name);
    const index = (node) => (nodes.includes(node) ? nodes.indexOf(node) : nodes.push(node) - 1);
    parts.push({ name, type, a: index(first), b: index(second), value });
  });
  return { parts, nodes };
}

function validate({ parts, nodes }) {
  if (parts.length === 0) throw new Error("the circuit has no components");
  if (!parts.some((p) => p.a === 0 || p.b === 0)) {
    throw new Error("no ground node: connect something to node 0");
  }
  const reached = new Set([0]);
  for (let grew = true; grew; ) {
    grew = false;
    for (const p of parts) {
      if (reached.has(p.a) !== reached.has(p.b)) {
        reached.add(p.a).add(p.b);
        grew = true;
      }
    }
  }
  nodes.forEach((name, i) => {
    if (!reached.has(i)) throw new Error(`node ${name} is not connected to ground`);
  });
}

// Gaussian elimination with partial pivoting, then back-substitution.
function solve(A, b) {
  const size = b.length;
  for (let col = 0; col < size; col++) {
    let pivot = col;
    for (let row = col + 1; row < size; row++) {
      if (Math.abs(A[row][col]) > Math.abs(A[pivot][col])) pivot = row;
    }
    if (Math.abs(A[pivot][col]) < PIVOT_TOLERANCE) {
      throw new Error("circuit cannot be solved: the equations are singular");
    }
    [A[col], A[pivot]] = [A[pivot], A[col]];
    [b[col], b[pivot]] = [b[pivot], b[col]];
    for (let row = col + 1; row < size; row++) {
      const factor = A[row][col] / A[col][col];
      for (let c = col; c < size; c++) A[row][c] -= factor * A[col][c];
      b[row] -= factor * b[col];
    }
  }
  const x = new Array(size).fill(0);
  for (let row = size - 1; row >= 0; row--) {
    let rest = b[row];
    for (let c = row + 1; c < size; c++) rest -= A[row][c] * x[c];
    x[row] = rest / A[row][row];
  }
  return x;
}

function analyse(circuit) {
  const { parts, nodes } = circuit;
  const N = nodes.length - 1;
  const sources = parts.filter((p) => p.type === "V");
  const size = N + sources.length;
  const A = Array.from({ length: size }, () => new Array(size).fill(0));
  const b = new Array(size).fill(0);
  const add = (row, col, value) => { if (row >= 0 && col >= 0) A[row][col] += value; };
  for (const p of parts) {
    const i = p.a - 1, j = p.b - 1; // ground becomes -1 and is skipped
    if (p.type === "R") {
      const g = 1 / p.value;
      add(i, i, g); add(j, j, g); add(i, j, -g); add(j, i, -g);
    } else if (p.type === "I") {
      if (i >= 0) b[i] -= p.value;
      if (j >= 0) b[j] += p.value;
    } else {
      const k = N + sources.indexOf(p);
      add(i, k, 1); add(k, i, 1); add(j, k, -1); add(k, j, -1);
      b[k] = p.value;
    }
  }
  const x = solve(A, b);
  const volts = [0, ...x.slice(0, N)];
  const results = parts.map((p) => {
    const across = volts[p.a] - volts[p.b];
    const current = p.type === "R" ? across / p.value
      : p.type === "I" ? p.value
      : x[N + sources.indexOf(p)];
    return { ...p, current, power: across * current };
  });
  return { volts, results };
}

function formatEngineering(value, unit) {
  if (Math.abs(value) < 1e-12) return `0.000 ${unit}`;
  const prefixes = ["p", "n", "u", "m", "", "k", "M", "G"];
  let step = Math.floor(Math.log10(Math.abs(value)) / 3);
  step = Math.min(3, Math.max(-4, step));
  let shown = (value / Math.pow(1000, step)).toFixed(3);
  if (Math.abs(Number(shown)) >= 1000 && step < 3) {
    step += 1;
    shown = (value / Math.pow(1000, step)).toFixed(3);
  }
  return `${shown} ${prefixes[step + 4]}${unit}`;
}

// The two self-checks: Kirchhoff's current law and power balance.
function checks(nodeCount, results) {
  const leaving = new Array(nodeCount).fill(0);
  let largestCurrent = 1, largestPower = 1, total = 0;
  for (const r of results) {
    leaving[r.a] += r.current;
    leaving[r.b] -= r.current;
    total += r.power;
    largestCurrent = Math.max(largestCurrent, Math.abs(r.current));
    largestPower = Math.max(largestPower, Math.abs(r.power));
  }
  const worst = Math.max(0, ...leaving.slice(1).map(Math.abs));
  const line = (name, error, scale) =>
    `${name}: ${error <= 1e-9 * scale ? "PASS" : `FAIL (worst error ${error.toExponential(2)})`}`;
  return [
    line("KCL at every node", worst, largestCurrent),
    line("Power supplied = power used", Math.abs(total), largestPower),
  ];
}

function simulate(text) {
  const circuit = parse(text);
  validate(circuit);
  const { volts, results } = analyse(circuit);
  const types = { R: "Resistor", V: "VoltageSource", I: "CurrentSource" };
  const width = Math.max(6, ...results.map((r) => r.name.length + 2));
  const lines = ["=== Node voltages ==="];
  circuit.nodes.slice(1).forEach((name, i) => {
    lines.push(`V(${name}) = ${formatEngineering(volts[i + 1], "V")}`);
  });
  lines.push("", "=== Components ===");
  lines.push("Name".padEnd(width) + "Type".padEnd(15) + "Current".padEnd(14) + "Power");
  for (const r of results) {
    lines.push(r.name.padEnd(width) + types[r.type].padEnd(15) +
      formatEngineering(r.current, "A").padEnd(14) + formatEngineering(r.power, "W") +
      (r.power < -1e-12 ? " (supplying)" : ""));
  }
  lines.push("", "=== Checks ===", ...checks(circuit.nodes.length, results));
  return lines.join("\n");
}

if (typeof module !== "undefined") module.exports = { simulate, formatEngineering };
