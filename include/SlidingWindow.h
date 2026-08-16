#ifndef SLIDING_WINDOW_H
#define SLIDING_WINDOW_H

#include <queue>
#include <chrono>
#include <mutex>

class SlidingWindow
{
private:
    int maxRequests;
    int windowSeconds;

    std::queue<
        std::chrono::steady_clock::time_point
    > requests;

    std::mutex slidingMutex;

public:
    SlidingWindow(
        int maxRequests = 10,
        int seconds = 10
    );

    bool allowRequest();
};

#endif