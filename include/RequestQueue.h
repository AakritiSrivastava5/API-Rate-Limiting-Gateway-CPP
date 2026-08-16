#ifndef REQUEST_QUEUE_H
#define REQUEST_QUEUE_H

#include <queue>
#include <vector>
#include <mutex>

#include "Request.h"

struct RequestComparator
{
    bool operator()(
        const Request& a,
        const Request& b
    )
    {
        return a.priority < b.priority;
    }
};

class RequestQueue
{
private:
    std::priority_queue<
        Request,
        std::vector<Request>,
        RequestComparator
    > queue;

    std::mutex queueMutex;

public:
    void push(
        const Request& request
    );

    bool empty();

    Request pop();
};

#endif