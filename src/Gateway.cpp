#include "../include/Gateway.h"

#include <iostream>
#include <thread>
#include <vector>

Gateway::Gateway()
{
    requestCounter = 0;

    logger.log(
        "API Gateway Started"
    );
}

long long Gateway::generateRequestId()
{
    return ++requestCounter;
}

void Gateway::processRequest(
    const Request& request
)
{
    statistics.addTotal();

    if (
        !keyManager.validateKey(
            request.clientId,
            request.apiKey
        )
    )
    {
        statistics.addUnauthorized();

        std::cout
            << "["
            << request.requestId
            << "] "
            << "401 UNAUTHORIZED"
            << " | Client: "
            << request.clientId
            << "\n";

        logger.logRequest(
            request,
            "401_UNAUTHORIZED"
        );

        return;
    }

    std::string plan =
        keyManager.getPlan(
            request.clientId
        );

    bool allowed =
        rateLimiter.allowRequest(
            request.clientId,
            request.endpoint,
            plan
        );

    if (allowed)
    {
        statistics.addAllowed();

        std::cout
            << "["
            << request.requestId
            << "] "
            << "200 OK"
            << " | "
            << request.clientId
            << " -> "
            << request.endpoint
            << "\n";

        logger.logRequest(
            request,
            "200_OK"
        );
    }
    else
    {
        statistics.addBlocked();

        std::cout
            << "["
            << request.requestId
            << "] "
            << "429 TOO MANY REQUESTS"
            << " | "
            << request.clientId
            << "\n";

        logger.logRequest(
            request,
            "429_RATE_LIMITED"
        );
    }
}

void Gateway::runBurstSimulation(
    const std::string& clientId,
    const std::string& apiKey,
    const std::string& endpoint,
    int count
)
{
    std::vector<std::thread>
        threads;

    for (
        int i = 0;
        i < count;
        i++
    )
    {
        long long id =
            generateRequestId();

        Request request(
            id,
            clientId,
            apiKey,
            endpoint,
            "GET",
            1
        );

        threads.push_back(
            std::thread(
                &Gateway::processRequest,
                this,
                request
            )
        );
    }

    for (
        std::size_t i = 0;
        i < threads.size();
        i++
    )
    {
        threads[i].join();
    }
}

void Gateway::addClient(
    const std::string& id,
    const std::string& key,
    const std::string& plan
)
{
    keyManager.addClient(
        id,
        key,
        plan
    );

    logger.log(
        "Client Added: "
        + id
    );
}

void Gateway::displayClients()
{
    keyManager.displayClients();
}

void Gateway::displayStatistics()
{
    statistics.display();
}