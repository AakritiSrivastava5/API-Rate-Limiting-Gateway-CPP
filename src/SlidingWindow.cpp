#include "../include/SlidingWindow.h"

SlidingWindow::SlidingWindow(
    int maxReq,
    int seconds
)
{
    maxRequests = maxReq;
    windowSeconds = seconds;
}

bool SlidingWindow::allowRequest()
{
    std::lock_guard<std::mutex>
        lock(slidingMutex);

    auto now =
        std::chrono::steady_clock::now();

    while (!requests.empty())
    {
        auto oldest =
            requests.front();

        auto difference =
            std::chrono::duration_cast<
                std::chrono::seconds
            >(
                now - oldest
            ).count();

        if (difference >= windowSeconds)
        {
            requests.pop();
        }
        else
        {
            break;
        }
    }

    if (
        static_cast<int>(
            requests.size()
        ) < maxRequests
    )
    {
        requests.push(now);

        return true;
    }

    return false;
}