export module Job;

import std;

import JobTypes;



export class Job {
private:
	std::uint64_t id;
	inline static std::uint64_t counter = 0;
	JobStatus status;
public:
	explicit Job()
	 {
		counter++;
		id = counter;
		status = JobStatus::Pending;
	};
	 std::uint64_t getId() const {
		 return id;
	}
	 JobStatus getStatus() const {
		 return status;
	 }
	 void setStatus(JobStatus Status) {
		 status = Status;
	 }
	 virtual void execute() = 0;
	 virtual JobResult getResult() const = 0;
	 virtual JobType getType() const = 0;
	 virtual ~Job() = default;
	 Job(Job&& jobs) = delete;
	 Job(const Job& job) = delete;
	 Job& operator=(const Job& other) = delete;
	 Job& operator=(Job&& other) = delete;
};