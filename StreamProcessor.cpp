#include "StreamProcessor.h"
#include <iostream>
#include <deque>
#include <numeric>

auto StreamProcessor::promise_type::get_return_object()
{
    return StreamProcessor{handle::from_promise(*this)};
}

StreamProcessor::Awaiter StreamProcessor::promise_type::await_transform(int value)
{
    return Awaiter(*this, value);
}

bool StreamProcessor::Awaiter::await_suspend(std::coroutine_handle<>)
{
    if (p.last_count < 3)
    {
        p.last_values[p.last_count++] = value;
    }
    else
    {
        p.last_values[0] = p.last_values[1];
        p.last_values[1] = p.last_values[2];
        p.last_values[2] = value;
    }

    bool should_suspend = false;

    if (p.last_count >= 3)
    {
        if (p.last_values[0] == p.last_values[1] &&
            p.last_values[1] == p.last_values[2])
        {
            should_suspend = true;
        }
    }

    if (should_suspend)
        ++p.stops;

    return should_suspend;
}

int StreamProcessor::current_stops() const
{
    if (coro) return coro.promise().stops;
    throw std::runtime_error("Coroutine destroyed");
}

StreamProcessor run_stream_processor()
{
    std::deque<int> buffer;

    std::cout << "Enter integers (non-number to stop): " << std::endl;

    while (true)
    {
        int x;

        if (!(std::cin >> x))
        {
            if (std::cin.fail() && !std::cin.eof())
            {
                std::cin.clear();
            }
            co_return 0;
        }

        buffer.push_back(x);
        if (buffer.size() > 10)
            buffer.pop_front();

        long long sum = 0;
        for (int v : buffer) sum += v;
        double avg = static_cast<double>(sum) / buffer.size();

        std::cout << "Input: " << x
                  << " | Average of last " << buffer.size() << "): " << avg << std::endl;

        co_await x;
    }
}

void demo_stream_processor()
{
    StreamProcessor processor = run_stream_processor();
    int last_stops = 0;

    while (processor.in_progress())
    {
        int current = processor.current_stops();

        if (current > last_stops)
        {
            std::cout << "\nPaused: the same number was entered 3 times in a row" << std::endl;
            std::cout << "Resuming...\n" << std::endl;
            last_stops = current;
        }

        processor.move_next();
    }

    std::cout << "Processing finished. Total suspensions: "
              << processor.current_stops() << std::endl;
}