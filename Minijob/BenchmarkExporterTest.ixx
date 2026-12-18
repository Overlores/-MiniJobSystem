export module BenchmarkExporterTest;

import std;
import BenchmarkExporter;
import BenchmarkTypes;

std::vector<BenchMarkStatistics> CreateTestResults() {
	std::vector<BenchMarkStatistics> vetl;
	BenchMarkStatistics stat1;
	BenchMarkStatistics stat2;

	stat1.config.tasks = 100;
	stat1.config.threads = 0;
	stat1.config.initialTests = 100000;
	stat1.measurements = 3;
	stat1.minTime = std::chrono::duration<double>{ 7.0 };
	stat1.maxTime = std::chrono::duration<double>{ 9.0 };
	stat1.averageTime = std::chrono::duration<double>{ 8.0 };

	stat2.config.tasks = 100;
	stat2.config.threads = 4;
	stat2.config.initialTests = 100000;
	stat2.measurements = 3;
	stat2.minTime = std::chrono::duration<double>{ 1.0 };
	stat2.maxTime = std::chrono::duration<double>{ 3.0 };
	stat2.averageTime = std::chrono::duration<double>{ 2.0 };

	vetl.push_back(stat1);
	vetl.push_back(stat2);

	return vetl;
}



bool TestEmptyResults() {
	try {
		std::vector<BenchMarkStatistics> vectis;
		exportToCSV(vectis, "benchmarker_test.csv");
		std::cout << "Test 1 Exporter: Fail:(\n";
		return false;
	}
	catch (const std::invalid_argument&) {
		std::cout << "Test 1 Exporter: PASS:)\n";
		return true;
	}
	catch (...) {
		std::cout << "Test 1 Exporter: Fail:(\n";
		return false;
	}
}
bool TestSuccessfulExport() {
	const std::string filename = "benchmark_test.csv";
	try {
		const auto result = CreateTestResults();
		std::filesystem::remove(filename);
		exportToCSV(result, filename);
		if (!std::filesystem::exists(filename))
		{
			std::cout << "Test 2 Exporter: Fail:(\n";
			return false;
		}
		std::filesystem::remove(filename);
		std::cout << "Test 2 Exporter: PASS:)\n";
		return true;
	}
	catch (...) {
		std::cout << "Test 2 Exporter: Fail:(\n";
		return false;
	}
}

std::vector<std::string> ReadCSVLines(
	const std::string& filename) {

	std::ifstream file(filename);

	if (!file.is_open()) {
		throw std::runtime_error("Failed to open CSV file.");
	}

	std::vector<std::string> lines;
	std::string line;

	while (std::getline(file, line)) {
		lines.push_back(line);
	}

	if (file.bad() || !file.eof()) {
		throw std::runtime_error("Failed to read CSV file.");
	}

	return lines;
}

std::vector<std::string> CreateExpectedLines() {
	{
		const std::vector<std::string> expected{
			"tasks,threads,trials,measurements,min_time_sec,max_time_sec,avg_time_sec,speedup,efficiency_percent",
			"100,0,100000,3,7,9,8,,",
			"100,4,100000,3,1,3,2,4,100"
		};

		return expected;
	}
}

bool TestCSVContent() {
	const std::string filename = "benchmark_test.csv";
	try {
		const auto result = CreateTestResults();

		std::filesystem::remove(filename);
		exportToCSV(result, filename);
		const auto lines = ReadCSVLines(filename);
		const auto expected = CreateExpectedLines();
		const bool passed = (expected == lines);



		std::filesystem::remove(filename);
		if (passed) {
			std::cout << "Test 3 Exporter: PASS:)\n ";

		}
		else {
			std::cout << "Test 3 Exporter: Fail:(\n";
			return false;
		}
		return passed;
	}
	catch (...) {
		std::cout << "Test 3 Exporter: Fail:(\n";
		return false;
	}
}

bool TestOverwrite() {

	const std::string filename = "benchmark_test.csv";
	try {
		std::ofstream file(filename);
		if (!file.is_open()) {
			std::cout << "Test 4 Exporter: Fail:(\n";
			return false;
		}

		file << "OLD_DATA\n";
		file.close();
		if (file.fail()) {
			throw std::runtime_error("Failed to prepare test file.");
		}

		const auto resulting = CreateTestResults();
		exportToCSV(resulting, filename);
		const auto results = ReadCSVLines(filename);
		const auto expected = CreateExpectedLines();
		const bool passed = (expected == results);
		std::filesystem::remove(filename);
		if (passed) {
			std::cout << "Test 4 Exporter: PASS:)\n ";

		}
		else {
			std::cout << "Test 4 Exporter: Fail:(\n";
			return false;
		}


		return passed;
	}
	catch (...) {
		std::cout << "Test 4: Fail:(\n";
		return false;
	}
}

bool TestInvalidPath() {
	const std::string directory = "nonexistent_test_directory";
	const std::string filename = directory + "/benchmark_test.csv";

	try {
		if (std::filesystem::exists(directory)) {
			std::cout << "Test 5 Exporter: FAIL:(\n";
			return false;
		}

		const auto results = CreateTestResults();

		try {
			exportToCSV(results, filename);
		}
		catch (const std::runtime_error&) {
			std::cout << "Test 5 Exporter: PASS:)\n";
			return true;
		}

		std::cout << "Test 5 Exporter: FAIL:(\n";
		return false;
	}
	catch (...) {
		std::cout << "Test 5 Exporter: FAIL:(\n";
		return false;
	}
}

export int RunExporterTests() {
	std::size_t count = 0;

	if (TestEmptyResults()) {
		count++;
	}
	if (TestSuccessfulExport()) {
		count++;
	};
	if (TestCSVContent()) {
		count++;
	}
	if (TestOverwrite()) {
		count++;
	}
	if (TestInvalidPath()) {
		count++;
	}

	std::cout << "BenchmarkExporter tests: "
		<< count << "/5 passed.\n";

	if (count != 5) {
		std::cout << "Fail:(\n";
		return 1;
	}
	return 0;
}