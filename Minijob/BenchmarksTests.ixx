export module BenchmarksTests;

import std;
import BenchMark;
import BenchmarkAnalysis;
import BenchmarkTypes;


export int BenchMarkTestes() {

	{
		BenchMark bench;
		BenchMarkResult result;
		BenchMarkConfig benconfig(100, 0, 100000);
		BenchMarkConfig benconfig1(100, 1, 100000);
		BenchMarkConfig benconfig2(100, 4, 100000);

		result = bench.Bench(benconfig);
		std::cout << "Test N1 Sum: " << result.sum << " | Size Tasks: " << result.bch.tasks << " | Size Threads: " << result.bch.threads << " | Time(sec):  " << result.times.count() << " | InitialTests: " << result.bch.initialTests << '\n';
		result = bench.Bench(benconfig1);
		std::cout << "Test N2 Sum: " << result.sum << " | Size Tasks: " << result.bch.tasks << " | Size Threads: " << result.bch.threads << " | Time(sec):  " << result.times.count() << " | InitialTests: " << result.bch.initialTests << '\n';
		result = bench.Bench(benconfig2);
		std::cout << "Test N3 Sum: " << result.sum << " | Size Tasks: " << result.bch.tasks << " | Size Threads: " << result.bch.threads << " | Time(sec):  " << result.times.count() << " | InitialTests: " << result.bch.initialTests << '\n';

	}


	{
		BenchMarkResult sequential;

		sequential.bch.tasks = 100;
		sequential.bch.threads = 0;
		sequential.bch.initialTests = 100000;
		sequential.times = std::chrono::duration<double>{ 8.0 };

		BenchMarkResult parallel;

		parallel.bch.tasks = 100;
		parallel.bch.threads = 4;
		parallel.bch.initialTests = 100000;
		parallel.times = std::chrono::duration<double>{ 2.0 };

		BenchmarkAnalyz analys1;


		BenchPole results1 = analys1.TaskCalculation(sequential, parallel);

		if (results1.S != 4 || results1.E != 100) {
			std::cout << "Test N1 Bench: fail:(\n";
			return 1;
		}
		std::cout << "S: " << results1.S << " | E: " << results1.E << '\n';
		std::cout << "Test N1 Pass!\n";
	}

	{
		BenchMarkResult sequential;

		sequential.bch.tasks = 100;
		sequential.bch.threads = 0;
		sequential.bch.initialTests = 100000;
		sequential.times = std::chrono::duration<double>{ 8.0 };

		BenchMarkResult parallel;

		parallel.bch.tasks = 100;
		parallel.bch.threads = 4;
		parallel.bch.initialTests = 100000;
		parallel.times = std::chrono::duration<double>{ 0.0 };

		BenchmarkAnalyz analys1;
		try {
			BenchPole results1 = analys1.TaskCalculation(sequential, parallel);
			std::cout << "Test 2:Fail:(\n";
			return 1;
		}
		catch (const std::invalid_argument&) {
			std::cout << "Test 2:Pass!:)\n";
		}
		catch (...) {
			std::cout << "Test2:Fail:(\n";
			return 1;
		}


	}

	{
		BenchMarkResult sequential;

		sequential.bch.tasks = 100;
		sequential.bch.threads = 0;
		sequential.bch.initialTests = 100000;
		sequential.times = std::chrono::duration<double>{ 8.0 };

		BenchMarkResult parallel;

		parallel.bch.tasks = 100;
		parallel.bch.threads = 4;
		parallel.bch.initialTests = 100000;
		parallel.times = std::chrono::duration<double>{ -2.0 };

		BenchmarkAnalyz analys1;
		try {
			BenchPole results1 = analys1.TaskCalculation(sequential, parallel);
			std::cout << "Test 3:Fail:(\n";
			return 1;
		}
		catch (const std::invalid_argument&) {
			std::cout << "Test 3:Pass!:)\n";
		}
		catch (...) {
			std::cout << "Test3:Fail:(\n";
			return 1;
		}

		{
			BenchMarkResult sequential;

			sequential.bch.tasks = 100;
			sequential.bch.threads = 0;
			sequential.bch.initialTests = 100000;
			sequential.times = std::chrono::duration<double>{ 8.0 };

			BenchMarkResult parallel;

			parallel.bch.tasks = 100;
			parallel.bch.threads = 0;
			parallel.bch.initialTests = 100000;
			parallel.times = std::chrono::duration<double>{ 2.0 };

			BenchmarkAnalyz analys1;
			try {
				BenchPole results1 = analys1.TaskCalculation(sequential, parallel);
				std::cout << "Test 4:Fail:(\n";
				return 1;
			}
			catch (const std::invalid_argument&) {
				std::cout << "Test 4:Pass!:)\n";
			}
			catch (...) {
				std::cout << "Test 4:Fail:(\n";
				return 1;
			}
		}

		{
			BenchMarkResult sequential;

			sequential.bch.tasks = 100;
			sequential.bch.threads = 0;
			sequential.bch.initialTests = 100000;
			sequential.times = std::chrono::duration<double>{ 8.0 };

			BenchMarkResult parallel;

			parallel.bch.tasks = 200;
			parallel.bch.threads = 4;
			parallel.bch.initialTests = 100000;
			parallel.times = std::chrono::duration<double>{ 2.0 };

			BenchmarkAnalyz analys1;
			try {
				BenchPole results1 = analys1.TaskCalculation(sequential, parallel);
				std::cout << "Test 5:Fail:(\n";
				return 1;
			}
			catch (const std::invalid_argument&) {
				std::cout << "Test 5:Pass!:)\n";
			}
			catch (...) {
				std::cout << "Test 5:Fail:(\n";
				return 1;
			}
		}

		{
			BenchMarkResult sequential;

			sequential.bch.tasks = 100;
			sequential.bch.threads = 0;
			sequential.bch.initialTests = 900000;
			sequential.times = std::chrono::duration<double>{ 8.0 };

			BenchMarkResult parallel;

			parallel.bch.tasks = 100;
			parallel.bch.threads = 4;
			parallel.bch.initialTests = 100000;
			parallel.times = std::chrono::duration<double>{ 2.0 };

			BenchmarkAnalyz analys1;
			try {
				BenchPole results1 = analys1.TaskCalculation(sequential, parallel);
				std::cout << "Test 6:Fail:(\n";
				return 1;
			}
			catch (const std::invalid_argument&) {
				std::cout << "Test 6:Pass!:)\n";
			}
			catch (...) {
				std::cout << "Test 6:Fail:(\n";
				return 1;
			}
		}

		{
			BenchMarkResult sequential;

			sequential.bch.tasks = 100;
			sequential.bch.threads = 2;
			sequential.bch.initialTests = 100000;
			sequential.times = std::chrono::duration<double>{ 8.0 };

			BenchMarkResult parallel;

			parallel.bch.tasks = 100;
			parallel.bch.threads = 4;
			parallel.bch.initialTests = 100000;
			parallel.times = std::chrono::duration<double>{ 2.0 };

			BenchmarkAnalyz analys1;
			try {
				BenchPole results1 = analys1.TaskCalculation(sequential, parallel);
				std::cout << "Test 7:Fail:(\n";
				return 1;
			}
			catch (const std::invalid_argument&) {
				std::cout << "Test 7:Pass!:)\n";
			}
			catch (...) {
				std::cout << "Test 7:Fail:(\n";
				return 1;
			}
		}

		{
			BenchMarkResult sequential;

			sequential.bch.tasks = 100;
			sequential.bch.threads = 0;
			sequential.bch.initialTests = 100000;
			sequential.times = std::chrono::duration<double>{ 8.0 };

			BenchMarkResult parallel;

			parallel.bch.tasks = 100;
			parallel.bch.threads = 4;
			parallel.bch.initialTests = 100000;
			parallel.times = std::chrono::duration<double>{ std::numeric_limits<double>::infinity() };

			BenchmarkAnalyz analys1;
			try {
				BenchPole results1 = analys1.TaskCalculation(sequential, parallel);
				std::cout << "Test 8:Fail:(\n";
				return 1;
			}
			catch (const std::invalid_argument&) {
				std::cout << "Test 8:Pass!:)\n";
			}
			catch (...) {
				std::cout << "Test 8:Fail:(\n";
				return 1;
			}
		}

		{
			BenchMarkResult sequential;

			sequential.bch.tasks = 100;
			sequential.bch.threads = 0;
			sequential.bch.initialTests = 100000;
			sequential.times = std::chrono::duration<double>{ 8.0 };

			BenchMarkResult parallel;

			parallel.bch.tasks = 100;
			parallel.bch.threads = 4;
			parallel.bch.initialTests = 100000;
			parallel.times = std::chrono::duration<double>{ std::numeric_limits<double>::quiet_NaN() };

			BenchmarkAnalyz analys1;
			try {
				BenchPole results1 = analys1.TaskCalculation(sequential, parallel);
				std::cout << "Test 9:Fail:(\n";
				return 1;
			}
			catch (const std::invalid_argument&) {
				std::cout << "Test 9:Pass!:)\n";
			}
			catch (...) {
				std::cout << "Test 9:Fail:(\n";
				return 1;
			}
		}
	}

	return 0;
}