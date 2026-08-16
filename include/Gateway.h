#ifndef GATEWAY_H
#define GATEWAY_H

#include <atomic>

#include "Request.h"
#include "APIKeyManager.h"
#include "RateLimiter.h"
#include "Logger.h"
#include "Statistics.h"
#include "RequestQueue.h"

class Gateway
{
private:
    APIKeyManager keyManager;
    RateLimiter rateLimiter;
    Logger logger;
    Statistics statistics;

    std::atomic<long long>
        requestCounter;

public:
    Gateway();

    long long generateRequestId();

    void processRequest(
        const Request& request
    );

    void runBurstSimulation(
        const std::string& clientId,
        const std::string& apiKey,
        const std::string& endpoint,
        int requestCount
    );

    void addClient(
        const std::string& id,
        const std::string& key,
        const std::string& plan
    );

    void displayClients();

    void displayStatistics();
};

#endif