#ifndef CLIENT_H
#define CLIENT_H

#include <string>

struct Client{
    std::string clientId;
    std::string apiKey;
    std::string plan;

    Client()
    {
    }

    Client(const std::string &id,const std::string &key,const std::string &clientPlan)
    {
        clientId=id;
        apiKey=key;
        plan=clientPlan;
    }
};
#endif