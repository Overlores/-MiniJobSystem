export module JobTypes;

import std;

export using JobResult = std::variant<double, std::int64_t, std::vector<int>, std::string>;

export enum class JobStatus : std::uint8_t {
	Pending,
	Running,
	Completed,
	Failed,
	Cancelled,
	
};

export enum class JobType : std::uint8_t {
	MonteCarlo,
	Sorting,
	PrimeNumbers,
	Sum,
	Testing,
	Unknown
};

export struct JobRecord {
	std::uint64_t id = 0;
	std::optional<JobResult> result;
	std::string errorMessage;
	std::chrono::duration<double> executionTime{ 0.0 };
	JobType type = JobType::Unknown;
	JobStatus status = JobStatus::Pending;
};