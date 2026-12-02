#!/usr/bin/env bash
#SBATCH --nodes=2
#SBATCH --ntasks-per-node=2
#SBATCH --cpus-per-task=4
#SBATCH --time=00:10:00
set -euo pipefail
export OMP_PLACES=cores
export OMP_PROC_BIND=close
srun ./build/gemm hybrid 2048 2048 2048 "$SLURM_CPUS_PER_TASK" 32
