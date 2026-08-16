#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <mutex>

#include "Request.h"

class Logger
{
private:
    std::mutex logMutex;

public:
    void log(
        const std::string& message
    );

    void logRequest(
        const Request& request,
        const std::string& status
    );
};

#endif