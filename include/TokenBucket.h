#ifndef TOKEN_BUCKET_H
#define TOKEN_BUCKET_H

#include <chrono>
#include <mutex>

class TokenBucket
{
private:
    double tokens;
    double capacity;
    double refillRate;

    std::chrono::steady_clock::time_point lastRefill;

    std::mutex bucketMutex;

    void refill();

public:
    TokenBucket(
        double capacity = 10.0,
        double refillRate = 1.0
    );

    bool allowRequest();

    double getAvailableTokens();
};

#endif