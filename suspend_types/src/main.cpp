// main.cpp:
//

// Типы awaitable: std::suspend_always, std::suspend_never

#include <iostream>

#include "Job.h"


// корутина демонстрирующая работу оператора co_await
Job prepareJob()
{
    std::cout << "\n::prepareJob() {start body of coroutine:}" << '\n';
    co_await TSuspendNewer();
}


int main()
{
    std::cout << "::main() ===== Before job coroutine" << '\n';


    auto job = prepareJob();
    std::cout << "\n::main() ===== Job coroutine" << '\n';
    job.start();


    std::cout << "::main() ===== After job coroutine" << '\n';

    return 0;
}   // end main()
