#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <condition_variable>

std::mutex gLock; // Global Lock
std::condition_variable gConditionVariable; // Global Condition Variable

int main()
{
    int result = 0;
    bool notified = false;

    // Reporting Thread
    // Must wait on work done by working thread
    std::thread reporter([&](){
        std::unique_lock<std::mutex> lock(gLock);
        while (!notified){
            gConditionVariable.wait(lock);
        }
        std::cout << "Reporter, result is : " << result << std::endl;
    });

    // Working Thread
    std::thread worker([&](){
        std::unique_lock<std::mutex> lock(gLock);
        // Do our work because we have the lock
        result = 41 + 1;

        //Work is done
        notified = true;
        std::this_thread::sleep_for(std::chrono::seconds(5));
        std::cout << "Work complete" << std::endl;
        
        //Wake up a thread that is waiting for some condition to be true
        gConditionVariable.notify_one();
    });

    reporter.join();
    worker.join();

    std::cout << "Program complete" << std::endl;

    return 0;
}