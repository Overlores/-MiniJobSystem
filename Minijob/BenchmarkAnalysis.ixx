export module BenchmarkAnalysis;


import BenchmarkTypes;

import std;

export struct BenchPole {
	
	double E{0.0};
	double S{0.0};
	
};

export class BenchmarkAnalyz {
public:
	BenchPole TaskCalculation(
		const BenchMarkResult& sequential,
		const BenchMarkResult& parallel)
	{
		BenchPole pole;
		if (sequential.times.count() <= 0 ||
			parallel.times.count() <= 0 ||
			parallel.bch.threads == 0 ||
			!std::isfinite(parallel.times.count()) || 
			!std::isfinite(sequential.times.count())) 
		{
			throw std::invalid_argument("Invalid benchmark data");
		}

		if (sequential.bch.tasks != parallel.bch.tasks || 
			sequential.bch.initialTests != parallel.bch.initialTests || 
			sequential.bch.threads != 0)
		{
			throw std::invalid_argument("Different benchmark settings");
		}


			pole.S = sequential.times.count() / parallel.times.count();
			pole.E = pole.S / parallel.bch.threads * 100;
			return pole;
		
	}

	std::vector<BenchMarkStatistics> CalculateStatistics(const std::vector<BenchMarkResult>& statistic ) {
		std::map<std::tuple<std::size_t,std::size_t, std::uint64_t>, std::vector<std::chrono::duration<double>>> maps;
		std::vector<BenchMarkStatistics> cont;

		if (std::empty(statistic))
		{
			throw std::invalid_argument("Benchmark results must not be empty:(");
		}

		


		for (const auto& it : statistic) {

			if (it.times.count() <= 0 || 
				!std::isfinite(it.times.count()) ||
				it.bch.tasks == 0 || 
				it.bch.initialTests == 0) {
				throw std::invalid_argument("Invalid benchmark measurement data:(");
			}

			maps[{it.bch.tasks,it.bch.threads, it.bch.initialTests}].push_back(it.times);
			
		}

		cont.reserve(maps.size());

		for (const auto& it : maps) {
			BenchMarkStatistics statics;
			statics.config.threads = std::get<1>(it.first);
			statics.config.initialTests = std::get<2>(it.first);
			statics.config.tasks = std::get<0>(it.first);;
			statics.measurements = it.second.size();
			statics.minTime = *std::min_element(it.second.begin(), it.second.end());
			 statics.maxTime = *std::max_element(it.second.begin(), it.second.end());
			 std::chrono::duration<double> sum{ 0 };

			 for (const auto& its : it.second) {
				 sum += its;
				 

			 }
			 statics.averageTime = sum / statics.measurements;
			 
			 cont.push_back(statics);
		}
		
		return cont;
		
		
	}

	BenchPole TaskCalculation(
		const BenchMarkStatistics& sequential,
		const BenchMarkStatistics& parallel)
	{

		if (sequential.measurements == 0 || parallel.measurements == 0) {
			throw std::invalid_argument("Measurement count must be greater than zero:(");
		}

		BenchMarkResult res1;
		BenchMarkResult res2;

		res1.bch = sequential.config;
		res1.times = sequential.averageTime;
		res2.bch = parallel.config;
		res2.times = parallel.averageTime;
		BenchPole results = TaskCalculation(res1, res2);

		return results;

	}

	
	 std::map<std::pair<std::size_t, std::uint64_t>, BenchMarkStatistics> BenchSequentialMap(const std::vector<BenchMarkStatistics>& results) const {
		std::map<std::pair<std::size_t, std::uint64_t>, BenchMarkStatistics> mapis;
		for (const auto& it : results) {
			if (it.config.threads == 0) {
				
				mapis.insert({
				{ it.config.tasks, it.config.initialTests },
					it });
			}
		}
		return mapis;
	}
};