#ifndef RATE_LIMITER_H
#define RATE_LIMITER_H

#include <unordered_map>
#include <memory>
#include <string>
#include <mutex>

#include "TokenBucket.h"
#include "FixedWindow.h"
#include "SlidingWindow.h"

class RateLimiter
{
private:
    std::unordered_map<
        std::string,
        std::unique_ptr<TokenBucket>
    > tokenBuckets;

    std::unordered_map<
        std::string,
        std::unique_ptr<FixedWindow>
    > fixedWindows;

    std::unordered_map<
        std::string,
        std::unique_ptr<SlidingWindow>
    > slidingWindows;

    std::mutex limiterMutex;

public:
    bool allowRequest(
        const std::string& clientId,
        const std::string& endpoint,
        const std::string& plan
    );
};

#endif