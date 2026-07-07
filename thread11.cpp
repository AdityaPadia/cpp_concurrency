#include <iostream>
#include <mutex>
#include <thread>
#include <chrono>

std::mutex gLock;

void job1() {
    gLock.lock();
        std::cout << "Job 1 is executed" << std::endl;
    gLock.unlock();

}

void job2() {
    if (gLock.try_lock()){
        std::cout << "Job 2 is executed" << std::endl;
        gLock.unlock();
    }
    else {
        std::this_thread::sleep_for(std::chrono::seconds(5));
        if (gLock.try_lock()){
            std::cout << "Job 2 is executed on second try" << std::endl;
            gLock.unlock();
        }
    }
    
}


int main()
{
    std::thread thread1(job1);
    std::thread thread2(job2);

    thread1.join();
    thread2.join();
    return 0;
}