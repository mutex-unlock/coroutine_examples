#pragma once

// ИНТЕРФЕЙС классов Event и Awaiter
// Синхронизация потоков с помощью сопрограмм

#include <iostream>
#include <functional>
#include <string>
#include <stdexcept>
#include <chrono>

#include <coroutine>
#include <atomic>
#include <thread>

// ========================== ИНТЕРФЕЙС класса Event ==========================
class Event
{
public:
    Event() = default;

    Event(const Event&) = delete;
    Event(Event&&) = delete;
    Event& operator= (const Event&) = delete;
    Event& operator= (Event&&) = delete;

    class Awaiter;                              // класс - контроллер ожидания
    Awaiter operator co_await() const noexcept; // возвращает контроллер ожидания

    void notify() noexcept;

private:
    friend class Awaiter;

    // suspendedWaiter_ - идентифицирует контроллер ожидания (awaiter), которому адресовано оповещение
    mutable std::atomic<void*> suspendedWaiter_ = nullptr;

    // notified_ - состоялось ли оповещение
    // устанавливается в Event::notify()
    mutable std::atomic<bool> notified_ = false;

};  // end class Event


// =============== ИНТЕРФЕЙС контроллера ожидания class Awaiter ===============
class Event::Awaiter
{
public:
    Awaiter(const Event& rhs) : event_(rhs) {  }

    // Оповещает о том, что результат вычислений готов
    bool await_ready() const;

    // Вызывается при приостановке сопрограммы
    // и управляет последующим возобновлением её работы
    bool await_suspend(std::coroutine_handle<> coroHandle) noexcept;

    // Вызывается при возобновлении работы сопрограммы
    // и устанавливает результат оператора co_await
    void await_resume() noexcept {  }

private:
    friend class Event;

    const Event& event_;
    std::coroutine_handle<> coroutineHandle_;

};  // end class Event::Awaiter



// ==================== ИНТЕРФЕЙС и РЕАЛИЗАЦИЯ сопрограммы ====================
struct Task
{
    struct promise_type     // Объект-обещание
    {
        // Возвращает возобновляемый объект, связанный с данным обещанием
        Task get_return_object() { return {}; }

        // Определяет, находится ли сопрограмма в приостановленном состоянии
        // сразу после запуска
        std::suspend_never initial_suspend() { return {}; }

        // Определяет, находится ли сопрограмма в приостановленном состоянии
        // сразу перед завершением
        std::suspend_never final_suspend() noexcept { return {}; }

        // Вызывается оператором co_return
        void return_void() {  }

        // Вызывается при возникновении исключения
        void unhandled_exception() {  }

    };  // end struct promise_type
};  // end struct Task
