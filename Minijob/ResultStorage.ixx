export module ResultStorage;

import std;

import JobTypes;



export class ResultStorage {

private:
	std::vector<JobRecord> recording;
	mutable std::mutex mtx;
public:

	void addResult(JobRecord&& record) {
		std::lock_guard<std::mutex> lock(mtx);
		recording.push_back(std::move(record));
	}

	 std::vector<JobRecord> getResults() const {

		std::lock_guard<std::mutex> lock(mtx);
		return recording;
	}
	
};