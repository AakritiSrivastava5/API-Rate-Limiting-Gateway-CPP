#include <iostream>
#include <limits>

#include "include/Gateway.h"

void showMenu()
{
    std::cout
        << "\n\n========================================\n";

    std::cout
        << "       API RATE LIMITING GATEWAY\n";

    std::cout
        << "========================================\n";

    std::cout
        << "1. Send API Request\n";
    std::cout
        << "2. Run Concurrent Burst Simulation\n";
    std::cout
        << "3. View Gateway Statistics\n";
    std::cout
        << "4. View Registered Clients\n";
    std::cout
        << "5. Add New Client\n";
    std::cout
        << "0. Exit\n";

    std::cout
        << "========================================\n";

    std::cout
        << "Enter choice: ";
}

int main()
{
    Gateway gateway;

    int choice;

    while (true)
    {
        showMenu();

        std::cin >> choice;

        if (std::cin.fail())
        {
            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<
                    std::streamsize
                >::max(),
                '\n'
            );

            std::cout
                << "Invalid input.\n";

            continue;
        }

        if (choice == 0)
        {
            std::cout
                << "\nShutting down gateway...\n";

            break;
        }

        else if (choice == 1)
        {
            std::string clientId;
            std::string apiKey;
            std::string endpoint;
            std::string method;

            int priority;

            std::cout
                << "Client ID: ";

            std::cin >> clientId;

            std::cout
                << "API Key: ";

            std::cin >> apiKey;

            std::cout
                << "Endpoint: ";

            std::cin >> endpoint;

            std::cout
                << "Method: ";

            std::cin >> method;

            std::cout
                << "Priority (1-10): ";

            std::cin >> priority;

            long long id =
                gateway.generateRequestId();

            Request request(
                id,
                clientId,
                apiKey,
                endpoint,
                method,
                priority
            );

            gateway.processRequest(
                request
            );
        }

        else if (choice == 2)
        {
            std::string clientId;
            std::string apiKey;
            std::string endpoint;

            int count;

            std::cout
                << "Client ID: ";

            std::cin >> clientId;

            std::cout
                << "API Key: ";

            std::cin >> apiKey;

            std::cout
                << "Endpoint: ";

            std::cin >> endpoint;

            std::cout
                << "Number of requests: ";

            std::cin >> count;

            gateway.runBurstSimulation(
                clientId,
                apiKey,
                endpoint,
                count
            );
        }

        else if (choice == 3)
        {
            gateway.displayStatistics();
        }

        else if (choice == 4)
        {
            gateway.displayClients();
        }

        else if (choice == 5)
        {
            std::string id;
            std::string key;
            std::string plan;

            std::cout
                << "Client ID: ";

            std::cin >> id;

            std::cout
                << "API Key: ";

            std::cin >> key;

            std::cout
                << "Plan (FREE/PREMIUM/ENTERPRISE): ";

            std::cin >> plan;

            gateway.addClient(
                id,
                key,
                plan
            );

            std::cout
                << "Client added successfully.\n";
        }

        else
        {
            std::cout
                << "Invalid choice.\n";
        }
    }

    return 0;
}