#pragma once

// Интерфейс класса TFuture
#include <iostream>         // std::cout, std::endl
#include <coroutine>        // std::coroutine_handle<>
#include <thread>           // std::thread


template <typename T>
class TFuture
{
public:
    struct promise_type;

    using handle_type = std::coroutine_handle<promise_type>;
    handle_type coro;

    TFuture(handle_type h)
        : coro(h)
    {
    }


    ~TFuture()
    {
        if (coro)
        {
            coro.destroy();
        }
    }

    // получение фьючерса из промиса
    // когда понадобится результат вычисления корутина
    T getTFuture()
    {
        std::cout << "TFuture::getTFuture():\t\t ";
        std::cout << "std::this_thread::get_id(): ";
        std::cout << std::this_thread::get_id() << '\n';


        std::thread t([this] {coro.resume(); });
        t.join();

        return coro.promise().result;
    }



    struct promise_type
    {
        promise_type()
        {
            std::cout << "promise_type::promise_type():\t ";
            std::cout << "std::this_thread::get_id(): ";
            std::cout << std::this_thread::get_id() << '\n';
        }

        ~promise_type()
        {
            std::cout << "promise_type::~promise_type():\t ";
            std::cout << "std::this_thread::get_id(): ";
            std::cout << std::this_thread::get_id() << '\n';
        }

        T result;

        auto get_return_object()
        {
            return TFuture{ handle_type::from_promise(*this) };
        }

        void return_value(T v)
        {
            std::cout << "\npromise_type::return_value():\t ";
            std::cout << "std::this_thread::get_id(): ";
            std::cout << std::this_thread::get_id() << '\n';

            std::cout << v << std::endl;
            result = v;
        }

        std::suspend_always initial_suspend()
        {
            std::cout << "promise_type::initial_suspend(): ";
            std::cout << "std::this_thread::get_id(): ";
            std::cout << std::this_thread::get_id() << '\n';

            return {};
        }

        std::suspend_always final_suspend() noexcept
        {
            std::cout << "\npromise_type::final_suspend():\t ";
            std::cout << "std::this_thread::get_id(): ";
            std::cout << std::this_thread::get_id() << '\n';

            return {};
        }


        void unhandled_exception()
        {
            std::exit(1);
        }
    };  // end struct promise_type

};  // end class TFuture
