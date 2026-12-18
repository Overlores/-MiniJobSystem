export module ThreadPoolTests;

import std;
import JobTypes;
import Job;
import MonteCarloJob;
import ResultStorage;
import JobSystem;
import FailJob;
import ThreadPool;



export int RunThreadsTests() {


	try {
		ThreadPool pool(0);
		std::cout << "Test 1: Fail:(\n";
		return 1;
	}

	catch (const std::invalid_argument&)
	{
		std::cout << "Test 1: PASS\n";

	}

	catch (...)
	{
		std::cout << "Test 1: FAIL:(\n";
		return 1;
	}

	try {
		ThreadPool pools(4);
		if (!pools.waitAll())
		{
			std::cout << "Test 2: Fail:(\n";
			return 1;

		}

		if (!std::empty(pools.getResults()))
		{
			std::cout << "Test 2: Fail:(\n";
			return 1;

		}
		pools.stopPool();
		std::cout << "Test 2:Pass:)\n";
	}
	catch (const std::invalid_argument&)
	{
		std::cout << "Test 2: Fail\n";
		return 1;

	}

	catch (...)
	{
		std::cout << "Test 2: FAIL:(\n";
		return 1;
	}


	try {
		ThreadPool pools(4);
		for (int t = 0; t < 8; t++) {
			pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		}

		if (!pools.waitAll())
		{
			std::cout << "Test 3: Fail:(\n";
			return 1;
		}
		const auto results = pools.getResults();
		if (results.size() != 8)
		{
			std::cout << "Test 3: Fail:(\n";
			return 1;
		}


		for (const auto& record : results)
		{
			if (!record.result)
			{
				std::cout << "Test 3: Fail:(\n";
				return 1;
			}
			if (record.status != JobStatus::Completed)
			{
				std::cout << "Test 3: Fail:(\n";
				return 1;
			}

		}

		pools.stopPool();

		std::cout << "Test 3: Pass:)\n";
	}
	catch (const std::invalid_argument&)
	{
		std::cout << "Test 3: Fail\n";
		return 1;
	}

	catch (...)
	{
		std::cout << "Test 3: FAIL:(\n";
		return 1;
	}

	try {
		ThreadPool pools(4);
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		pools.addJob(std::make_unique<FailJob>());

		std::size_t completed = 0;
		std::size_t failed = 0;

		if (!pools.waitAll())
		{
			std::cout << "Test 4: Fail:(\n";
			return 1;
		}
		const auto results = pools.getResults();

		if (results.size() != 5)
		{
			std::cout << "Test 4: Fail:(\n";
			return 1;
		}
		for (const auto& it : results)
		{
			if (it.status == JobStatus::Completed)
			{
				completed++;
				if (!it.result.has_value())
				{
					std::cout << "Test 4: Fail:(\n";
					return 1;
				}

			}
			else if (it.status == JobStatus::Failed)
			{
				failed++;
				if (it.result.has_value())
				{
					std::cout << "Test 4: Fail:(\n";
					return 1;
				}

				if (it.errorMessage.empty())
				{
					std::cout << "Test 4: FAIL\n";
					return 1;
				}
			}
			else
			{
				std::cout << "Test 4: FAIL\n";
				return 1;
			}



		}

		if (completed != 4 || failed != 1)
		{
			std::cout << "Test 4 : FAIL\n";
			return 1;
		}

		pools.stopPool();
		std::cout << "Test 4: Pass:)\n";
	}
	catch (const std::invalid_argument&)
	{
		std::cout << "Test 4: Fail\n";
		return 1;

	}

	catch (...)
	{
		std::cout << "Test 4: FAIL:(\n";
		return 1;

	}

	try {
		ThreadPool pools(4);
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));

		if (!pools.waitAll())
		{
			std::cout << "Test 5: Fail:(\n";
			return 1;
		}

		const auto results = pools.getResults();

		if (results.size() != 5)
		{
			std::cout << "Test 5: Fail:(\n";
			return 1;
		}

		pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));
		pools.addJob(std::make_unique<MonteCarloJob>(1000000));

		if (!pools.waitAll())
		{
			std::cout << "Test 5: Fail:(\n";
			return 1;
		}
		const auto resultis = pools.getResults();
		for (const auto& it : resultis)
		{

			if (!it.result.has_value())
			{
				std::cout << "Test 5: Fail:(\n";
				return 1;
			}
			if (it.status != (JobStatus::Completed))
			{
				std::cout << "Test 5: Fail:(\n ";
				return 1;
			}
		}

		if (resultis.size() != 10)
		{
			std::cout << "Test 5: Fail:(\n";
			return 1;
		}
		pools.stopPool();
		std::cout << "Test 5: PASS:)\n";

	}
	catch (const std::invalid_argument&)
	{
		std::cout << "Test 5: Fail\n";
		return 1;
	}

	catch (...)
	{
		std::cout << "Test 5: FAIL:(\n";
		return 1;
	}

	try {
		std::unordered_set<std::uint64_t> id;
		ThreadPool poolss(4);

		id.reserve(1000);
		for (int t = 0; t < 1000; t++) {
			poolss.addJob(std::make_unique<MonteCarloJob>(1000));
		}

		if (!poolss.waitAll())
		{
			std::cout << "Test 6: Fail:(\n";
			return 1;
		}
		const auto resultis = poolss.getResults();
		for (const auto& it : resultis)
		{
			id.insert(it.id);

			if (it.status != JobStatus::Completed)
			{
				std::cout << "Test 6: Fail:(\n";
				return 1;
			}

			if (!it.result.has_value())
			{
				std::cout << "Test 6: Fail:(\n";
				return 1;
			}

		}
		if (resultis.size() != 1000 || id.size() != 1000)
		{
			std::cout << "Test 6: Fail:(\n";
			return 1;
		}

		poolss.stopPool();
		std::cout << "Test 6: PASS:)\n";

	}

	catch (const std::invalid_argument&)
	{
		std::cout << "Test 6: Fail\n";
		return 1;
	}

	catch (...)
	{
		std::cout << "Test 6: FAIL:(\n";
		return 1;
	}

	try {
		ThreadPool pools(4);
		for (int t = 0; t < 100; t++) {
			pools.addJob(std::make_unique<MonteCarloJob>(100000));
		}

		pools.stopPool();


		const auto resultis = pools.getResults();
		for (const auto& it : resultis)
		{
			if (it.status != JobStatus::Completed)
			{
				std::cout << "Test 7: Fail(\n";
				return 1;
			}
			if (!it.result.has_value())
			{
				std::cout << "Test 7: Fail(\n";
				return 1;
			}
		}
		if (resultis.size() != 100)
		{
			std::cout << "Test 7: Fail:(\n";
			return 1;
		}

		std::cout << "Test 7: PASS:)\n";

	}
	catch (const std::invalid_argument&)
	{
		std::cout << "Test 7: Fail\n";
		return 1;
	}

	catch (...)
	{
		std::cout << "Test 7: FAIL:(\n";
		return 1;
	}

	{
		ThreadPool pools(4);
		bool reject = false;
		pools.stopPool();
		auto job = std::make_unique<MonteCarloJob>(100000);
		try {
			pools.addJob(std::move(job));
		}
		catch (const std::runtime_error&)
		{
			reject = true;

		}
		catch (...) {
			std::cout << "Test 8: Fail:(\n";
			return 1;
		}

		const auto result = pools.getResults();
		if (result.size() != 0)
		{
			std::cout << "Test 8: Fail\n";
			return 1;
		}

		if (!reject)
		{
			std::cout << "Test 8: Fail\n";
			return 1;
		}

		std::cout << "Test 8: Pass:)\n";
	}

	{
		try {
			ThreadPool pools(4);
			for (int t = 0; t < 100; t++) {
				pools.addJob(std::make_unique<MonteCarloJob>(100000));
			}

		}
		catch (...) {
			std::cout << "Test 9: Fail\n";
			return 1;
		}
	}

	std::cout << "Test 9: PASS:)\n";

	try {

		ThreadPool pools(4, true);
		pools.addJob(std::make_unique<MonteCarloJob>(100000));
		if (pools.waitAll())
		{
			std::cout << "Test 10: Fail:(\n";
			return 1;
		}

		bool reject = false;
		auto job = std::make_unique<MonteCarloJob>(100000);

		try {
			pools.addJob(std::move(job));

		}
		catch (const std::runtime_error&) {
			reject = true;
		}

		if (!reject) {
			std::cout << "Test 10: Fail:(\n";
			return 1;
		}
		pools.stopPool();

		auto resultiss = pools.getResults();
		if (resultiss.size() != 0) {
			std::cout << "Test 10: Fail:(\n";
			return 1;
		}
	}

	catch (...) {
		std::cout << "Test 10: Fail:(\n";
		return 1;
	}
	std::cout << "Test 10: PASS:)\n";

	{
		ThreadPool pools(4);
		for (std::size_t it = 0; it < 100;it++) {
			pools.addJob(std::make_unique<MonteCarloJob>(100000));
		}
		std::jthread jt1([&pools]() {
			pools.stopPool();
			});
		std::jthread jt2([&pools]() {
			pools.stopPool();
			});
		jt1.join();
		jt2.join();

		auto results = pools.getResults();
		if (results.size() != 100) {
			std::cout << "Test 11: Fail:(\n";
			return 1;
		}
		for (const auto& it : results) {
			if (it.status != JobStatus::Completed) {
				std::cout << "Test 11: Fails:(\n";
				return 1;
			}

			if (!it.result.has_value()) {
				std::cout << "Test 11: Fail:(\n";
				return 1;
			}

		}

		std::cout << "Test 11: Pass:)\n";

	}
	{
		ThreadPool pools(4);
		try {
			ThreadPool pools(4);
			pools.addJob(nullptr);
			std::cout << "Test 12: Fail:(\n";
			return 1;
		}
		catch (const std::invalid_argument&) {


		}
		catch (...) {
			std::cout << "Test 12: Fail:(\n";
			return 1;
		}

		pools.addJob(std::make_unique<MonteCarloJob>(100000));

		if (!pools.waitAll()) {
			std::cout << "Test 12: Fail:(\n";
			return 1;
		}

		auto result = pools.getResults();

		if (result.size() != 1) {
			std::cout << "Test 12: Fail:(\n";
			return 1;
		}

		for (const auto& it : result) {
			if (it.status != JobStatus::Completed) {
				std::cout << "Test 12: Fail:(\n";
				return 1;
			}

			if (!it.result.has_value()) {
				std::cout << "Test 12: Fail:(\n";
				return 1;
			}
		}

		std::cout << "Test 12: Pass:)\n";
		
		{
			try {
				ThreadPool pools(4);
				pools.addJob(std::make_unique<MonteCarloJob>(100000));

				pools.stopPool();
				pools.stopPool();
				pools.stopPool();

				if (!pools.waitAll()) {
					std::cout << "Test 13: Fail\n";
					return 1;
				}

				auto result = pools.getResults();

				if (result.size() != 1) {
					std::cout << "Test 13: Fail:(\n";
					return 1;
				}

				for (const auto& it : result) {
					if (it.status != JobStatus::Completed) {
						std::cout << "Test 13: Fail:(\n";
						return 1;
					}

					if (!it.result.has_value()){
				
						std::cout << "Test 13: Fail:(\n";
						return 1;
					}
				}

				std::cout << "Test 13: PASS:)\n";

			}
			catch (const std::runtime_error&) {
				std::cout << "Test 13: Fail:(\n";
				return 1;
			}
			catch (...) {
				std::cout << "Test 13: Fail:(\n";
				return 1;
			}
		}
	}

	

	return 0;
}