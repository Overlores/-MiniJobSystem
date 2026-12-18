export module BenchMarkRunner;


import BenchmarkTypes;

import BenchMark;

import std;

import BenchmarkAnalysis;

export std::vector<BenchMarkResult> results(std::size_t replays) {

	if (replays == 0 ) {
		throw std::invalid_argument("Repeat count must be greater than zero:(\n");
	}

	constexpr std::array<std::size_t, 9> ar1{0,1,2,4,6,12,16,24,48};
	constexpr std::array<std::uint64_t, 3> ar2{100,100000,1000000};
	std::vector<BenchMarkResult> container;
	std::size_t reserves = ar1.size() * ar2.size() * replays;
	container.reserve(reserves);
	BenchMark benchs;
	for (const std::size_t & threads : ar1) {
		for (const std::uint64_t & trials : ar2) {
			for (std::size_t i = 0; i < replays; i++) {
				
					BenchMarkConfig config;
					config.threads = threads;
					config.tasks = 100;
					config.initialTests = trials;

					BenchMarkResult results = benchs.Bench(config);

					container.push_back(results);
				
			}
		}
	}


	return	container;

}

export void PrintBenchmarkResults(const std::vector<BenchMarkStatistics>& statistics) {
	BenchmarkAnalyz analyzi;
	const auto maping = analyzi.BenchSequentialMap(statistics);
	
	

	for (const BenchMarkStatistics& it : statistics) {

		std::cout << "Tasks configuration: " << it.config.tasks << " | Size Threads: " << it.config.threads;
		std::cout << " | Initial Tests: " << it.config.initialTests << " | Measurements: " << it.measurements;
		std::cout << " | Min time: " << it.minTime.count() << "sec" << " | Max time: " << it.maxTime.count() << "sec" << " | Average time: " << it.averageTime.count() << "sec";

		if (it.config.threads != 0) {
			auto results = analyzi.TaskCalculation(
				maping.at({ it.config.tasks, it.config.initialTests }), it);
			std::cout << " | Results S: " << results.S << " | Results E: " << results.E << "%" << '\n';

		}
		else {
			std::cout << " | Results S: N/A | Results E: N/A " << '\n';
		}
	}

}

export std::vector<BenchMarkStatistics> RunBenchmark(std::size_t replays) {
	std::vector<BenchMarkResult> contain;
	contain = results(replays);
	BenchmarkAnalyz analyzi;
	auto result = analyzi.CalculateStatistics(contain);
	PrintBenchmarkResults(result);
		return result;
	}


export std::vector<BenchMarkStatistics> RunCustomBenchmark(const BenchMarkConfig& config , std::size_t replays){
	if (config.tasks == 0 ||
		config.initialTests == 0 ||
		config.threads == 0 ||
		replays == 0)
	 {
		throw std::invalid_argument("All benchmark parameters must be greater than zero:(");
		}
	
	std::vector<BenchMarkResult> resultosi;
	BenchMark bemark;
	BenchMarkConfig beconfig = config;
	beconfig.threads = 0;
	if (replays > resultosi.max_size() / 2) {
		throw std::length_error("Too many benchmark repetitions:(");
	}

	
	resultosi.reserve(replays * 2);

	for (std::size_t st = 0; st < replays; st++) {
		resultosi.push_back(bemark.Bench(beconfig));
	}
	
	for (std::size_t st = 0; st < replays; st++) {
		resultosi.push_back(bemark.Bench(config));
	}

	BenchmarkAnalyz analyz;
	auto result = analyz.CalculateStatistics(resultosi);
	PrintBenchmarkResults(result);
	return result;

	}

	
