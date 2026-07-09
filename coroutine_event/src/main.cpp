// main.cpp:
// Синхронизация потоков с помощью сопрограмм

#include <iostream>

#include "Event.h"

// сопрограмма receiver()
// Параметр - ссылка на событие Event&
Task receiver(Event& evt)
{
    auto start = std::chrono::high_resolution_clock::now();

    co_await evt;

    std::cout << "Got the notification! " << '\n';

    auto stop = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> elapsed = stop - start;

    std::cout << "Waited " << elapsed.count() << " seconds." << '\n';

}   // end coroutine received()

using namespace std::chrono_literals;

int main()
{
    std::cout << '\n';
    std::cout << "Notification before waiting" << '\n';

    Event event_1{};

    // событие происходит до того, как сопрограмма начинает его ожидать
    auto senderThread_1 = std::thread([&event_1] { event_1.notify(); });

    // сопрограмма начинает ожидать событие
    auto receiverThread_1 = std::thread(receiver,
                                        std::ref(event_1)
    );

    receiverThread_1.join();
    senderThread_1.join();


    std::cout << '\n';
    std::cout << "Notification after 2 second waiting" << '\n';

    Event event_2{};

    auto receiverThread_2 = std::thread(receiver,
                                        std::ref(event_2)
    );

    auto senderThread_2 = std::thread([&event_2] {
                                        std::this_thread::sleep_for(2s);
                                        event_2.notify();
    });

    receiverThread_2.join();
    senderThread_2.join();

    std::cout << '\n';

    return 0;
}
