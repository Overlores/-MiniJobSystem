export module BenchMarkRunner;


import BenchmarkTypes;

import BenchMark;

import std;

import BenchmarkAnalysis;

export std::vector<BenchMarkResult> results(std::size_t replays) {

	if (replays == 0 ) {
		throw std::invalid_argument("Значение не может быть нулевым:(\n");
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

export void RunBenchmark(std::size_t replays) {
	std::vector<BenchMarkResult> contain;
	contain = results(replays);
	BenchmarkAnalyz analyzi;
	auto result = analyzi.CalculateStatistics(contain);

	std::map<std::uint64_t, BenchMarkStatistics> maping;
	for (const BenchMarkStatistics& it : result) {
		if (it.config.threads == 0) {
			maping.insert({ it.config.initialTests, it });
		}
	}
		for (const BenchMarkStatistics& it : result) {

			std::cout << "Tasks configuration: " << it.config.tasks << " | Size Threads: " << it.config.threads;
			std::cout << " | Initial Tests: " << it.config.initialTests << " | Measurements: " << it.measurements;
			std::cout << " | Min time: " << it.minTime.count() << "sec" << " | Max time: " << it.maxTime.count() << "sec" << " | Average time: " << it.averageTime.count() << "sec";

				if (it.config.threads != 0) {
					auto results = analyzi.TaskCalculation(maping.at(it.config.initialTests), it);
				std::cout << " | Results S: " << results.S << " | Results E: " << results.E << "%" << '\n';

				}
				else {
					std::cout << " | Results S: N/A | Results E: N/A " << '\n';
				}
			}
		
		}
	
		