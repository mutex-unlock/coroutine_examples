// main.cpp
// C++20: Автоматическое возобновление ожидающего объекта на отдельном потоке

#include <iostream>
#include <coroutine>
#include <thread>
#include <vector>

#include "Jop.h"


// корутина, которая никогда не останавливает своё выполнение,
// пока не выполнит свою работу
Job performJob(std::jthread& out)
{
    co_await TAwaitable {out};
}


int main()
{
    std::vector<std::jthread> jthreads(10);

    for (auto& jtr : jthreads)
    {
        performJob(jtr);
    }

    return 0;
}
