# Mini Job System — Performance Benchmark v0.3

## 1. Research Objective

The objective of this research is to investigate the
performance of sequential and multithreaded task
execution using the Mini Job System.

The research focuses on:

- Multithreading overhead.
- Performance scalability.
- Parallel execution efficiency.
- Computational workload.
- Thread oversubscription.
- The relationship between worker count and execution time.

## 2. Test Environment

| Component | Specification |
|---|---|
| CPU | AMD Ryzen 5 7600X |
| Physical cores | 6 |
| Logical processors | 12 |
| RAM | 32 GB DDR5 |
| Operating system | Windows 11 25H2 |
| IDE | Visual Studio Community 2026 |
| Compiler | MSVC |
| C++ standard | C++23 |
| Build configuration | Release x64 |
| Timing mechanism | `std::chrono::steady_clock` |

## 3. Methodology

Each benchmark configuration consists of 100 independent
Monte Carlo tasks for estimating the value of Pi.

Three computational workload levels were selected:

| Workload | Iterations per task |
|---|---:|
| Light | 100 |
| Medium | 100,000 |
| Heavy | 1,000,000 |

### 3.1. Primary Experiment

- Worker configurations: 0, 1, 2, 4, 6, 12.
- Measurements per configuration: 30.
- Independent benchmark runs: 3.
- Configurations per run: 18.
- Total measurements: 1,620.
- Total executed tasks: 162,000.

A configuration with zero worker threads represents
direct sequential execution on the main thread.

### 3.2. Oversubscription Experiment

Additional worker configurations were introduced
to investigate the effects of exceeding the number
of available logical processors.

- Worker configurations: 0, 1, 2, 4, 6, 12, 16, 24, 48.
- Measurements per configuration: 30.
- Independent benchmark runs: 1.
- Total configurations: 27.
- Total measurements: 810.
- Total executed tasks: 81,000.

### 3.3. Total Experimental Workload

| Metric | Total |
|---|---:|
| Benchmark runs | 4 |
| Measurements | 2,430 |
| Executed tasks | 243,000 |
| Monte Carlo iterations | 89,108,100,000 |

These totals exclude preliminary experiments
and functional tests.

### 3.4. Timing Boundaries

Sequential measurements include task construction,
execution, and result aggregation.

Thread pool measurements include task submission,
execution, synchronization, result retrieval,
validation, and aggregation.

Thread pool construction and shutdown are excluded
from the measured execution time.

## 4. Performance Metrics

### 4.1. Execution Time

The benchmark calculates:

- Minimum execution time.
- Maximum execution time.
- Average execution time.

### 4.2. Speedup

$$
S = \frac{T_{seq}}{T_{pool}}
$$

Where:

- S is the speedup factor.
- T_seq is the average sequential execution time.
- T_pool is the average thread pool execution time.

A speedup greater than 1 indicates an improvement
over direct sequential execution.

### 4.3. Parallel Efficiency

$$
E = \frac{S}{N} \times 100\%
$$

Where:

- E is parallel efficiency.
- S is the speedup factor.
- N is the number of worker threads.

Parallel efficiency is not a direct measurement
of CPU utilization.

## 5. Primary Experiment Results

The following results combine three benchmark runs,
providing 90 measurements per configuration.

### 5.1. Average Execution Time

All execution times are expressed in milliseconds.

| Workers | Light | Medium | Heavy |
|---:|---:|---:|---:|
| 0 | 0.09917 | 46.450 | 488.153 |
| 1 | 0.15630 | 47.982 | 516.353 |
| 2 | 0.10314 | 26.628 | 259.728 |
| 4 | 0.08409 | 14.096 | 144.854 |
| 6 | 0.07797 | 10.966 | 108.469 |
| 12 | 0.08408 | 8.528 | 85.252 |

### 5.2. Speedup

Speedup is calculated using the combined average
execution times of the three benchmark runs.

| Workers | Light | Medium | Heavy |
|---:|---:|---:|---:|
| 1 | 0.63 | 0.97 | 0.95 |
| 2 | 0.96 | 1.74 | 1.88 |
| 4 | 1.18 | 3.30 | 3.37 |
| 6 | 1.27 | 4.24 | 4.50 |
| 12 | 1.18 | 5.45 | 5.73 |

### 5.3. Parallel Efficiency

All values are expressed as percentages.

