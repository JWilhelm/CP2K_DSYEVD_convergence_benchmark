# LAPACK DSYEVD does not converge for a valid matrix: AUTO_RI of InP

Test cases for a CP2K pull request. CP2K stopped with "The matrix diagonalization with dsyevd failed" while it generated the automatic RI basis of InP. The matrix is correct; the LAPACK routine DLAED4, called by DSYEVD, does not converge within its 30 iterations ([Reference-LAPACK issue 1166](https://github.com/Reference-LAPACK/lapack/issues/1166)). OpenBLAS 0.3.32 contains a correction, and DSYEVD is right for the InP matrix with it; this does not show that DSYEVD converges for every matrix. With the pull request, AUTO_RI always uses DSYEV.

- `matrix/`: the 29 x 29 matrix G of `order_unseen_directions` (`src/auto_ri_basis_optimization.F`) for three distributions of the same InP calculation (`inp_<MPI ranks>x<OpenMP threads>`). Format: number of rows as 8-byte integer, then the elements as 8-byte real numbers.
- `scripts/`: `dsyevd_save_failing_matrix.c` (library for LD_PRELOAD that saves the matrices), `replay_dsyevd.c` (diagonalizes a saved matrix with DSYEVD and DSYEV), `time_dsyev.c` (library for LD_PRELOAD that measures the time of DSYEV and DSYEVD), `failure_rate.c`, `compare.py`, `run_layout.sh`.
- `inputs/`: the 20 crystals. The runs start from a converged PBE calculation of the same crystal (inputs `PBE_*.inp`).
- `outputs/master/`, `outputs/pull_request/`: CP2K master of 26 December 2026 (commit 865665f), without and with `auto_ri_dsyev.patch`, OpenBLAS 0.3.30.

## The saved matrix without CP2K

The matrix is finite and exactly symmetric, eigenvalues from 8.85 to 197.2, smallest difference of two eigenvalues 1.3e-11. Residual: largest element of AV - VE.

| LAPACK library | DSYEVD | Residual of DSYEV |
|---|---|---|
| OpenBLAS 0.3.24, 0.3.27, 0.3.29, 0.3.30, 0.3.31 | fails, info = 59 | 1e-13 |
| AOCL 5.2 | fails, info = 59 | 7e-14 |
| OpenBLAS 0.3.32 | correct, residual 1e-13 | 1e-13 |
| MKL 2025.3 | correct, residual 1e-13 | 1e-13 |

`failure_rate.c` changes every element by a random relative amount of up to 1e-15 and repeats this 10000 times. With OpenBLAS 0.3.30, DSYEVD fails for the matrix of 2 x 8 in 10000 of 10000 cases and for the matrices of 1 x 8 and 2 x 4 in none; with 0.3.32 it never fails. The matrices of the three distributions have the same eigenvalues within 1.3e-6, but different elements, because almost equal eigenvalues of an earlier diagonalization give arbitrarily rotated eigenvectors.

## Crystals

Set: all 20 crystals of a lattice-constant study with TZVP-MOLOPT-PBE0-GTH and the ADMM basis admm-tzp, HSE06 with RI-RS Hartree-Fock exchange, `6x6x6` k-points; none was removed. The two times are the sum over all diagonalizations of these routines in one run on a node shared with other runs of this test; single values scatter. Total energies in Ha.

| Crystal | Current CP2K master, 2 x 8 | This pull request, 2 x 8 | 1 x 8 | 2 x 4 | Time of DSYEVD, current CP2K master, 1 x 8 (s) | Time of DSYEV, this pull request, 1 x 8 (s) | Largest difference |
|---|---|---|---|---|---|---|---|
| AlAs | -8.445456118 | -8.445456118 | -8.445456118 | -8.445456118 | 0.027 | 0.016 | 0e+00 |
| AlP | -8.731053155 | -8.731053155 | -8.731053155 | -8.731053155 | 0.011 | 0.034 | 0e+00 |
| AlSb | -7.647870500 | -7.647870500 | -7.647870500 | -7.647870500 | 0.006 | 0.023 | 0e+00 |
| BN | -12.872293841 | -12.872293841 | -12.872293841 | -12.872293841 | 0.014 | 0.059 | 0e+00 |
| BP | -9.469884891 | -9.469884891 | -9.469884891 | -9.469884891 | 0.011 | 0.007 | 0e+00 |
| C | -11.388901705 | -11.388901705 | -11.388901705 | -11.388901705 | 0.005 | 0.006 | 0e+00 |
| CdTe | -54.991620609 | -54.991620609 | -54.991620609 | -54.991620609 | 0.076 | 0.038 | 0e+00 |
| GaAs | -81.697830011 | -81.697830011 | -81.697830020 | -81.697830030 | 0.030 | 0.044 | 2e-08 |
| GaN | -85.323880997 | -85.323880997 | -85.323880997 | -85.323880997 | 0.014 | 0.028 | 0e+00 |
| GaP | -81.979552838 | -81.979552838 | -81.979552839 | -81.979552841 | 0.019 | 0.174 | 3e-09 |
| GaSb | -80.909464782 | -80.909464782 | -80.909464781 | -80.909464781 | 0.081 | 0.068 | 1e-09 |
| InP | stops | -63.464397052 | -63.464397052 | -63.464397052 | 0.013 | 0.038 | 0e+00 |
| LiF | -31.832151242 | -31.832151242 | -31.832151242 | -31.832151242 | 0.012 | 0.003 | 0e+00 |
| MgO | -79.530563250 | -79.530563250 | -79.530563250 | -79.530563250 | 0.007 | 0.013 | 0e+00 |
| MgS | -73.708318593 | -73.708318593 | -73.708318593 | -73.708318592 | 0.005 | 0.011 | 1e-09 |
| NaCl | -63.165497838 | -63.165497838 | -63.165497838 | -63.165497838 | 0.008 | 0.009 | 0e+00 |
| Si | -7.886483225 | -7.886483225 | -7.886483225 | -7.886483225 | 0.003 | 0.003 | 0e+00 |
| SiC | -9.660072827 | -9.660072827 | -9.660072827 | -9.660072827 | 0.003 | 0.003 | 0e+00 |
| ZnSe | -70.730413085 | -70.730413085 | -70.730413085 | -70.730413085 | 0.009 | 0.020 | 0e+00 |
| ZnTe | -69.452703728 | -69.452703728 | -69.452703728 | -69.452703728 | 0.008 | 0.017 | 0e+00 |

Runs that finish: current CP2K master 19 of 20 (2 x 8); this pull request 20 of 20 (2 x 8), 20 of 20 (1 x 8), 20 of 20 (2 x 4). Largest energy difference between the runs of one crystal: 2e-08 Ha.

0e+00: the energies agree in all printed digits (1e-9 Ha). InP was also calculated with 4 x 4 (`outputs/*/InP_4x4`), and with the current CP2K master with 1 x 8 and 2 x 4 (`outputs/master/InP_*`): -63.464397052 Ha in all these runs.

Table: `python3 scripts/table.py`.
