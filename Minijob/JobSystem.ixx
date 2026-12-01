export module JobSystem;

import std;

import Job;

import JobTypes;

import ResultStorage;

export class JobSystem {
private:
	std::queue<std::unique_ptr<Job>> jobs;
	ResultStorage result;
public:
	void addJob(std::unique_ptr<Job> job) {
		if (job == nullptr)
		{
			throw std::invalid_argument("Ошибка!Пустой указатель\n");
		}
		else {
			jobs.push(std::move(job));
		}
	}

	void executeAll() {
		while(!jobs.empty()){

				std::unique_ptr<Job> job = std::move(jobs.front());
				jobs.pop();
				job->setStatus(JobStatus::Running);
				
				JobRecord jd;
				jd.id = job->getId();
				jd.type = job->getType();
				const auto start = std::chrono::steady_clock::now();
				try {
					
					job->execute();
					const auto end = std::chrono::steady_clock::now();
					jd.executionTime = end - start;
					jd.result = job->getResult();
					job->setStatus(JobStatus::Completed);
					
					
				}
				catch (const std::exception& error)
				{
				
					
					const auto end = std::chrono::steady_clock::now();
					jd.executionTime = end - start;
					job->setStatus(JobStatus::Failed);
					jd.errorMessage = error.what();
					jd.result.reset();

				}
				catch (...) {
					
					const auto end = std::chrono::steady_clock::now();
					jd.executionTime = end - start;
					job->setStatus(JobStatus::Failed);
					jd.errorMessage = "Неизвестное исключение:(";
					jd.result.reset();
				}
				jd.status = job->getStatus();
				result.addResult(std::move(jd));
		}
	}

	std::vector<JobRecord> getResults(){
		return result.getResults();
	}
};