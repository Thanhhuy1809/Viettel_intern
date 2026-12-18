# gem5 RISC-V Performance Comparison

| Benchmark | CPU | Instructions | Cycles | IPC | Simulation time (s) | L1D misses | L1D miss rate |
|---|---|---:|---:|---:|---:|---:|---:|
| Matrix Multiplication | TimingSimpleCPU | 7291341 | 10080425 | 0.723317 | 0.010080 | 1381 | 0.0513% |
| Matrix Multiplication | MinorCPU | 7291341 | 6643811 | 1.097464 | 0.006644 | 1464 | 0.0540% |
| Merge Sort | TimingSimpleCPU | 3637330 | 5563682 | 0.653763 | 0.005564 | 12900 | 1.7916% |
| Merge Sort | MinorCPU | 3637330 | 3964185 | 0.917548 | 0.003964 | 12352 | 1.7129% |
| XOR Encryption | TimingSimpleCPU | 78652912 | 123986587 | 0.634366 | 0.123987 | 2040 | 0.0162% |
| XOR Encryption | MinorCPU | 78652912 | 70479630 | 1.115967 | 0.070480 | 2354 | 0.0187% |

## MinorCPU comparison

| Benchmark | IPC improvement | Cycle reduction |
|---|---:|---:|
| Matrix Multiplication | 51.73% | 34.09% |
| Merge Sort | 40.35% | 28.75% |
| XOR Encryption | 75.92% | 43.16% |

## Notes

- Both CPU models use the same benchmark executable.
- CPU frequency: 1 GHz.
- L1 Instruction Cache: 32 KiB.
- L1 Data Cache: 32 KiB.
- L2 Cache: 256 KiB.
- Memory: SingleChannelDDR3_1600, 512 MiB address range.
- Cache miss rates are based on demand accesses.
- Host execution time is the real time taken by gem5 on the host machine.
