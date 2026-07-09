// main.cpp:
//

#include <iostream>

#include "Future.h"

// "Ленивый" фьючерс
TFuture<int> createFuture()
{
    std::cout << "\n\n***Corutine start***";
    co_return 2026;
}


int main()
{
    std::cout << '\n';

    std::cout << "***main():\t\t\t ";
    std::cout << "std::this_thread::get_id(): ";
    std::cout << std::this_thread::get_id() << '\n';

    auto fut = createFuture();
    auto result = fut.getTFuture();

    std::cout << "\n\n***main():\n";
    std::cout << "Future 'result:' " << result << '\n' << std::endl;


    return 0;
}
