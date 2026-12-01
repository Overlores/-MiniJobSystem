export module ResultStorage;

import std;

import JobTypes;



export class ResultStorage {

private:
	std::vector<JobRecord> jb;
	std::mutex mtx;
public:

	void addResult(JobRecord&& conteiner) {
		std::lock_guard<std::mutex> lock(mtx);
		jb.push_back(std::move(conteiner));
	}

	std::vector<JobRecord> getResults() {

		std::lock_guard<std::mutex> lock(mtx);
		return jb;
	}
	
};