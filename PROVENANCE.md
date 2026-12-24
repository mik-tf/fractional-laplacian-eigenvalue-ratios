# Provenance of "Universal Bounds for the Ratio of the First Two Eigenvalues of Restricted Fractional Laplacians"

This file records when the work was done, how it was checked, and who is responsible for it.

## Timeline

| Date | Step | Commit |
|---|---|---|
| 2026-12-24 | Counterexamples to the fractional bound, and first certified values of the corrected bound at order 3 | `ff044275` |
| 2026-12-24 | Complete proofs of the counterexamples and of the universal bound | `14d5090b` |
| 2026-12-24 | Paper version 1.0, introduction, figures, literature check and news check | `377cfdc7` |
| 2026-12-24 | Corrections after the first referee report: overflow checks on additions in the certifier, a fuller account of the failed step, attributions and wording | `52dc2e9f` |
| 2026-12-24 | Earlier bound of Harrell and Yildirim Yolcu cited, with a proof that the new bound is smaller at order 1/2 | `49ebba7d` |
| 2026-12-24 | Sentence introducing the table of certified values added to the paper | `eef2d876` |
| 2026-12-24 | Independent Half-2 referee review (`ACCEPT`, `8.8/10`) and companion introduction polish with fresh writing review (`9/9` pass) | `9d7aebb7` |

## What was computed, and where it is recorded

The paper's section "Code and data" lists the programs. The output of the integer certifier `code/eig_ratio_certifier.c` is in `code/expected_output.txt`. The output of the second implementation `code/crosscheck_sturm.py` is in `code/expected_crosscheck.txt`. The command `python3 code/run_all.py` rebuilds the certifier with and without optimization, compares both outputs with the recorded one, and runs the second implementation.

The checks of the text were made by AI referees. No human referee has read the paper.

## SHA-256 Checksums

| File | SHA-256 |
|---|---|
| `code/eig_ratio_certifier.c` | `8c42a396bee144893686dd3159f892615b29baebbe1e2684c4239adc71d08bde` |
| `code/expected_output.txt` | `de6fbbe1fd7ef936e95ced2036d65686c7f359907f2a013f6d2e885acd8f8d57` |
| `code/crosscheck_sturm.py` | `bc521cbb5b6040192f014db1e26c3af867dc4d3494c24346e9985966ad51a17e` |
| `code/expected_crosscheck.txt` | `2c8c304eb558ce950b8168ad1a3be6a8c4389a33be1e627393a938cf18201420` |
| `code/replay_check.sh` | `3f5fef3be3c7db40c7b7c045412cc074f37d079d97e330bd6c15d12e9d425e3d` |
| `code/replay_record.txt` | `eae9fb4cc391d26fe85298d05750919368ee4eaedb389568b1b79a41fadbf6ec` |

## Authorship

Michaël Perreault (ORCID 0009-0003-0017-7658) is the sole author. The author approved the theorem statement and gave consent to publication on 2026-12-24 (recorded at 2026-12-24T18:41:01Z). AI tools were used as stated in the section "Use of AI" of the paper. AI is never an author. The decision to publish is the author's.

## Facts no committed file gives

The commit ids above are from the private working repository. They do not resolve in the public repository, which starts from a single commit.
