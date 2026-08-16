#ifndef API_KEY_MANAGER_H
#define API_KEY_MANAGER_H

#include <unordered_map>
#include <string>
#include <mutex>

#include "Client.h"

class APIKeyManager
{
private:
    std::unordered_map<
        std::string,
        Client
    > clients;

    std::mutex clientMutex;

    std::string fileName;

    void loadClients();
    void saveClients();

public:
    APIKeyManager();

    bool validateKey(
        const std::string& clientId,
        const std::string& apiKey
    );

    std::string getPlan(
        const std::string& clientId
    );

    void addClient(
        const std::string& clientId,
        const std::string& apiKey,
        const std::string& plan
    );

    void displayClients();
};

#endif