export module FailJob;

import std;

import Job;

import JobTypes;

export class FailJob : public Job {
public:
	void execute() override {
		throw 42;
	}

	JobResult getResult() const override{
		return 0.0;
	}

	JobType getType() const override{
		return JobType::Testing;
	}
};