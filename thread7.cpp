#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <atomic>


static std::atomic<int> shared_value = 0;

void shared_value_increment()
{
    // Atomics support specialized member functions
    // operator++ & operator+= is overloaded
    // Cannot do <shared_value = shared_value + 1;> as it is not supported
    // (NEED to use shared_value ++ OR shared_value+=1)
    shared_value++;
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