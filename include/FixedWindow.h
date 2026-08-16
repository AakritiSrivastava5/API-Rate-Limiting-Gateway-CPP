#ifndef FIXED_WINDOW_H
#define FIXED_WINDOW_H

#include <chrono>
#include <mutex>

class FixedWindow
{
private:
    int requestCount;
    int maxRequests;

    std::chrono::seconds windowSize;

    std::chrono::steady_clock::time_point windowStart;

    std::mutex windowMutex;

    void resetWindowIfNeeded();

public:
    FixedWindow(
        int maxRequests = 5,
        int seconds = 10
    );

    bool allowRequest();
};

#endif