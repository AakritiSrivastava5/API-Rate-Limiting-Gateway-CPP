#include "../include/RateLimiter.h"

bool RateLimiter::allowRequest(
    const std::string& clientId,
    const std::string& endpoint,
    const std::string& plan
)
{
    std::lock_guard<std::mutex>
        lock(limiterMutex);

    int limit = 5;
    double refillRate = 1.0;

    if (plan == "PREMIUM")
    {
        limit = 20;
        refillRate = 3.0;
    }
    else if (plan == "ENTERPRISE")
    {
        limit = 50;
        refillRate = 8.0;
    }

    std::string key =
        clientId + "_" + endpoint;

    if (endpoint == "/payment")
    {
        if (
            fixedWindows.find(key)
            ==
            fixedWindows.end()
        )
        {
            fixedWindows[key] =
                std::unique_ptr<FixedWindow>(
                    new FixedWindow(
                        limit,
                        10
                    )
                );
        }

        return
            fixedWindows[key]
                ->allowRequest();
    }

    if (endpoint == "/analytics")
    {
        if (
            slidingWindows.find(key)
            ==
            slidingWindows.end()
        )
        {
            slidingWindows[key] =
                std::unique_ptr<SlidingWindow>(
                    new SlidingWindow(
                        limit,
                        10
                    )
                );
        }

        return
            slidingWindows[key]
                ->allowRequest();
    }

    if (
        tokenBuckets.find(key)
        ==
        tokenBuckets.end()
    )
    {
        tokenBuckets[key] =
            std::unique_ptr<TokenBucket>(
                new TokenBucket(
                    limit,
                    refillRate
                )
            );
    }

    return
        tokenBuckets[key]
            ->allowRequest();
}