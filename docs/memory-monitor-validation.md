# Memory Monitor Validation

## Test Environment

- Operating System: Ubuntu 24.04 (Docker)
- Architecture: ARM64
- Total Memory: 7.65 GiB
- C++ Standard: C++17
- Data Source: /proc/meminfo

## Test Methodology

1. Read memory statistics from /proc/meminfo.
2. Calculate memory utilization independently using awk.
3. Record baseline memory utilization.
4. Allocate 256 MiB using a temporary C++ program.
5. Measure memory utilization during allocation.
6. Terminate the program and verify memory release.

## Test Results

| Scenario         | Used Memory | Utilization |
| ---------------- | ----------- | ----------- |
| Baseline         | 0.46 GiB    | 5.98%       |
| Under allocation | 0.71 GiB    | 9.23%       |
| After release    | 0.47 GiB    | 6.17%       |

## Accuracy Analysis

- Expected utilization increase: approximately 3.27 pp
- Measured utilization increase: 3.25 pp
- Absolute difference: approximately 0.02 pp

## Conclusion

The memory monitoring module successfully detects
memory allocation and release using Linux kernel
statistics from /proc/meminfo.

The module reports Linux VM-level memory statistics.
Container-specific resource monitoring using cgroups
will be implemented in a future development stage.

Automated unit tests and additional edge-case testing
remain future work.
