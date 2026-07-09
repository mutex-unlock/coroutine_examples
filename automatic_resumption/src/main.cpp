// main.cpp:
// Автоматическое возобновление ожидающей задачи

#include <iostream>

#include "Job.h"

// корутина, которая никогда не останавливает своё выполнение,
// пока не выполнит свою работу
Job performJob()
{
    co_await std::suspend_never();
}



int main()
{
    std::cout << "main()  Before jobs\n\n";

    performJob();
    performJob();
    performJob();
    performJob();
    performJob();

    std::cout << "main()  After jobs\n" << std::endl;

    return 0;
}
