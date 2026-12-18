export module MonteCarloJob;


import std;

import Job;

import JobTypes;

export class MonteCarloJob : public Job {
private:
	const std::uint64_t tests;
	double result = 0;
public:
	explicit MonteCarloJob(std::uint64_t tests)
		:tests(tests)
	{
		if (tests == 0)
		{
			throw std::invalid_argument("Недопустимо нулевое количество испытаний:(\n");
		}
	}

	void execute() override {

		std::uint64_t insideCount = 0;
		std::random_device rd;
		std::mt19937_64 generator(rd());
		std::uniform_real_distribution<double> dist(-1.0, 1.0);

		for (std::uint64_t i = 0; i < tests; ++i) {

			const double x = dist(generator);
			const double y = dist(generator); 

			if ((x * x) + (y * y) <= 1)
			{
				insideCount++;
			}
		}

		result = 4 * (insideCount / static_cast<double>(tests));
	}

	JobType getType() const noexcept override 
	{
		return JobType::MonteCarlo;
	}

	JobResult getResult() const override {
		return result;
	}

};