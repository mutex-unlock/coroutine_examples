#pragma once

// программа демонстрирующая работу оператора co_await

#include <iostream>
#include <coroutine>

// Переопределённые awaitable: std::suspend_always и std::suspend_never
// для вывода сообщений

struct TSuspendAlways
{
    bool await_ready() const noexcept
    {
        std::cout << "\n\tstruct TSuspendAlways -> suspend_always::await_ready()" << '\n';
        return false;
    }

    void await_suspend(std::coroutine_handle<>) const noexcept
    {
        std::cout << "\n\tstruct TSuspendAlways -> suspend_always::await_suspend()" << '\n';
    }

    void await_resume() const noexcept
    {
        std::cout << "\n\tstruct TSuspendAlways -> suspend_always::await_resume()" << '\n';
    }
};  // end TSuspendAlways

struct TSuspendNewer
{
    bool await_ready() const noexcept
    {
        std::cout << "\n\tstruct TSuspendAlways -> suspend_newer::await_ready()" << '\n';
        return true;
    }

    void await_suspend(std::coroutine_handle<>) const noexcept
    {
        std::cout << "\n\tstruct TSuspendAlways -> suspend_newer::await_suspend()" << '\n';
    }

    void await_resume() const noexcept
    {
        std::cout << "\n\tstruct TSuspendAlways -> suspend_newer::await_resume()" << '\n';
    }
};  // end TSuspendNewer


class Job
{
public:
    struct promise_type;

    using handle_type = std::coroutine_handle<promise_type>;
    handle_type coro;

    Job(handle_type h) : coro(h)
    {
        std::cout << "\n\tclass 'Job' -> Constructor Job()" << '\n';
    }

    ~Job()
    {
        std::cout << "\n\tclass 'Job' -> Destructor ~Job()" << '\n';
        if (coro) coro.destroy();
    }

    void start()
    {
        std::cout << "\n\tclass 'Job' -> void start()" << '\n';
        coro.resume();
    }


    struct promise_type
    {
        auto get_return_object()
        {
            std::cout << "\n\t\tclass 'Job' -> struct 'promise_type' -> get_return_object()";
            return Job{ handle_type::from_promise(*this) };
        }

        TSuspendAlways initial_suspend()
        {
            std::cout << "\n\t\tclass 'Job' -> struct 'promise_type' -> suspend_always initial_suspend() - Job prepared" << '\n';

            return {};
        }

        TSuspendAlways final_suspend() noexcept
        {
            std::cout << "\n\t\tclass 'Job' -> struct 'promise_type' -> suspend_always final_suspend() - Job finished" << '\n';

            return {};
        }

        void return_void() {  }

        void unhandled_exception() {  }

    };  // end struct promise_type

};  // end class Job
