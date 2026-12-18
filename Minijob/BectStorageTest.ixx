export module BestStorageTest;

import std;

import BenchMarkStore;

import BenchmarkTypes;

export int RunStorageTests() {
	
		BenchMarkStorages benchstorage;
		if (!benchstorage.empty()) {
			std::cout << "Test 1 BestStorage: Fail:(\n ";
			return 1;
		}
		std::cout << "Test 1 BestStorage: PASS:)\n";
	

	

		BenchMarkStatistics benchstorage1;
		BenchMarkStatistics benchstorage2;
		std::vector<BenchMarkStatistics> vect;

		vect.push_back(benchstorage1);
		vect.push_back(benchstorage2);

		benchstorage.setResults(std::move(vect));

		if ((benchstorage.empty()))
		{
			std::cout << "Test 2 BestStorage: Fail:(\n";
			return 1;
		}

		std::cout << "Test 2 BestStorage: PASS:)\n";
	
		const auto& results = benchstorage.getResults();

		if (results.size() != 2) {
			std::cout << "Test 3 BestStorage: Fail:(\n";
			return 1;
		}

		std::cout << "Test 3 BestStorage: PASS:)\n";


		BenchMarkStatistics statics;

		statics.config.tasks = 500;

		std::vector<BenchMarkStatistics> vectis;

		vectis.push_back(statics);

		 benchstorage.setResults(std::move(vectis));
		
		

		 const auto& resultic = benchstorage.getResults();

		 if (resultic.size() != 1 ||
			 resultic[0].config.tasks != 500) {
			 std::cout << "Test 4: Fail:(\n";
			 return 1;
		 }

		 std::cout << "Test 4: PASS:)\n";


	return 0;



}