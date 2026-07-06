#include <iostream>
#include <thread>
#include <mutex>
#include <future>
#include <chrono>

bool bufferedFileLoader()
{
    size_t bytesLoaded = 0;
    while(bytesLoaded < 20000){
        std::cout << "Thread: loading file..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
        bytesLoaded+=1000;
    }
    return true;
}

int main()
{
    std::future<bool> backgroundThread = std::async(std::launch::async, bufferedFileLoader);

    std::future_status status;

    // Our main program loop
    while (true){
        std::cout << "The main thread is running" << std::endl;

        // Artificial sleep for program
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        
        status = backgroundThread.wait_for(std::chrono::milliseconds(1));

        // If background thread has completed
        if (status == std::future_status::ready){
            std::cout << "Our data is ready" << std::endl;
            break;
        }
    }
    return 0;
}