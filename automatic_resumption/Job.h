#pragma once

// Автоматическое возобновление ожидающей задачи

#include <coroutine>
#include <iostream>
#include <functional>
#include <random>

// генератор случайных чисел для await_ready()
std::random_device seed;
auto randGenerator = std::bind_front(std::uniform_int_distribution<>(0, 1),
                                    std::default_random_engine(seed())
);

// Переопределённый awaitable: std::suspend_always для вывода сообщений и rand()
//
// этот контроллер ожидания явно запускает приостановленные initial_suspend(),
// чтобы корутина выполнилась до конца без простоев
struct TSuspendAlways
{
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
        std::cout << "\tTSuspendAlways::await_ready()" << '\n';

        return randGenerator(); // рандомный 0, 1
    }

    bool await_suspend(std::coroutine_handle<> handle) const noexcept
    {
        std::cout << "\tTSuspendAlways::await_suspend()" << '\n';

        handle.resume();        // явный запуск приостановленной сопрограммы

        return true;
    }

    void await_resume() const noexcept
    {
        std::cout << "\tTSuspendAlways::await_resume()" << '\n';
    }
};  // end TSuspendAlways



class Job
{
public:
    struct promise_type;

    using handle_type = std::coroutine_handle<promise_type>;

    handle_type coro_;

    Job(handle_type h) : coro_(h)  {  }

    ~Job()  { if (coro_)  coro_.destroy(); }



    struct promise_type
    {
        auto get_return_object()
        {
            return Job{ handle_type::from_promise(*this) };
        }

        // TSuspendAlways явно запускает приостановленные initial_suspend(),
        // чтобы корутина выполнилась до конца без простоев
        TSuspendAlways initial_suspend()
        {
            std::cout << "\n\tTSuspendAlways initial_suspend()\tJob prepared\n";

            return { };
        }

        // приостановка корутины после выполненного тела корутины
        std::suspend_always final_suspend() noexcept
        {
            std::cout << "\tstd::suspend_always final_suspend()\tJob finished\n\n";

            return { };
        }

        void return_void() { }
        void unhandled_exception() { }

    };  // end struct promise_type

};  // end class Job
