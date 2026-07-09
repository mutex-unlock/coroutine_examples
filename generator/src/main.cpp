// main.cpp:
// Генератор, успешно возвращающий каждый элемент

#include <iostream>
#include <string>
#include <vector>

#include "Generator.h"


int main()
{
    std::cout << '\n';

    std::string helloWorld = "Hello World!";
    auto generator1 = getNext(helloWorld);
    int size1 = static_cast<int>(helloWorld.size());
    std::cout << "Generator 1 (std::string):\n";
    for (int i = 0; i < size1; ++i)
    {
        std::cout << generator1.getNextValue() << " ";
    }
    std::cout << '\n' << std::endl;


    std::cout << "Generator 2 (Generator 1 < std::string.size()):\n";
    auto generator2 = getNext(helloWorld);
    for (int i = 0; i < 5; ++i)
    {
        std::cout << generator2.getNextValue() << " ";
    }
    std::cout << '\n' << std::endl;


    std::vector<int> vi = { 1, 2, 3, 4, 5, 6 };
    auto generator3 = getNext(vi);
    std::cout << "Generator 3 (std::vector<int>):\n";
    for (const auto& elem : vi)
    {
        std::cout << generator3.getNextValue() << " ";
    }
    std::cout << std::endl;


    return 0;
}   // end main()
