# Universal Bounds for the Ratio of the First Two Eigenvalues of Restricted Fractional Laplacians

Michaël Perreault

Version 1.0.1, 2026-12-25.

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25619367.svg)](https://doi.org/10.5281/zenodo.25619367)

A published universal inequality for the eigenvalues of the restricted fractional Laplacian fails on every bounded open set in dimension one at order 1/2, and on the unit ball in dimensions two and four for ranges of small orders. A corrected universal bound on the ratio of the first two eigenvalues holds for every real order s > 0 with 2s + n > 2.

## Main Result

Let 0 < λ₁ ≤ λ₂ be the first two eigenvalues of the restricted fractional Laplacian of order s on a bounded open set in Rⁿ.

- The inequality λ₂/λ₁ ≤ 1 + 4s(n + 2s − 2)/n², which follows from a published theorem for a range of orders that includes s = 1/m with m ≥ 2, fails for n = 1 and s = 1/2 on every such set. On the unit ball it fails for n = 2 and 0 < s ≤ 3/5, and for n = 4 and 0 < s ≤ 1/3.
- For every real s > 0 with 2s + n > 2, λ₂/λ₁ ≤ 1 + s(2s + n − 2)/(β E(β)). Here E(β) is the lowest eigenvalue of −Δ + |x|²ˢ − β|x|²ˢ⁻² on Rⁿ, and β > 0 is any number with E(β) > 0. For s = 1/2 and n ≥ 2 a universal bound (n + 1)/(n − 1) was already known, by Harrell and Yildirim Yolcu (2009); with a suitable β the new bound is strictly smaller there.
- For s = 5/2, 3, 4 and n = 2, 3, 4 the paper gives nine explicit rational bounds of this kind.
- For every real s ≥ 1 the older inequality is correct, and the new bound with the best β is never weaker.

The result in dimension one is proved by hand. The results on the ball and the nine explicit bounds use certified integer interval arithmetic.

## Repository Contents

- `fractional-laplacian-eigenvalue-ratios.pdf`: the paper
- `paper.md`: its source
- `intro/`: an introduction in words, as PDF and source
- `code/`: the certifier in C, an independent recheck in Python, and their expected outputs
- `figures/`: the figures and the scripts that draw them
- `PROVENANCE.md`: how and when the work was done and checked

## Verification

```bash
python3 code/run_all.py
```

This needs Python 3 with SymPy, GCC and objdump, and takes under a minute. It compiles the certifier at two optimization levels, compares both outputs with `code/expected_output.txt`, and runs the independent recheck. The last line is `ALL PASS`.

## License

Research manuscripts and figures: CC BY 4.0 (`LICENSE-paper.md`).
Verification scripts and programs: MIT (`LICENSE`).
