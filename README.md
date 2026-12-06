# Distributed Computing — Hybrid MPI + OpenMP GEMM

**C++17 | High-performance computing | Distributed memory | Shared-memory parallelism**

A matrix multiplication experimentation suite comparing serial, OpenMP, MPI and hybrid execution. The goal is to study cache locality, communication overhead and scalability using reproducible workloads.

![Hybrid system architecture](docs/architecture.svg)

## Motivation

I wanted to understand how computation scales beyond a single CPU socket by combining thread-level and process-level parallelism.

## Problem Statement

Distributed GEMM must balance local computation against data distribution, synchronization and communication costs.

## Project Objectives

Explore MPI row partitioning, OpenMP scheduling, cache blocking and the scalability limits of replicated operands.

## Design

For A[M,K] and B[K,N], compute C[M,N]. MPI partitions rows of A across ranks, broadcasts B and gathers the resulting rows of C. Within each rank, OpenMP distributes independent output row tiles across threads. The innermost SIMD loop traverses contiguous columns.

![Uneven row partition](docs/partition.svg)

| Mode | MPI ranks | OpenMP threads | Kernel |
|---|---|---|---|
| serial | 1 | 1 | Scalar i-j-k reference |
| omp | 1 | configurable | Blocked GEMM |
| mpi | configurable | 1 | Distributed blocked GEMM |
| hybrid | configurable | configurable | Distributed threaded blocked GEMM |

## Optimization strategy

- Contiguous row-major storage and i-k-j traversal improve spatial locality.
- Cache blocking limits working-set size; tile dimensions are configurable.
- Static OpenMP scheduling assigns disjoint row blocks, avoiding output races.
- Scatterv and Gatherv support uneven and empty partitions.
- A single Bcast replicates B; no MPI communication occurs inside the GEMM loop.
- MPI_THREAD_FUNNELED keeps MPI calls on the initializing thread.

The replicated B and root gathering simplify the design but limit memory scalability. No communication/computation overlap is implemented.

## Build and test

Requires CMake, a C++17 compiler, MPI and OpenMP.

```bash
git clone https://github.com/Skanda-Mandya-Kumar/Distributed_Computing.git
cd Distributed_Computing
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
bash tests/smoke.sh
```

## Run experiments

```bash
./build/gemm serial 512 512 512 1 32
./build/gemm omp 512 512 512 4 32
mpirun -np 4 ./build/gemm mpi 512 512 512 1 32
mpirun -np 2 ./build/gemm hybrid 512 512 512 2 32
```

Arguments: mode M N K threads tile. Each run emits CSV timing, throughput and sampled numerical error.

```bash
python3 scripts/sweep.py benchmarks/strong.csv > results/strong.csv
python3 scripts/scaling.py < results/strong.csv
python3 scripts/sweep.py benchmarks/weak.csv > results/weak.csv
python3 scripts/weak.py < results/weak.csv
```

Strong scaling fixes the global workload; weak scaling fixes rows per rank. Speedup = serial time / parallel time. Efficiency = speedup / (ranks × requested threads). GFLOPS = 2MNK / elapsed seconds / 1e9. Rank count does not establish physical node count; record host placement. An example [Slurm script](scripts/slurm.sh) supports cluster experiments.

## Technical documentation

| Topic | Guide |
|---|---|
| MPI collectives | [MPI](docs/mpi.md) |
| Threading and SIMD | [OpenMP](docs/openmp.md) |
| Cache blocking | [Memory locality](docs/cache.md) |
| Communication overhead | [Communication](docs/communication.md) |
| Scaling | [Strong and weak scaling](docs/scaling.md) |
| NUMA and affinity | [NUMA](docs/numa.md) |
| Timing methodology | [Timing](docs/timing.md) |
| Correctness | [Verification](docs/verification.md) |

## Layout

```text
src/          MPI orchestration and benchmark driver
include/      Matrix storage, kernels, partitioning and validation
tests/        Unit and integration tests
benchmarks/   Strong, weak, tile and rectangular workloads
scripts/      Sweep, analysis and cluster launch tools
docs/         Architecture diagrams and technical guides
results/      Local experiment outputs
```

## Status

Implementation and experiment infrastructure are provided. Compilation, regression execution and multi-node scaling have not yet been verified. No measured speedups are claimed. Matrix multiplication is implemented; LU decomposition and 2D distributed GEMM are outside the current scope. See [limitations](docs/limitations.md) and [references](docs/references.md).
