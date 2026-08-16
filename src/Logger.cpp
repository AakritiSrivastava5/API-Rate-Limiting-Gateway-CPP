#include "../include/Logger.h"

#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>

void Logger::log(
    const std::string& message
)
{
    std::lock_guard<std::mutex>
        lock(logMutex);

    std::ofstream file(
        "logs/gateway.log",
        std::ios::app
    );

    if (!file)
    {
        return;
    }

    std::time_t now =
        std::time(NULL);

    file
        << "["
        << std::put_time(
            std::localtime(&now),
            "%Y-%m-%d %H:%M:%S"
        )
        << "] "
        << message
        << "\n";
}

void Logger::logRequest(
    const Request& request,
    const std::string& status
)
{
    std::lock_guard<std::mutex>
        lock(logMutex);

    std::ofstream file(
        "logs/requests.csv",
        std::ios::app
    );

    if (!file)
    {
        return;
    }

    file
        << request.requestId
        << ","
        << request.clientId
        << ","
        << request.endpoint
        << ","
        << request.method
        << ","
        << request.priority
        << ","
        << status
        << "\n";
}