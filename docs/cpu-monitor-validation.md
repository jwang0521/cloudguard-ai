# CPU Monitor Validation

## Test Environment

- Operating System: Ubuntu 24.04 (Docker)
- Architecture: ARM64 (aarch64)
- Logical CPUs: 8
- Compiler: GCC 13.3.0
- C++ Standard: C++17
- Sampling Interval: 1 second

## Test Methodology

1. Collect five baseline CPU utilization samples.
2. Generate a single CPU-intensive background process.
3. Collect five CPU utilization samples under load.
4. Terminate the background process.
5. Verify that CPU utilization returns to baseline.

## Test Results

| Scenario            | Expected | Measured | Status |
| ------------------- | -------- | -------- | ------ |
| Idle                | Near 0%  | 0.024%   | PASS   |
| Single CPU workload | 12.50%   | 12.482%  | PASS   |
| After workload      | Near 0%  | 0.00%    | PASS   |

## Conclusion

The CPU monitoring module successfully detects changes
in aggregate CPU utilization by sampling Linux kernel
statistics from /proc/stat.

The measured utilization under a single CPU workload
is consistent with the theoretical utilization of
an eight-CPU environment.

Additional unit tests and edge-case validation
will be implemented in future development stages.
