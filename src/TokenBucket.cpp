#include "../include/TokenBucket.h"

#include <algorithm>

TokenBucket::TokenBucket(
    double cap,
    double rate
)
{
    capacity = cap;
    refillRate = rate;

    tokens = capacity;

    lastRefill =
        std::chrono::steady_clock::now();
}

void TokenBucket::refill()
{
    auto now =
        std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsed =
        now - lastRefill;

    tokens = std::min(
        capacity,
        tokens + elapsed.count() * refillRate
    );

    lastRefill = now;
}

bool TokenBucket::allowRequest()
{
    std::lock_guard<std::mutex>
        lock(bucketMutex);

    refill();

    if (tokens >= 1.0)
    {
        tokens--;

        return true;
    }

    return false;
}

double TokenBucket::getAvailableTokens()
{
    std::lock_guard<std::mutex>
        lock(bucketMutex);

    refill();

    return tokens;
}