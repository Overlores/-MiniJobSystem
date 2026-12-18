Mini Job System v0.4
An educational multithreaded job execution and performance benchmarking system written in C++23.
Project Overview
Mini Job System explores multithreading, synchronization, task management, exception handling, and performance optimization in modern C++. Its main objective is to understand when parallel execution improves performance and when its overhead outweighs its benefits.

Monte Carlo simulations provide the computational workload for comparing sequential and parallel execution.
Features
- Sequential and multithreaded job execution.
- Custom thread pool with a thread-safe job queue and result storage.
- Dynamic task submission and job status tracking.
- Exception handling and graceful thread pool shutdown.
- Standard and custom benchmarks with configurable workload and thread count.
- Repeated measurements with minimum, maximum, and average execution times.
- Speedup and parallel efficiency calculation.
- In-memory benchmark statistics storage and console output.
- CSV export, interactive console menu, and automated tests.
Technologies
- C++23 and C++ modules.
- C++ Standard Library, including std::jthread, std::stop_token, std::mutex, std::condition_variable, and std::atomic.
- std::unique_ptr, std::optional, std::variant, and standard containers.
- std::chrono, std::filesystem, std::ifstream, and std::ofstream.
Development Environment
- Windows 11
- Visual Studio Community 2026
- MSVC compiler
- x64 architecture
Architecture
Component	Responsibility
Job	Base job abstraction and status management
MonteCarloJob	Monte Carlo computational workload
ThreadPool	Parallel job execution and synchronization
JobSystem	Job execution management
ResultStorage	Thread-safe storage of job results
BenchMark	Sequential and parallel performance measurements
BenchmarkAnalysis	Statistical analysis and performance metrics
BenchMarkRunner	Standard and custom benchmark execution
BenchMarkStore	Storage of benchmark statistics
BenchmarkExporter	CSV export of benchmark results
Menu	Interactive console interface
Test modules	Automated verification of system components
Application Menu
===== MINI JOB SYSTEM v0.4 =====
1. Run standard benchmark
2. Run custom benchmark
3. View benchmark results
4. Export results to CSV
5. Run tests
0. Exit
Performance Metrics
The system reports minimum, maximum, and average execution times. Based on average execution times, it calculates:
- Speedup: S = T_seq / T_par
- Parallel efficiency: E = (S / P) * 100%
Here, T_seq is the average sequential execution time, T_par is the average parallel execution time, and P is the number of worker threads.

A thread count of zero represents sequential execution.
CSV Export
Benchmark statistics can be exported to benchmark.csv in the application's current working directory. Repeated exports replace the previous file contents.

The file contains the following columns:
tasks,threads,trials,measurements,min_time_sec,max_time_sec,avg_time_sec,speedup,efficiency_percent
Execution times are measured in seconds. Speedup and efficiency fields are empty for sequential execution.
Testing
The menu provides six groups of automated tests covering benchmark analysis, benchmark execution, statistics, multithreading, benchmark storage, and CSV export.

The CSV exporter has five dedicated tests:
1. Empty benchmark results.
2. Successful file creation.
3. CSV content validation.
4. File overwrite validation.
5. Invalid output path handling.
All six test groups passed in both tested configurations:
Configuration	Result
Release x64	PASS
Debug x64	PASS
Select option 5 in the application menu to run the tests.
Version History
v0.1 - Sequential Job System
- Basic job architecture.
- Monte Carlo task implementation.
- Sequential task execution.
- Job status management.
- Result storage.
v0.2 - Multithreaded Job System
- Custom thread pool.
- Thread synchronization.
- Thread-safe task queue.
- Dynamic job distribution.
- Exception handling.
- Critical error handling.
- Graceful shutdown.
- Functional testing.
v0.3 - Performance Benchmarking
- Sequential and parallel performance comparison.
- Multiple workload configurations.
- Repeated performance measurements.
- Statistical analysis.
- Speedup calculation.
- Parallel efficiency calculation.
- Oversubscription research.
- Extended testing.
v0.4 - Benchmark Management and CSV Export
- Interactive console menu.
- Standard and custom benchmark modes.
- Benchmark statistics storage and result viewing.
- CSV export.
- Input validation and file operation error handling.
- Dedicated benchmark storage and CSV exporter tests.
- Regression testing in Debug and Release configurations.
Build and Run
1. Open the project solution in Visual Studio.
2. Ensure C++23 language features and standard library modules are enabled.
3. Select Release x64.
4. Build the solution.
5. Run the application.
Release is recommended for performance measurements. Debug is recommended for development and debugging.
Performance Research
See [BENCHMARK.md](BENCHMARK.md) for benchmark methodology, experimental results, performance analysis, and conclusions.
Known Limitations
- This is an educational project, not a production-ready job scheduling library.
- Performance depends on hardware, compiler optimization, workload size, and system load.
- Large custom workloads may require significant execution time and resources.
- The project has been tested on Windows using MSVC; other platforms and compilers have not been verified.
Project Status
Current version: v0.4

Status: Completed educational project.
Author
Overlores