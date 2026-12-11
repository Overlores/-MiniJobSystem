export module BenchmarkTypes;

import std;


export struct BenchMarkConfig {
	std::size_t tasks{ 0 };
	std::size_t threads{ 0 };
	std::uint64_t initialTests{ 0 };

};

export struct BenchMarkResult {
	double sum{ 0 };
	BenchMarkConfig bch;
	std::chrono::duration<double> times{ 0 };

	
};

export struct BenchMarkStatistics
{
	BenchMarkConfig config;
	std::size_t measurements{0};
	std::chrono::duration<double> minTime{ 0.0 };
	std::chrono::duration<double> maxTime{ 0.0 };
	std::chrono::duration<double> averageTime{ 0.0 };

};


