#!/usr/bin/env bash
set -euo pipefail
exe=${1:-./build/gemm}
"$exe" serial 7 9 5 1 3
"$exe" omp 7 9 5 2 3
mpirun -np 3 "$exe" mpi 7 9 5 1 3
mpirun -np 3 "$exe" hybrid 7 9 5 2 3
mpirun -np 4 "$exe" hybrid 2 9 5 2 3
