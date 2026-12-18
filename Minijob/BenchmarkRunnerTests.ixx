export module BenchmarkRunnerTests;

import BenchmarkTypes;

import BenchMarkRunner;

import BenchMark;

import std;



export int BenchTests2() {
	

	try {
		std::vector<BenchMarkResult> result(results(5));
		if (result.size() != 135) {
			std::cout << "Test 1: FAIL:(\n";
			return 1;
		}

		std::cout << "Test 1: PASS!:)\n";

		for (const BenchMarkResult& it : result) {
			if (it.bch.tasks != 100) {
				std::cout << "Test 2: Fail:(\n";
				return 1;
			}


		}

		std::cout << "Test 2: Pass:)\n";
		std::map<std::pair<std::size_t, std::uint64_t>, std::size_t> counts;
		std::set<std::pair<std::size_t, std::uint64_t>> combinations;

		for (const BenchMarkResult& it : result) {
			combinations.insert({ it.bch.threads, it.bch.initialTests });
			counts[{it.bch.threads, it.bch.initialTests}]++;
		}

		if (combinations.size() != 27) {
			std::cout << "Test 3: FAIL:(\n";
			return 1;
		}

		std::set<std::pair<std::size_t, std::uint64_t>> expected;


		expected.insert({
		{ 0, 100 },
		{ 0, 100000 },
		{ 0, 1000000 },
		{ 1, 100 },
		{ 1, 100000 },
		{ 1, 1000000 },
		{ 2, 100 },
		{ 2, 100000 },
		{ 2, 1000000 },
		{ 4, 100 },
		{ 4, 100000 },
		{ 4, 1000000 },
		{ 6, 100 },
		{ 6, 100000 },
		{ 6, 1000000 },
		{ 12, 100 },
		{ 12, 100000 },
		{ 12, 1000000 },
		{ 16, 100 },
		{ 16, 100000 },
		{ 16, 1000000 },
		{ 24, 100 },
		{ 24, 100000 },
		{ 24, 1000000 },
		{ 48, 100 },
		{ 48, 100000 },
		{ 48, 1000000 },
			});

		if (expected != combinations) {
			std::cout << "Test 3: FAIL:(\n";
			return 1;
		}

		for (const auto& it : counts) {
			if (it.second != 5) {
				std::cout << "Test 3: Fail:(\n";
				return 1;
			}
		}

		std::cout << "Test 3: Pass:)\n";

		for (const BenchMarkResult& it : result) {
			if (!std::isfinite(it.times.count()) ||
				it.times.count() <= 0)
			{
				std::cout << "Test 4: Fail:(\n";
				return 1;
			}

		}
		std::cout << "Test 4: Pass:)\n";

		try {
			results(0);
			std::cout << "Test 5: Fail:(\n";
			return 1;
		}
		catch (const std::invalid_argument&) {
			std::cout << "Test 5: Pass:)\n";

		}
		catch (...) {
			std::cout << "Test 5: Fail:(\n";
			return 1;
		}

		try {
			BenchMark bench;
			BenchMarkConfig config;


			config.tasks = 0;
			config.threads = 0;
			config.initialTests = 100000;

			bench.Bench(config);

			std::cout << "Test 6: Fail:(\n";
			return 1;
		}
		catch (const std::invalid_argument&)
		{
			std::cout << "Test 6: Pass:)\n";
		}
			catch (...) {
				std::cout << "Test 6 : Fail:(\n";
				return 1;
		}

			try {
				BenchMark bench;
				BenchMarkConfig config;


				config.tasks = 100;
				config.threads = 4;
				config.initialTests = 0;

				bench.Bench(config);

				std::cout << "Test 7: Fail:(\n";
				return 1;
			}
			catch (const std::invalid_argument&)
			{
				std::cout << "Test 7: Pass:)\n";
			}
			catch (...) {
				std::cout << "Test 7 : Fail:(\n";
				return 1;
			}

	}
	catch (const std::exception& exept) {
		std::cout << "Tests Fail: " << exept.what() << '\n';
		return 1;
	}
	catch (...) {
		std::cout << "Tests fail:(\n";
		return 1;

		
	}
	return 0;
}