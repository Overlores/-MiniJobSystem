export module BenchmarkStaticsTests;

import std;

import BenchmarkTypes;

import BenchmarkAnalysis;

export int BenchMarkAnalysisTest() {
	{
		std::vector<BenchMarkResult> vects;

		BenchmarkAnalyz analyz;

		BenchMarkResult res1{ 0,{ 100,4,100000 }, std::chrono::duration<double>{2.0} };
		BenchMarkResult res2{ 0,{ 100,4,100000 }, std::chrono::duration<double>{8.0} };
		BenchMarkResult res3{ 0,{ 100,4,100000 }, std::chrono::duration<double>{4.0} };
		BenchMarkResult res4{ 0,{ 100,4,100000 }, std::chrono::duration<double>{6.0} };
		BenchMarkResult res5{ 0,{ 100,4,100000 }, std::chrono::duration<double>{5.0} };

		vects.push_back(res1);
		vects.push_back(res2);
		vects.push_back(res3);
		vects.push_back(res4);
		vects.push_back(res5);

		auto results = analyz.CalculateStatistics(vects);
		if (results.size() != 1) {
			std::cout << "Test 1: Fail:(\n";
			return 1;
		}
		if (results[0].measurements != 5)
		{
			std::cout << "Test 1: Fail:(\n";
			return 1;
		}

		if (results[0].config.tasks != 100 ||
			results[0].config.threads != 4 ||
			results[0].config.initialTests != 100000 ||
			results[0].minTime.count() != 2.0 ||
			results[0].maxTime.count() != 8.0 ||
			results[0].averageTime.count() != 5.0) {

			std::cout << "Test 1: Fail:(\n";
			return 1;
		}

		std::cout << "Test 1: Pass:)\n";
	}

	{
		std::vector<BenchMarkResult> vects;

		BenchmarkAnalyz analyz;

		BenchMarkResult res1{ 0,{ 100,0,100000 }, std::chrono::duration<double>{8.0} };
		BenchMarkResult res2{ 0,{ 100,4,100000 }, std::chrono::duration<double>{2.0} };
		BenchMarkResult res3{ 0,{ 100,0,100000 }, std::chrono::duration<double>{12.0} };
		BenchMarkResult res4{ 0,{ 100,4,100000 }, std::chrono::duration<double>{4.0} };
		BenchMarkResult res5{ 0,{ 100,0,100000 }, std::chrono::duration<double>{10.0} };
		BenchMarkResult res6{ 0,{ 100,4,100000 }, std::chrono::duration<double>{3.0} };

		vects.push_back(res1);
		vects.push_back(res2);
		vects.push_back(res3);
		vects.push_back(res4);
		vects.push_back(res5);
		vects.push_back(res6);

		auto results = analyz.CalculateStatistics(vects);

		if (results.size() != 2) {
			std::cout << "Test 2: Fail:(\n";
			return 1;
		}
		
		if (results[0].config.tasks != 100 ||
			results[0].config.threads != 0 ||
			results[0].config.initialTests != 100000 ||
			results[0].minTime.count() != 8.0 ||
			results[0].maxTime.count() != 12.0 ||
			results[0].averageTime.count() != 10.0 ||
			results[0].measurements != 3) {

			std::cout << "Test 2: Fail:(\n";
			return 1;
		}

		if (results[1].config.tasks != 100 ||
			results[1].config.threads != 4 ||
			results[1].config.initialTests != 100000 ||
			results[1].minTime.count() != 2.0 ||
			results[1].maxTime.count() != 4.0 ||
			results[1].averageTime.count() != 3.0 ||
			results[1].measurements != 3) {

			std::cout << "Test 2: Fail:(\n";
			return 1;
		}

		std::cout << "Test 2: Pass:)\n";
	}

	{
		std::vector<BenchMarkResult> vects;

		BenchmarkAnalyz analyz;

		BenchMarkResult res1{ 0,{ 100,6,100000 }, std::chrono::duration<double>{7.5} };

		vects.push_back(res1);

		auto results = analyz.CalculateStatistics(vects);

		if (results.size() != 1) {
			std::cout << "Test 3: Fail:(\n";
			return 1;
		}

		if (results[0].config.tasks != 100 ||
			results[0].config.threads != 6 ||
			results[0].config.initialTests != 100000 ||
			results[0].minTime.count() != 7.5 ||
			results[0].maxTime.count() != 7.5 ||
			results[0].averageTime.count() != 7.5 ||
			results[0].measurements != 1) {

			std::cout << "Test 3: Fail:(\n";
			return 1;
		}
		std::cout << "Test 3: Pass:)\n";

	}

	{
		std::vector<BenchMarkResult> vects;

		BenchmarkAnalyz analyz;

		try { 
			auto results = analyz.CalculateStatistics(vects); 
			std::cout << "Test 4: Fail:(\n";
			return 1;
		}
		catch (const std::invalid_argument&) {
			std::cout << "Test 4: Pass:)\n";

		}
		catch (...) {
			std::cout << "Test 4: Fail:(\n";
			return 1;
		}

	}

	{
		std::vector<BenchMarkResult> vects;

		BenchmarkAnalyz analyz;

		BenchMarkResult res1{ 0,{ 100,4,100000 }, std::chrono::duration<double>{0.0} };

		vects.push_back(res1);

		try {
			auto results = analyz.CalculateStatistics(vects);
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

	}

	{
		std::vector<BenchMarkResult> vects;

		BenchmarkAnalyz analyz;

		BenchMarkResult res1{ 0,{ 100,4,100000 }, std::chrono::duration<double>{-2.0} };

		vects.push_back(res1);

		try {
			auto results = analyz.CalculateStatistics(vects);
			std::cout << "Test 6: Fail:(\n";
			return 1;
		}
		catch (const std::invalid_argument&) {
			std::cout << "Test 6: Pass:)\n";

		}
		catch (...) {
			std::cout << "Test 6: Fail:(\n";
			return 1;
		}

	}

	{
		std::vector<BenchMarkResult> vects;

		BenchmarkAnalyz analyz;

		BenchMarkResult res1{ 0,{ 100,4,100000 }, std::chrono::duration<double>{std::numeric_limits<double>::infinity()} };


		vects.push_back(res1);

		try {
			auto results = analyz.CalculateStatistics(vects);
			std::cout << "Test 7: Fail:(\n";
			return 1;
		}
		catch (const std::invalid_argument&) {
			std::cout << "Test 7: Pass:)\n";

		}
		catch (...) {
			std::cout << "Test 7: Fail:(\n";
			return 1;
		}

	}

	{
		std::vector<BenchMarkResult> vects;

		BenchmarkAnalyz analyz;

		BenchMarkResult res1{ 0,{ 100,4,100000 }, std::chrono::duration<double>{std::numeric_limits<double>::quiet_NaN()} };


		vects.push_back(res1);

		try {
			auto results = analyz.CalculateStatistics(vects);
			std::cout << "Test 8: Fail:(\n";
			return 1;
		}
		catch (const std::invalid_argument&) {
			std::cout << "Test 8: Pass:)\n";

		}
		catch (...) {
			std::cout << "Test 8: Fail:(\n";
			return 1;
		}

	}

	{
		std::vector<BenchMarkResult> vects;

		BenchmarkAnalyz analyz;

		BenchMarkResult res1{ 0,{ 0,4,100000 }, std::chrono::duration<double>{2.0} };


		vects.push_back(res1);

		try {
			auto results = analyz.CalculateStatistics(vects);
			std::cout << "Test 9: Fail:(\n";
			return 1;
		}
		catch (const std::invalid_argument&) {
			std::cout << "Test 9: Pass:)\n";

		}
		catch (...) {
			std::cout << "Test 9: Fail:(\n";
			return 1;
		}

	}

	{
		BenchMarkStatistics statics1{ { 100,0,100000 } ,5,std::chrono::duration<double>{ 8.0 },
std::chrono::duration<double>{ 12.0}, std::chrono::duration<double> {10.0 } };

		BenchMarkStatistics statics2{ { 100,4,100000 } ,5,std::chrono::duration<double>{ 2.0 },
std::chrono::duration<double>{ 3.0}, std::chrono::duration<double> {2.5 } };

		BenchmarkAnalyz analyziz;

		auto resulting = analyziz.TaskCalculation(statics1, statics2);

		if (resulting.S != 4.0 || resulting.E != 100) {
			std::cout << "Test 10: Fail:(\n";
			return 1;
		}
		std::cout << "Test 10: Pass:)\n";
	}

	{
		try {
			BenchMarkStatistics statics1{ { 100,0,100000 } ,0,std::chrono::duration<double>{ 8.0 },
	std::chrono::duration<double>{ 12.0}, std::chrono::duration<double> {10.0 } };

			BenchMarkStatistics statics2{ { 100,4,100000 } ,5,std::chrono::duration<double>{ 2.0 },
	std::chrono::duration<double>{ 3.0}, std::chrono::duration<double> {2.5 } };

			BenchmarkAnalyz analyziz;

			auto resulting = analyziz.TaskCalculation(statics1, statics2);

				std::cout << "Test 11: Fail:(\n";
				return 1;
			

		}
		catch (const std::invalid_argument&) {
			std::cout << "Test 11: Pass:)\n";
		}
		catch (...) {
			std::cout << "Test 11: Fail:(\n";
			return 1;
		}
	}

	{
		try {
			BenchMarkStatistics statics1{ { 100,0,100000 } ,5,std::chrono::duration<double>{ 8.0 },
	std::chrono::duration<double>{ 12.0}, std::chrono::duration<double> {10.0 } };

			BenchMarkStatistics statics2{ { 100,4,100000 } ,0,std::chrono::duration<double>{ 2.0 },
	std::chrono::duration<double>{ 3.0}, std::chrono::duration<double> {2.5 } };

			BenchmarkAnalyz analyziz;

			auto resulting = analyziz.TaskCalculation(statics1, statics2);

			std::cout << "Test 12: Fail:(\n";
			return 1;


		}
		catch (const std::invalid_argument&) {
			std::cout << "Test 12: Pass:)\n";
		}
		catch (...) {
			std::cout << "Test 12: Fail:(\n";
			return 1;
		}
	}

	{
		try {
			BenchMarkStatistics statics1{ { 100,0,100000 } ,5,std::chrono::duration<double>{ 8.0 },
	std::chrono::duration<double>{ 12.0}, std::chrono::duration<double> {10.0 } };

			BenchMarkStatistics statics2{ { 100,4,100000 } ,5,std::chrono::duration<double>{ 2.0 },
	std::chrono::duration<double>{ 3.0}, std::chrono::duration<double> {0.0} };

			BenchmarkAnalyz analyziz;

			auto resulting = analyziz.TaskCalculation(statics1, statics2);

			std::cout << "Test 13: Fail:(\n";
			return 1;


		}
		catch (const std::invalid_argument&) {
			std::cout << "Test 13: Pass:)\n";
		}
		catch (...) {
			std::cout << "Test 13: Fail:(\n";
			return 1;
		}
	}


	try {
		BenchMarkStatistics statics1{ { 100,0,100000 } ,5,std::chrono::duration<double>{ 8.0 },
std::chrono::duration<double>{ 12.0}, std::chrono::duration<double> {10.0 } };

		BenchMarkStatistics statics2{ { 50,4,100000 } ,5,std::chrono::duration<double>{ 2.0 },
std::chrono::duration<double>{ 3.0}, std::chrono::duration<double> {2.5} };

		BenchmarkAnalyz analyziz;

		auto resulting = analyziz.TaskCalculation(statics1, statics2);

		std::cout << "Test 14: Fail:(\n";
		return 1;


	}
	catch (const std::invalid_argument&) {
		std::cout << "Test 14: Pass:)\n";
	}
	catch (...) {
		std::cout << "Test 14: Fail:(\n";
		return 1;
		}
	

	 {
		BenchmarkAnalyz analyz;



		BenchMarkResult res1{ 0,{ 100,4,100000 }, std::chrono::duration<double>{2.0} };
		BenchMarkResult res2{ 0,{ 100,4,100000 }, std::chrono::duration<double>{4.0} };
		BenchMarkResult res3{ 0,{ 500,4,100000 }, std::chrono::duration<double>{8.0} };
		BenchMarkResult res4{ 0,{ 500,4,100000 }, std::chrono::duration<double>{12.0} };

		std::vector<BenchMarkResult> records{ res1, res2, res3, res4 };

		
		auto resultings = analyz.CalculateStatistics(records);

		if (resultings.size() != 2)
		{
			std::cout << "Test 15: Fail:(\n";
			return 1;
		}

		const auto& group1 = resultings[0];
		const auto& group2 = resultings[1];

		if (group1.config.tasks != 100 ||
			group1.config.threads != 4 ||
			group1.config.initialTests != 100000 ||
			group1.measurements != 2 ||
			group1.minTime.count() != 2.0 ||
			group1.maxTime.count() != 4.0 ||
			group1.averageTime.count() != 3.0)
		{
			std::cout << "Test 15: Fail:(\n";
			return 1;
		}

		if (group2.config.tasks != 500 ||
			group2.config.threads != 4 ||
			group2.config.initialTests != 100000 ||
			group2.measurements != 2 ||
			group2.minTime.count() != 8.0 ||
			group2.maxTime.count() != 12.0 ||
			group2.averageTime.count() != 10.0)
		{
			std::cout << "Test 15: Fail:(\n";
			return 1;
		}


		std::cout << "Test 15: PASS:)\n";

	}

	 try {
		 BenchmarkAnalyz analyz;

		 BenchMarkResult res{
			 0,
			 { 100, 4, 0 },
			 std::chrono::duration<double>{2.0}
		 };

		 std::vector<BenchMarkResult> records{ res };

		 analyz.CalculateStatistics(records);

		 std::cout << "Test 16: Fail:(\n";
		 return 1;
	 }

	 catch (const std::invalid_argument&) {
		 std::cout << " Test 16: Pass:)\n";
		 
	 }
	 catch (...) {
		 std::cout << "Test 16: Fail:(\n";
		 return 1;
	 }

	return 0;
}
