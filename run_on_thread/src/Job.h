#pragma once

// C++20: Автоматическое возобновление ожидающего объекта на отдельном потоке

#include <coroutine>
#include <iostream>
#include <functional>
#include <random>
#include <thread>
#include <syncstream>   // C++20: потокобезопасный std::cout


// генератор случайных чисел (ГСЧ) для await_ready()
std::random_device seed;
auto randGenerator = std::bind_front(std::uniform_int_distribution<>(0, 1),
                                     std::default_random_engine(seed())
);

std::osyncstream syncStream(std::cout); // C++20:потокобезопасный std::cout



// Переопределённый awaitable
struct TAwaitable
{
    std::jthread& outerThread;

    /*  если await_ready() возвращает true, то запускается await_resume() и
     *  сопрограмма возобновляет своё выполнение
     *
     *  если await_ready() возвращает false, то запускается await_suspend() и
     *  сопрограмма приостанавливает своё выполнение до следующего вызова
     *  функции await_ready(),
     *  либо до явного вызова функций await_resume(), или coro.resume().
     */
    bool await_ready() const noexcept
    {
        auto result = randGenerator();

        /* если ГСЧ вернул 1, то (executed) + await_resume()
         *
         * если ГСЧ вернул 0, то (suspended) + явный запуск корутины handle.resume()
         */
        if (result)
        {
            syncStream << " (executed) " << '\n';
        }
        else
        {
            syncStream << " (suspended) " << '\n';
        }

        return result;
    }

    void await_suspend(std::coroutine_handle<> handle)
    {
        // явный запуск корутины handle.resume() в отдельном потоке
        outerThread = std::jthread([handle] {handle.resume(); });
    }

    void await_resume() {  }

};  // end TSuspendAlways


class Job
{
public:
    static inline int staticJobCounter{ 1 };

    Job()
    {
        ++ staticJobCounter;
    }


    struct promise_type
    {
        int jobNumber{ staticJobCounter };

        Job get_return_object() { return {  }; }


        std::suspend_never initial_suspend()
        {
            syncStream << "Job " << jobNumber << " prepared on thread ";
            syncStream << std::this_thread::get_id();

            return { };
        }

        std::suspend_never final_suspend() noexcept
        {
            syncStream << "Job " << jobNumber << " finished on thread ";
            syncStream << std::this_thread::get_id() << '\n';

            return { };
        }

        void return_void() {}
        void unhandled_exception() {}

    };  // end struct promise_type
};  // end class Job
