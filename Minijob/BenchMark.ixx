export module BenchMark;

import std;

import BenchmarkTypes;

import MonteCarloJob;

import ThreadPool;

import JobTypes;



export class BenchMark {

private:
	BenchMarkResult runSequential(const BenchMarkConfig& config) {


		BenchMarkResult results;
		results.bch = config;
		auto starting = std::chrono::steady_clock::now();
		for (std::size_t it = 0; it < config.tasks; it++)
		{
			MonteCarloJob jbs(config.initialTests);
			jbs.execute();
			double resulting = std::get<double>(jbs.getResult());
			results.sum = results.sum + resulting;
		}


		auto ending = std::chrono::steady_clock::now();
		auto timing = ending - starting;
		results.times = timing;
		return results;

	};


	BenchMarkResult	runParallel(const BenchMarkConfig& config)  {

		BenchMarkResult results;
		results.bch = config;
		ThreadPool pools(config.threads);
		auto starting = std::chrono::steady_clock::now();

		for (std::size_t sit = 0; sit < config.tasks; sit++) {
			pools.addJob(std::make_unique<MonteCarloJob>(
				config.initialTests));

		}

		if (!pools.waitAll()) {
			throw std::runtime_error("Thread pool encountered a critical error:(");
		}

		const auto records = pools.getResults();

		if (std::size(records) != config.tasks)
		{
			throw std::runtime_error("Unexpected number of job results:(");
		}

		for (auto& it : records) {

			if (it.status != JobStatus::Completed) {
				throw std::runtime_error("Job did not complete successfully:(");
			}

			if (!it.result.has_value()) {
				throw std::runtime_error("	Job result is missing:(");
			}
			double sit = std::get<double>(it.result.value());
			results.sum += sit;

		}
		auto end = std::chrono::steady_clock::now();
		results.times = end - starting;
		pools.stopPool();

		return results;
	};


public:

	BenchMarkResult Bench(const BenchMarkConfig& config) {

		if (config.tasks == 0 ) {
			throw std::invalid_argument("Task count must be greater than zero:(\n");
		}

		if (config.initialTests == 0) {
			throw std::invalid_argument(
				"Trial count must be greater than zero");
		}

		if (config.threads == 0) {

			return runSequential(config);

		}
		return runParallel(config);

	}

};