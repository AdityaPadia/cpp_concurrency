#include <iostream>
#include <thread>
#include <vector>

int main()
{
    auto lambda = [](int x) {
        std::cout << "Hello from thread!" << std::this_thread::get_id() << std::endl;
        std::cout << "Argument passed in " << x << std::endl;
    };

    // std::jthread requires C++20
    // std::jthread automatically calls join() in destructor
    // std::thread crashes program if not explicitly joined
    // std::jthread safely waits for the thread to finish

    // We don't need to write another loop to close the threads
    // jthreads are closed automatically when they reach the
    // end of their execution scope

    // std::vector<std::jthread> jthreads;
    // for (int i = 0; i < 10; i++)
    // {
    //     jthreads.push_back(std::jthread(lambda, i));
    // }

    std::cout << "Hello from main thread." << std::endl;

    return 0;
}