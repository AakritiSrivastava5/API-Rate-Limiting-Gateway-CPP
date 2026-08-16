#include "../include/APIKeyManager.h"

#include <fstream>
#include <sstream>
#include <iostream>

APIKeyManager::APIKeyManager()
{
    fileName = "data/clients.txt";

    loadClients();

    if (clients.empty())
    {
        clients["client1"] =
            Client(
                "client1",
                "KEY123",
                "FREE"
            );

        clients["client2"] =
            Client(
                "client2",
                "KEY456",
                "PREMIUM"
            );

        clients["enterprise"] =
            Client(
                "enterprise",
                "ENTERPRISE999",
                "ENTERPRISE"
            );

        saveClients();
    }
}

void APIKeyManager::loadClients()
{
    std::ifstream file(fileName);

    if (!file)
    {
        return;
    }

    std::string line;

    while (std::getline(file, line))
    {
        std::stringstream ss(line);

        std::string id;
        std::string key;
        std::string plan;

        std::getline(ss, id, '|');
        std::getline(ss, key, '|');
        std::getline(ss, plan, '|');

        if (!id.empty())
        {
            clients[id] =
                Client(
                    id,
                    key,
                    plan
                );
        }
    }
}

void APIKeyManager::saveClients()
{
    std::ofstream file(fileName);

    for (
        std::unordered_map<
            std::string,
            Client
        >::iterator it =
            clients.begin();

        it != clients.end();

        ++it
    )
    {
        Client client =
            it->second;

        file
            << client.clientId
            << "|"
            << client.apiKey
            << "|"
            << client.plan
            << "\n";
    }
}

bool APIKeyManager::validateKey(
    const std::string& clientId,
    const std::string& apiKey
)
{
    std::lock_guard<std::mutex>
        lock(clientMutex);

    if (
        clients.find(clientId)
        ==
        clients.end()
    )
    {
        return false;
    }

    return
        clients[clientId].apiKey
        ==
        apiKey;
}

std::string APIKeyManager::getPlan(
    const std::string& clientId
)
{
    std::lock_guard<std::mutex>
        lock(clientMutex);

    if (
        clients.find(clientId)
        ==
        clients.end()
    )
    {
        return "FREE";
    }

    return clients[clientId].plan;
}

void APIKeyManager::addClient(
    const std::string& clientId,
    const std::string& apiKey,
    const std::string& plan
)
{
    std::lock_guard<std::mutex>
        lock(clientMutex);

    clients[clientId] =
        Client(
            clientId,
            apiKey,
            plan
        );

    saveClients();
}

void APIKeyManager::displayClients()
{
    std::lock_guard<std::mutex>
        lock(clientMutex);

    std::cout
        << "\nREGISTERED CLIENTS\n";

    std::cout
        << "---------------------------------\n";

    for (
        std::unordered_map<
            std::string,
            Client
        >::iterator it =
            clients.begin();

        it != clients.end();

        ++it
    )
    {
        Client client =
            it->second;

        std::cout
            << "Client ID : "
            << client.clientId
            << "\n";

        std::cout
            << "Plan      : "
            << client.plan
            << "\n\n";
    }
}