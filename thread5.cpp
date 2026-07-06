#include <iostream>
#include <thread>
#include <vector>
#include <mutex>

std::mutex gLock;
static int shared_value = 0; // globally accessible to all threads in this cpp file

void shared_value_increment() 
{
    gLock.lock();
        // Code between the lock() and unlock() is atomic
        // or critical, only one thread can access it at a time
        shared_value = shared_value + 1;
    gLock.unlock();
}


int main() 
{
    std::vector<std::thread> threads;
    for (int i = 0; i < 1000; i++) {
        threads.push_back(std::thread(shared_value_increment));
    }

    for (int i = 0; i < 1000; i++) {
        threads[i].join();
    }

    std::cout << "Shared value: " << shared_value << std::endl;
    return 0;
}