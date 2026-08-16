#include "../include/Statistics.h"

#include <iostream>
#include <iomanip>

Statistics::Statistics()
{
    total = 0;
    allowed = 0;
    blocked = 0;
    unauthorized = 0;
}

void Statistics::addTotal()
{
    std::lock_guard<std::mutex>
        lock(statisticsMutex);

    total++;
}

void Statistics::addAllowed()
{
    std::lock_guard<std::mutex>
        lock(statisticsMutex);

    allowed++;
}

void Statistics::addBlocked()
{
    std::lock_guard<std::mutex>
        lock(statisticsMutex);

    blocked++;
}

void Statistics::addUnauthorized()
{
    std::lock_guard<std::mutex>
        lock(statisticsMutex);

    unauthorized++;
}

void Statistics::display()
{
    std::lock_guard<std::mutex>
        lock(statisticsMutex);

    std::cout
        << "\n====================================\n";

    std::cout
        << "        GATEWAY STATISTICS\n";

    std::cout
        << "====================================\n";

    std::cout
        << "Total Requests       : "
        << total
        << "\n";

    std::cout
        << "Allowed Requests     : "
        << allowed
        << "\n";

    std::cout
        << "Rate Limited         : "
        << blocked
        << "\n";

    std::cout
        << "Unauthorized         : "
        << unauthorized
        << "\n";

    if (total > 0)
    {
        double successRate =
            static_cast<double>(allowed)
            * 100.0
            / total;

        std::cout
            << std::fixed
            << std::setprecision(2);

        std::cout
            << "Success Rate         : "
            << successRate
            << "%\n";
    }

    std::cout
        << "====================================\n";
}