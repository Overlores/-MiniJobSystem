export module ThreadPool;

import Job;

import std;

import JobTypes;

import ResultStorage;

export class ThreadPool {
private:
    std::size_t activeJobs = 0;
    std::mutex mtx;
    std::mutex stopMtx;
    std::condition_variable cv;
    std::queue<std::unique_ptr<Job>> jobs;
    ResultStorage rs;
    bool stopping = false;
    bool critical = false;
    const bool simulateCriticalError = false;
    std::condition_variable doneCv;
    std::vector<std::jthread> workers;

    void handleCriticalError() {
        {
            std::lock_guard<std::mutex> lock(mtx);
            critical = true;
            stopping = true;
            activeJobs--;

        }
        doneCv.notify_all();
        cv.notify_all();

    }


    void workerLoop(std::stop_token st) {
        while (!st.stop_requested()) {
            std::unique_ptr<Job> uniq;

            {
                std::unique_lock<std::mutex> lock(mtx);
                cv.wait(lock, [this, &st]() {
                    return st.stop_requested() || !std::empty(jobs) || critical;
                    });
                if (st.stop_requested() || critical)
                {
                    return;
                }

                uniq = std::move(jobs.front());
                jobs.pop();
                activeJobs++;
            }

            try {
                JobRecord jds;
                jds.id = uniq->getId();
                jds.type = uniq->getType();

                const auto start = std::chrono::steady_clock::now();
                try {
                    uniq->setStatus(JobStatus::Running);
                    uniq->execute();
                    const auto end = std::chrono::steady_clock::now();
                    jds.executionTime = end - start;
                    jds.result = uniq->getResult();
                    uniq->setStatus(JobStatus::Completed);
                }
                catch (const std::exception& except) {
                    const auto end = std::chrono::steady_clock::now();
                    uniq->setStatus(JobStatus::Failed);
                    jds.errorMessage = except.what();
                    jds.executionTime = end - start;
                    jds.result.reset();

                }

                catch (...) {
                    const auto end = std::chrono::steady_clock::now();
                    uniq->setStatus(JobStatus::Failed);
                    jds.errorMessage = "Неизвестное исключение:(\n";
                    jds.executionTime = end - start;
                    jds.result.reset();
                }
                jds.status = uniq->getStatus();
                if (simulateCriticalError)
                {
                    throw std::bad_alloc();
                }
                rs.addResult(std::move(jds));

            }
            catch (...)
            {
                handleCriticalError();
                return;
            }
                {
                    std::lock_guard<std::mutex> lock(mtx);
                    activeJobs--;
                    if (jobs.empty() && activeJobs == 0) {
                        doneCv.notify_all();
                    }

                }
        }
    }

   


public:
	explicit ThreadPool(std::size_t threadcount, bool criticals = false) : simulateCriticalError(criticals){
        if (threadcount == 0)
        {
            throw std::invalid_argument("Thread count must be greater than zero:(");
        }
        workers.reserve(threadcount);
        
        try {
            for (std::size_t st = 0; st < threadcount; st++)
            {
                workers.emplace_back(
                    [this](std::stop_token token) {
                        workerLoop(token);
                    });

            }

            
        }
        catch (...) {
            stopPool();
            throw;
        }
	}

    void addJob(std::unique_ptr<Job> ptr) {
        if (!ptr) {
            throw std::invalid_argument( "Job pointer must not be null");
        }

        {
            std::lock_guard<std::mutex> lock(mtx);
            if (stopping) {
                throw std::runtime_error("Thread pool is stopping or stopped");
            }
            jobs.push(std::move(ptr));
           
            
        }
        cv.notify_one();
        
    }

    bool waitAll() {

        {
            std::unique_lock<std::mutex> lock(mtx);

            doneCv.wait(lock, [this]() {
                return (jobs.empty() && activeJobs == 0) || (critical);
                });
            if (critical) {
                return false;
            }
        }
        return true;
    }
    
        void stopPool() {
            {
                std::lock_guard<std::mutex> stoplock(stopMtx);
                {
                    std::unique_lock<std::mutex> lock(mtx);
                    stopping = true;
                }
                if (!waitAll()) {

                    std::lock_guard<std::mutex> lock(mtx);
                    while (!jobs.empty()) {

                        jobs.pop();
                    }


                }

                {
                    std::unique_lock<std::mutex> lock(mtx);
                    for (auto& it : workers)
                    {
                        it.request_stop();
                    }
                }
                cv.notify_all();

                
                   
                    for (auto& it : workers)
                    {
                        if (it.joinable()) {
                            it.join();
                        }

                    }
                
            }
        }
    
    std::vector<JobRecord> getResults() {
        return rs.getResults();
     }

  


    ~ThreadPool() {
        stopPool();
    }
};