#include "../include/RequestQueue.h"

void RequestQueue::push(
    const Request& request
)
{
    std::lock_guard<std::mutex>
        lock(queueMutex);

    queue.push(request);
}

bool RequestQueue::empty()
{
    std::lock_guard<std::mutex>
        lock(queueMutex);

    return queue.empty();
}

Request RequestQueue::pop()
{
    std::lock_guard<std::mutex>
        lock(queueMutex);

    Request request =
        queue.top();

    queue.pop();

    return request;
}