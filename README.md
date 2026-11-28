# A proof of the conjectured formula for OEIS A202865

[OEIS A202865](https://oeis.org/A202865) counts the 3 × 3 arrays with entries in 0..n whose row sums
increase by one from each row to the next, and whose column sums do the same. R. H. Hardin (2011) and
Colin Barker (2018) gave the formulas below as conjectures. This repository contains a complete proof,
machine-checked in [Lean 4](https://lean-lang.org/) with [Mathlib](https://github.com/leanprover-community/mathlib4).

**Theorem.** For every n ≥ 1,

    a(n) = (3/10)n⁵ + (3/2)n⁴ + (3/2)n³ − (1/2)n² − (4/5)n = n(n+1)(3n³+12n²+3n−8)/10,

    a(n) = 6a(n−1) − 15a(n−2) + 20a(n−3) − 15a(n−4) + 6a(n−5) − a(n−6)   for n > 6,

and the generating function is Σ a(n)xⁿ = 2x(1 + 15x + 3x² − x³)/(1 − x)⁶.

## Files

| File | Contents |
|---|---|
| [`A202865/Statement.lean`](A202865/Statement.lean) | The statement: the definition of `a n` as a count of arrays, and the three claims (`main`). |
| [`A202865/Proof.lean`](A202865/Proof.lean) | The proof, `theorem OMA.solution : type_of% @OMA.S_oeis_a202865.main`. |
| [`validation/`](validation) | Independent checks (below). |

The statement is the one on [Left to Solve](https://lefttosolve.com/p/oeis-a202865), unchanged
([statement pull request #36528](https://github.com/lefttosolve2/open-math-agents/pull/36528), merged 2026-11-28).
The proof is submitted there as [pull request #40467](https://github.com/lefttosolve2/open-math-agents/pull/40467).

## How the proof works

1. **Semi-magic reduction.** Subtracting the fixed matrix e₃₃ − e₁₁ turns a valid array into a semi-magic
   matrix (all row and column sums equal). Each cell of a 3 × 3 matrix lies on exactly one even and one odd
   permutation matrix, and every semi-magic matrix is, cell by cell, eₐ + o_b along them.
2. **Bijection.** This gives an explicit linear bijection between valid arrays and integer 5-tuples
   (a, b, oₓ, o_y, o_z). The array is

       [ ox−b−1   oy     oz−a   ]
       [ oy−a     oz−b   ox     ]
       [ oz       ox−a   oy−b+1 ]

   Given (a, b), the three o's range over independent intervals.
3. **Counting.** So a(n) = Σ_{a,b} ℓ(a,b−1)·ℓ(a,b)·ℓ(a,b+1), where ℓ(a,c) = (n+1 − range{0,a,c})₊. For fixed a,
   c ↦ ℓ(a,c) is a trapezoid. The inner sum is evaluated in seven pieces and both sums telescope to the closed form.
   The recurrence and the generating function follow from the closed form.

## Validation

| Check | What it shows | Result |
|---|---|---|
| `lake build` | The Lean kernel accepts the proof of the statement. | passes |
| [`validation/Axioms.lean`](validation/Axioms.lean) | The proof uses only the standard axioms. | `[propext, Classical.choice, Quot.sound]`: no `sorry` and no extra axioms |
| `lake env leanchecker A202865.Proof` | An independent replay of every declaration through a fresh kernel, which does not depend on the elaborator or tactics. | passes |
| [`validation/DataCheck.lean`](validation/DataCheck.lean) | The Lean definition itself, evaluated by the kernel, gives a(0) = 0, a(1) = 2, a(2) = 42 (all 19,683 arrays for n = 2). | passes |
| [`validation/brute_force.py`](validation/brute_force.py) | A brute-force count matches the OEIS terms and the closed form for n = 1..8. | all match |
| [`validation/parent_table.c`](validation/parent_table.c) | The same reading of the title reproduces the parent table [A202864](https://oeis.org/A202864) for 1 × 1 up to 4 × 4 arrays (for example 1346 and 41852). Two alternative readings give 0. | all match |

The proof also passes the Left to Solve checker (`tools/check.sh`: lint, compile, statement guard, axiom audit).
The [`verify` workflow](.github/workflows/verify.yml) re-runs every Lean and Python check on GitHub from a clean machine.

## Reproduce

```sh
# needs elan (https://github.com/leanprover/elan); downloads the Mathlib cache (several GB)
lake exe cache get
lake build
lake env lean validation/Axioms.lean
lake env leanchecker A202865.Proof
lake env lean validation/DataCheck.lean
python3 validation/brute_force.py
gcc -O2 -o parent_table validation/parent_table.c && ./parent_table   # about 2 minutes
```

Lean `v4.33.1`, Mathlib tag `v4.33.1` (commit `0df444a3`), the versions pinned by Left to Solve.

## Prior work

The OEIS entry lists the formulas only as "Empirical" (Hardin) and "Conjectures" (Barker). No proof was found
in the entry, its edit history, the parent table A202864 and its sibling rows, or the literature on contingency
tables with bounded entries. This is a targeted search, not an exhaustive survey.

## Credit and license

Conjectures: R. H. Hardin and Colin Barker (OEIS). Proof: [@mt211211](https://github.com/mt211211), written with
Claude Code (model claude-opus-5-5).

The Lean code is under the Apache License 2.0 (see [`LICENSE`](LICENSE)). Text quoted from the OEIS entry, in the
docstring of `Statement.lean`, is © The OEIS Foundation, under CC BY-SA 4.0.
