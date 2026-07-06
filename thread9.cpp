#include <iostream>
#include <future>

int square(int x){
    return x*x;
}

int main()
{
    std::future<int> asyncFunction = std::async(square, 12);

    // Compute some work in the main thread while waiting
    // for async function to compute in the background
    for (int i = 0; i < 10; i++){
        std::cout << square(i) << std::endl;
    }

    // We are blocked at the 'get' operation until our result
    // has computed. We cannot proceed further
    int result = asyncFunction.get();

    std::cout << "Result is : " << result << std::endl;

    return 0;
}