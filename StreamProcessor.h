#pragma once
#include <coroutine>
#include <stdexcept>
#include <exception>

class StreamProcessor
{
public:
    struct promise_type;
    using handle = std::coroutine_handle<promise_type>;

    bool in_progress() const { return coro && !coro.done(); }

    bool move_next() { return in_progress() ? (coro.resume(), !coro.done()) : false; }

    int current_stops() const;

    operator bool() const noexcept { return bool(coro); }

    struct Awaiter;

    struct promise_type
    {
        int result = 0;
        int stops = 0;

        int last_values[3] = {0, 0, 0};
        int last_count = 0;

        void unhandled_exception() { std::terminate(); }

        auto initial_suspend() { return std::suspend_never{}; }
        auto final_suspend() noexcept { return std::suspend_always{}; }

        void return_value(int value) { result = value; }

        auto get_return_object();

        Awaiter await_transform(int value);
    };

    class Awaiter
    {
    private:
        promise_type &p;
        int value;

    public:
        Awaiter(promise_type &p, int value) : p(p), value(value) {}

        bool await_ready() const { return false; }

        bool await_suspend(std::coroutine_handle<>);

        void await_resume() noexcept {}
    };

    StreamProcessor(StreamProcessor const &) = delete;
    StreamProcessor &operator=(StreamProcessor const &) = delete;

    StreamProcessor(StreamProcessor &&other) : coro(other.coro) { other.coro = nullptr; }
    ~StreamProcessor() { if (coro) coro.destroy(); }

private:
    StreamProcessor(handle h) : coro(h) {}
    handle coro;
};

StreamProcessor run_stream_processor();
void demo_stream_processor();