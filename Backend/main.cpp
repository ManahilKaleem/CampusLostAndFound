
#include <iostream>
#include <string>

#include "Config.h"
#include "Persistence.h"
#include "AuthManager.h"
#include "ActivityManager.h"
#include "ItemManager.h"
#include "ClaimManager.h"
#include "UndoManager.h"
#include "ApiServer.h"

int main()
{
    std::cout << "====================================\n";
    std::cout << " CAMPUS LOST & FOUND SYSTEM\n";
    std::cout << "====================================\n\n";

    // Initialize storage
    Persistence persistence;

    if (!persistence.initializeStorage())
    {
        std::cerr << "Error: Could not initialize data storage.\n";
        return 1;
    }

    // Create managers
    AuthManager authManager;
    ActivityManager activityManager;
    ItemManager itemManager;
    ClaimManager claimManager;
    UndoManager undoManager;

    // Connect managers
    itemManager.setActivityManager(&activityManager);

    claimManager.setItemManager(&itemManager);
    claimManager.setActivityManager(&activityManager);

    undoManager.setItemManager(&itemManager);
    undoManager.setClaimManager(&claimManager);

    // Load saved data
    std::cout << "Loading application data...\n";

    if (!activityManager.initialize())
    {
        std::cerr << "Error: Could not load activity records.\n";
        return 1;
    }

    if (!itemManager.initialize())
    {
        std::cerr << "Error: Could not load item records.\n";
        return 1;
    }

    if (!claimManager.initialize())
    {
        std::cerr << "Error: Could not load claim records.\n";
        return 1;
    }

    if (!undoManager.initialize())
    {
        std::cerr << "Error: Could not load undo history.\n";
        return 1;
    }

    std::cout << "Application data loaded successfully.\n\n";

    // Create first admin if no admin exists
    if (authManager.getAdminCount() == 0)
    {
        std::string username;
        std::string password;
        std::string fullName;
        std::string email;

        std::cout << "FIRST ADMIN ACCOUNT SETUP\n";
        std::cout << "-------------------------\n";

        std::cout << "Enter admin username: ";
        std::getline(std::cin, username);

        std::cout << "Enter admin password: ";
        std::getline(std::cin, password);

        std::cout << "Enter admin full name: ";
        std::getline(std::cin, fullName);

        std::cout << "Enter admin email: ";
        std::getline(std::cin, email);

        if (username.empty() || password.empty() ||
            fullName.empty() || email.empty())
        {
            std::cerr << "Error: All admin fields are required.\n";
            return 1;
        }

        if (!authManager.initializeAdmin(
                username, password, fullName, email))
        {
            std::cerr << "Error: Admin account could not be created.\n";
            return 1;
        }

        std::cout << "\nFirst admin account created successfully.\n\n";
    }

    // Start API server
    ApiServer apiServer(
        authManager,
        itemManager,
        claimManager,
        activityManager,
        undoManager
    );

    std::cout << "Starting backend server...\n";

    if (!apiServer.start())
    {
        std::cerr << "Error: Server could not start.\n";
        std::cerr << "Check whether port "
                  << AppConfig::SERVER_PORT
                  << " is already in use.\n";

        return 1;
    }

    return 0;
}
