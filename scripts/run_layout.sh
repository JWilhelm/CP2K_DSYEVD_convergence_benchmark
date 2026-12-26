#!/bin/bash
# run_layout.sh <input> <new run folder> <MPI ranks> <OpenMP threads> <folder of cp2k.psmp> : one CP2K run with the dsyevd wrapper
# gcc -O2 -shared -fPIC dsyevd_save_failing_matrix.c -o libsave.so -ldl -lm
S=$(cd "$(dirname "$0")" && pwd); I=$(realpath $1); mkdir -p $2 && cd $2 || exit 1
sed "s#RESTART_FILE_NAME #RESTART_FILE_NAME $(dirname $I)/#" $I > r.inp   # restart of the PBE run in the folder of the input
export OMP_NUM_THREADS=$4 OPENBLAS_NUM_THREADS=1 OMP_STACKSIZE=256M
mpirun --bind-to none -n $3 -x LD_PRELOAD=$S/libsave.so $5/cp2k.psmp -i r.inp > r.out 2> r.err
