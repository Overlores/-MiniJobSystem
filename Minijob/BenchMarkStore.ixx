export module BenchMarkStore;

import std;

import BenchmarkTypes;

export class BenchMarkStorages {
private:
	std::vector<BenchMarkStatistics> recordiss;

public:

	void setResults(std::vector<BenchMarkStatistics>&& set) {
		recordiss = std::move(set);
	}
	const std::vector<BenchMarkStatistics>& getResults() const noexcept{
		return recordiss;
	}

	bool empty() const noexcept{

		return recordiss.empty();
	}
};