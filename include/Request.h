#ifndef REQUEST_H
#define REQUEST_H

#include <string>
#include <chrono>

struct Request
{
    long long requestId;

    std::string clientId;
    std::string apiKey;
    std::string endpoint;
    std::string method;

    int priority;

    std::chrono::system_clock::time_point timestamp;

    Request(
        long long id,
        const std::string& client,
        const std::string& key,
        const std::string& ep,
        const std::string& reqMethod = "GET",
        int requestPriority = 1
    )
        : requestId(id),
          clientId(client),
          apiKey(key),
          endpoint(ep),
          method(reqMethod),
          priority(requestPriority),
          timestamp(std::chrono::system_clock::now())
    {
    }
};

#endif