| Workers | Light | Medium | Heavy |
|---:|---:|---:|---:|
| 1 | 63.45% | 96.81% | 94.54% |
| 2 | 48.08% | 87.22% | 93.97% |
| 4 | 29.48% | 82.38% | 84.25% |
| 6 | 21.20% | 70.60% | 75.01% |
| 12 | 9.83% | 45.39% | 47.72% |

### 5.4. Observations

- Light workloads demonstrate limited benefits
  from multithreading.
- A single worker introduces additional overhead
  compared with direct sequential execution.
- Medium and heavy workloads benefit significantly
  from parallel execution.
- Increasing the number of workers does not guarantee
  proportional performance improvements.
- Parallel efficiency generally decreases as the
  number of workers increases.

## 6. Oversubscription Experiment Results

### 6.1. Speedup

| Workers | Light | Medium | Heavy |
|---:|---:|---:|---:|
| 1 | 0.57 | 1.00 | 1.01 |
| 2 | 0.84 | 1.89 | 1.93 |
| 4 | 0.35 | 3.19 | 4.14 |
| 6 | 1.25 | 5.96 | 4.84 |
| 12 | 1.08 | 6.09 | 6.59 |
| 16 | 0.65 | 6.69 | 6.72 |
| 24 | 0.50 | 7.06 | 6.85 |
| 48 | 0.48 | 7.10 | 6.80 |

### 6.2. Heavy Workload Analysis

| Workers | Average time (ms) | Efficiency |
|---:|---:|---:|
| 6 | 119.748 | 80.63% |
| 12 | 87.856 | 54.95% |
| 16 | 86.157 | 42.03% |
| 24 | 84.567 | 28.54% |
| 48 | 85.167 | 14.17% |

### 6.3. Observations

The initial hypothesis suggested that exceeding
the number of available logical processors would
reduce performance.

The experimental results partially contradicted
this hypothesis.

Heavy workloads demonstrated a small performance
improvement beyond 12 workers, while light workloads
experienced significant performance degradation.

Increasing the worker count from 12 to 48 improved
heavy workload performance by approximately 3.2%,
while parallel efficiency decreased substantially.

However, these results originate from a single
extended benchmark run and require additional
measurements before stronger conclusions can be made.

## 7. Multithreading Overhead

Potential sources of overhead in the Mini Job System
include:

- Dynamic memory allocation.
- Task queue management.
- Mutex acquisition and release.
- Condition variable notifications.
- Worker thread wake-up.
- Result storage synchronization.
- Operating system scheduling.
- Context switching.
- Competition for shared processor resources.

When computational tasks are small, organizational
overhead may outweigh the benefits of parallelism.

As the amount of useful computation increases,
overhead can represent a smaller proportion of
the total execution time.

The benchmark does not isolate the individual
cost of each overhead source.

## 8. Research Limitations

- All experiments were conducted on a single computer.
- Only Monte Carlo computational tasks were examined.
- Thread pool construction and shutdown were excluded
  from execution time measurements.
- The oversubscription experiment was conducted once.
- CPU temperatures and operating frequencies were
  not systematically recorded.
- Context switches and hardware performance counters
  were not measured.
- Sequential and thread pool execution paths include
  different organizational operations.
- Benchmark configurations were executed in a fixed order.
- Individual timing samples were not retained for
  further statistical analysis.

The results should not be considered universally
applicable to other hardware configurations,
workloads, or thread pool implementations.

## 9. Engineering Decision

For heavy computational workloads on the tested
hardware, 12 worker threads were selected as a
reasonable compromise between performance and
parallel efficiency.

Increasing the worker count beyond 12 demonstrated
limited additional performance benefits and
substantially lower parallel efficiency.

This decision is specific to the tested system
and does not establish a universally optimal
number of worker threads.

## 10. Conclusion

The experimental research demonstrated that:

1. Multithreading is beneficial when sufficient
   parallelizable computational work exists to
   compensate for its overhead.

2. Multithreading may reduce performance when
   organizational overhead outweighs the benefits
   of parallel execution.

3. Increasing the number of software threads does
   not increase the number of physical processor
   cores or guarantee proportional speedup.

4. Performance depends on hardware configuration,
   workload characteristics, synchronization,
   and implementation details.

5. Multiple benchmark runs are necessary to evaluate
   measurement variability and support informed
   engineering decisions.

6. Oversubscription does not necessarily reduce
   performance in every configuration, but its
   benefits may become limited.

The primary educational objective of the Mini Job
System v0.3 was achieved through practical
implementation, experimentation, and analysis.

## 11. Author

Overlores

Research completed: December 11, 2026.


