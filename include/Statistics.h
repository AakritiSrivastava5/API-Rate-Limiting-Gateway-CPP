#ifndef STATISTICS_H
#define STATISTICS_H

#include <mutex>

class Statistics
{
private:
    long long total;
    long long allowed;
    long long blocked;
    long long unauthorized;

    std::mutex statisticsMutex;

public:
    Statistics();

    void addTotal();
    void addAllowed();
    void addBlocked();
    void addUnauthorized();

    void display();
};

#endif