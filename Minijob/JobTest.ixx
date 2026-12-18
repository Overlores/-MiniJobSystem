export module JobTest;

import std;

import Job;

import MonteCarloJob;

export int AtomicCountTest() {
	std::unordered_set<std::uint64_t> set;
	std::vector<std::uint64_t> ids;
	std::mutex mtx;
	std::vector<std::jthread>  vect;
	ids.reserve(8000);
	
	for (std::size_t it = 0; it < 8; it++) {

		vect.emplace_back(

			[&ids, &mtx]() {
				for (std::size_t its = 0; its < 1000;its++)
				{
					MonteCarloJob monte(1);
					std::lock_guard<std::mutex> lock(mtx);
					ids.push_back(monte.getId());
				}
			}
		);

	}

	for (auto& it : vect) {
		it.join();
	}



	if (ids.size() != 8000) {
		std::cout << "Test: Fail:(\n";
		return 1;
	}

	for (const auto& it : ids) {
		set.insert(it);
	}

	if (set.size() != ids.size())
	{
		std::cout << "Test: Fail:(\n";
		return 1;

	}

	std::cout << "Test: Pass:)\n";

	return 0;
}

	

	
