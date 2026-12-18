export module Menu;

import std;
import BenchMarkRunner;
import ThreadPoolTests;
import BenchmarkRunnerTests;
import BenchmarkStaticsTests;
import BenchmarksTests;
import JobTest;
import BenchMarkStore;
import BestStorageTest;
import BenchmarkTypes;
import BenchmarkExporter;
import BenchmarkExporterTest;

export class Menu {
private:
    BenchMarkStorages benchstore;
	void showMenu() {
		std::cout << "===== MINI JOB SYSTEM v0.4 =====\n"
			<< "1. Run standard benchmark\n"
			<< "2. Run custom benchmark\n"
			<< "3. View benchmark results\n"
			<< "4. Export results to CSV\n"
			<< "5. Run tests\n"
			<< "0. Exit\n"
			<< "Select an option: ";
	}

    void runTest() {

      const int analyz = BenchMarkAnalysisTest();
        const int benchMarks = BenchMarkTestes();
        const int BenchTests = BenchTests2();
        const int RunThread = RunThreadsTests();
        const int resultusic = RunStorageTests();
        const int resultizi = RunExporterTests();
        
        if (analyz == 0 &&
            benchMarks == 0 &&
            BenchTests == 0 &&
            RunThread == 0 &&
            resultusic == 0 &&
            resultizi == 0)
        {
            std::cout << "All tests passed successfully!:)\n";
        }
        else {
            std::cout << "Some tests failed.:(\n";
            }
        }

    void viewResults() {
        if (benchstore.empty()) {
            std::cout << "No benchmark results available.\n";
            return;
        }
        
            const auto& result = benchstore.getResults();
            PrintBenchmarkResults(result);
        
    }
    
    std::optional<std::uint64_t> readPositiveNumber(
        std::string_view view) {
        std::string input;
        std::uint64_t number{ 0 };

        while (true) {
            std::cout << view << '\n';
            if (!std::getline(std::cin, input)) {
                return std::nullopt;
            }

           auto result = std::from_chars(
           input.data(),
               input.data() + input.size(),
               number
           );

           if (result.ec == std::errc{}&&
               result.ptr == input.data() + input.size()&&
               number > 0) {
               return number;
           }
           std::cout << "Invalid input. Enter a positive integer.\n";

        }
    }

    void runCustomBenchmark() {
        BenchMarkConfig benchmark;
        auto tasks = readPositiveNumber("Enter task count: ");

        if (!tasks.has_value()) {
            return;
        }

        if (*tasks > std::numeric_limits<std::size_t>::max()) {
            std::cout << "Task count is too large.\n";
            return;
        }

        benchmark.tasks = static_cast<std::size_t>(*tasks);

        auto taskis = readPositiveNumber("Enter thread count: ");

        if (!taskis.has_value()) {
            return;
        }

        if (*taskis > std::numeric_limits<std::size_t>::max()) {
            std::cout << "Thread count is too large.\n";
            return;
        }

        benchmark.threads = static_cast<std::size_t>(*taskis);

        auto tasking = readPositiveNumber("Enter initialTests count: ");
        if (!tasking.has_value()) {
            return;
        }
        
        benchmark.initialTests = *tasking;

        auto taskingis = readPositiveNumber("Enter repeat count: ");

        if (!taskingis.has_value()) {
            return;
        }
        if (*taskingis > std::numeric_limits<std::size_t>::max()) {
            std::cout <<  "Repeat count is too large.\n";;
            return;
        }
        
        const std::size_t replays = static_cast<std::size_t>(*taskingis);

        
        benchstore.setResults(RunCustomBenchmark(benchmark, replays));

    }

    void exportResults() {
        const auto& results = benchstore.getResults();
        exportToCSV(results, "benchmark.csv");
            std::cout << "Results successfully exported to benchmark.csv! :)\n";
        
    }

public:
    void run() {
        int choice = 0;

        do {
            showMenu();
            std::cin >> choice;

            if (std::cin.eof() || std::cin.bad()) {
                return;
            }

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n');

                std::cout << "Invalid input. Try again.\n";
                continue;
            }

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            switch (choice) {
            case 0:
                std::cout << "Goodbye!:)\n";
                return;
            case 1:
                std::cout << "Run standard benchmark\n";
                try { 
                    benchstore.setResults(RunBenchmark(5));
                }
                catch (const std::exception& error) {
                    std::cout << "Error: " << error.what() << '\n';
                }
                catch (...) {
                    std::cout << "Error:(\n";
                }
                break;
            case 2:
                try {
                    runCustomBenchmark();
                }
                catch (const std::exception& error) {
                    std::cout << "Error: " << error.what() << '\n';
                }
                catch (...) {
                    std::cout << "Error:(\n";
                }
                break;
            case 3:
                try {
                    viewResults();
                }
                catch (const std::exception& error) {
                    std::cout << "Error: " << error.what() << '\n';
                }
                catch (...) {
                    std::cout << "Error:(\n";
                }
                break;
            case 4:
                try {
                    exportResults();
                }
                catch (const std::exception& error) {
                    std::cout << "Error: " << error.what() << '\n';
                }
                catch (...) {
                    std::cout << "Error:(\n";
                }
                break;
            case 5:
                try {
                     runTest();
                }
                catch (const std::exception& error) {
                    std::cout << "Error: " << error.what() << '\n';
                }
                catch (...) {
                    std::cout << "Error:(\n";
                }
                break;
            default:
                std::cout << "Invalid menu option\n";
                break;
            }

        } while (true);
    }
};