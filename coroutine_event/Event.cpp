#include "Event.h"

// РЕАЛИЗАЦИЯ классов Event и Awaiter
// Синхронизация потоков с помощью сопрограмм

#include <stdexcept>
#include <coroutine>
#include <atomic>

// ========================= РЕАЛИЗАЦИЯ класса Event =========================
Event::Awaiter Event::operator co_await() const noexcept
{
    return Awaiter{ *this };
}


void Event::notify() noexcept
{
    this->notified_ = true;         // оповещение о событии состоялось

    // из атомарной переменной-члена извлекается адрес контроллера ожидания,
    // которому предназначенно оповещение
    auto* waiter = static_cast<Awaiter*>(suspendedWaiter_.load());

    // check if a waiter is available
    if (waiter != nullptr)
    {
        // resume the coroutine => await_resume
        waiter->coroutineHandle_.resume();
    }
}


// ============= РЕАЛИЗАЦИЯ контроллера ожидания class Awaiter ================
bool Event::Awaiter::await_ready() const
{
    // allow at most one waiter
    if (event_.suspendedWaiter_.load() != nullptr)
    {
        throw std::runtime_error("More than one waiter is not valid");
    }

    // event.notified == false; suspends the coroutine
    // event.notified == true; the coroutine is executed like a normal function
    return event_.notified_;
}


bool Event::Awaiter::await_suspend(std::coroutine_handle<> coroHandle) noexcept
{
    this->coroutineHandle_ = coroHandle;

    if (event_.notified_)
    {
        return false;
    }


    // store the waiter for later notification
    event_.suspendedWaiter_.store(this);

    return true;
}
