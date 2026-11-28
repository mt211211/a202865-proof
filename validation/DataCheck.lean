import A202865.Statement

open OMA.S_oeis_a202865

-- The Lean definition, evaluated by the kernel, reproduces the OEIS terms.
example : a 0 = 0 := by decide +kernel
example : a 1 = 2 := by decide +kernel
set_option maxRecDepth 100000 in
example : a 2 = 42 := by decide +kernel
