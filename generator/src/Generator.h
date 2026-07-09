#pragma once

// Генератор, успешно возвращающий каждый элемент

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <coroutine>        // std::coroutine_handle<promise_type>

template <class T>
class TGenerator
{
public:
    struct promise_type;

    using handle_type = std::coroutine_handle<promise_type>;
    handle_type coro;

    TGenerator(handle_type h) : coro(h) {  };

    ~TGenerator()
    {
        if (coro)
        {
            coro.destroy();
        }
    }

    TGenerator(const TGenerator&) = delete;
    TGenerator& operator= (const TGenerator&) = delete;

    TGenerator(TGenerator&& rhs)
        : coro(rhs.coro)
    {
        rhs.coro = nullptr;
    }

    TGenerator& operator= (TGenerator&& rhs)
    {
        this->coro = rhs.coro;
        rhs.coro   = nullptr;

        return *this;
    }

    T getNextValue()
    {
        coro.resume();

        return coro.promise().current_value_;
    }


    struct promise_type
    {
        promise_type() = default;
        ~promise_type() = default;

        std::suspend_always initial_suspend()
        {
            return {};
        }

        std::suspend_always final_suspend() noexcept
        {
            return {};
        }

        auto get_return_object()
        {
            return TGenerator{ handle_type::from_promise(*this) };
        }

        std::suspend_always yield_value(const T value)
        {
            current_value_ = value;

            return {};
        }

        void return_void() {  };

        void unhandled_exception()
        {
            std::exit(1);
        }

        T current_value_;
    };  // end struct promise_type

};  // end class TGenerator

// Генератор
// Здесь Cont::value_type – это зависимый шаблонный параметр,
// для которого компилятору нужна подсказка.
template <typename Container>
TGenerator<typename Container::value_type> getNext(Container cont)
{
    for (auto c : cont)
    {
        co_yield c;
    }
}
