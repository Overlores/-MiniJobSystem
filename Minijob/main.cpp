import std;
import BenchmarksTests;
import ThreadPoolTests;
import BenchmarkRunnerTests;
import BenchmarkStaticsTests;
import BenchMarkRunner;

int main() {

	std::system("chcp 65001>nul");


	if (RunThreadsTests() == 1 || 
		BenchMarkTestes() == 1 ||
		BenchTests2() == 1 ||
		BenchMarkAnalysisTest() == 1 )
	{
		return 1;
	}

	RunBenchmark(30);
	



	return 0;
}
