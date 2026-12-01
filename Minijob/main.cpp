import std;
import JobTypes;
import Job;
import MonteCarloJob;
import ResultStorage;
import JobSystem;
import FailJob;

int main(){

	system("chcp 65001>nul");

	JobSystem js;
	
	if (!std::empty(js.getResults()))
	{
		std::cout << "Хранилище не пусто:(\n";
		return 1;
	}

	js.addJob(std::make_unique<MonteCarloJob>(100));
	js.addJob(std::make_unique<MonteCarloJob>(1000));
	js.addJob(std::make_unique<FailJob>());
	js.addJob(std::make_unique<MonteCarloJob>(100000));
	js.addJob(std::make_unique<MonteCarloJob>(1000000));


	js.executeAll();
	{
		std::vector<JobRecord> jb = js.getResults();

		if (std::size(jb) != 5)
		{
			std::cout << "Ошибка:(\n";
			return 1;
		}

		std::size_t countCompleted = 0;
		std::size_t failedcount = 0;

		for (const auto& it : jb)
		{
			if (it.executionTime.count() < 0)
			{
				std::cout << "Ошибка:(\n";
				return 1;
			}

			if (it.type == JobType::MonteCarlo)
			{
				if (it.status != JobStatus::Completed) {
					std::cout << "Неверный статус!\n";
					return 1;
				}
				if (!it.result.has_value())
				{
					std::cout << "Ошибка:(\n";
					return 1;
				}
				if (!it.errorMessage.empty()) {
					std::cout << "Ошибка:(\n";
					return 1;
				}
				
				std::cout << "Успех\n";
				countCompleted++;
			}
			else if (it.type == JobType::Testing)
			{
				if (it.status != JobStatus::Failed) {
					std::cout << "Ошибка:(\n";
					return 1;
				}

				if (it.result.has_value())
				{
					std::cout << "Ошибка:(\n";
					return 1;
				}
				if (it.errorMessage.empty())
				{
					std::cout << "Ошибка:(\n";
					return 1;
				}
				if (it.id != 3)
				{
					std::cout << "Ошибка:(\n";
					return 1;
				}


				std::cout << it.errorMessage << '\n';
				std::cout << "Исключение успешно обработано:)\n";
				failedcount++;
			}
			else {
				std::cout << "Другой тип задачи:(\n";
				return 1;
			}
		}
		if (countCompleted != 4 || failedcount != 1) {
			std::cout << "Несоответствие:(\n";
			return 1;
		}
		else {
			std::cout << "Счётчик MonteCaarlo: " << countCompleted << '\n';
			std::cout << "Счётчик Testing: " << failedcount << '\n';
		}


		js.executeAll();
		if (std::size(js.getResults()) != 5)
		{
			std::cout << "Ошибка:(\n";
			return 1;
		}
		else {
			std::cout << "Успешно!:)\n";
		}
	}
	return 0;
}
