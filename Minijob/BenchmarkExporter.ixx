export module BenchmarkExporter;

import std;
import BenchmarkTypes;
import BenchmarkAnalysis;

export void exportToCSV(const std::vector<BenchMarkStatistics>& results,const std::string& filename) {
	if (results.empty()) {
		throw std::invalid_argument("No benchmark results to export.:(\n");
	}

	BenchmarkAnalyz analyz;
	const auto maping = analyz.BenchSequentialMap(results);

	std::ofstream filenames(filename);

	if (!filenames.is_open()) {
		throw std::runtime_error("Failed to open CSV file.:(\n");
	}

	filenames << "tasks,threads,trials,measurements,"
		<< "min_time_sec,max_time_sec,avg_time_sec,"
		<< "speedup,efficiency_percent\n";

	for (const auto& result : results) {
		filenames << result.config.tasks << ','
			<< result.config.threads << ','
			<< result.config.initialTests << ','
			<< result.measurements << ','
			<< result.minTime.count() << ','
			<< result.maxTime.count() << ','
			<< result.averageTime.count() << ',';

		

		if (result.config.threads != 0) {
			auto resultis = analyz.TaskCalculation(
				maping.at({
					result.config.tasks,
					result.config.initialTests
					}),
				result
			);

			filenames << resultis.S << ',' << resultis.E;
		}
		else {
			filenames << ',';
		}
		filenames << '\n';
	}

	filenames.close();
	if (filenames.fail()) {
		throw std::runtime_error("Failed to write CSV file.:(");
	}

}