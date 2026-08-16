#include "../include/FixedWindow.h"

FixedWindow::FixedWindow(
    int maxReq,
    int seconds
)
{
    requestCount = 0;
    maxRequests = maxReq;

    windowSize =
        std::chrono::seconds(seconds);

    windowStart =
        std::chrono::steady_clock::now();
}

void FixedWindow::resetWindowIfNeeded()
{
    auto now =
        std::chrono::steady_clock::now();

    if (now - windowStart >= windowSize)
    {
        requestCount = 0;
        windowStart = now;
    }
}

bool FixedWindow::allowRequest()
{
    std::lock_guard<std::mutex>
        lock(windowMutex);

    resetWindowIfNeeded();

    if (requestCount < maxRequests)
    {
        requestCount++;

        return true;
    }

    return false;
}