
#ifndef CONFIG_H
#define CONFIG_H

#include <cstddef>

namespace AppConfig
{
    // Server configuration
    inline constexpr const char* SERVER_HOST = "127.0.0.1";
    inline constexpr int SERVER_PORT = 8080;

    // Frontend configuration
    inline constexpr const char* FRONTEND_ORIGIN =
        "http://localhost:8081";

    // Storage configuration
    inline constexpr const char* DATA_DIRECTORY = "data";

    inline constexpr const char* ITEMS_FILE =
        "data/items.json";

    inline constexpr const char* CLAIMS_FILE =
        "data/claims.json";

    inline constexpr const char* ACTIVITY_FILE =
        "data/activity.json";

    inline constexpr const char* UNDO_HISTORY_FILE =
        "data/undo_history.json";

    // Authentication configuration
    inline constexpr int SESSION_DURATION_MINUTES = 30;
    inline constexpr int MAX_LOGIN_ATTEMPTS = 5;

    // API configuration
    inline constexpr std::size_t MAX_REQUEST_BODY_SIZE =
        1024 * 1024;

    // Data structure capacities
    inline constexpr std::size_t CLAIM_QUEUE_CAPACITY = 100;
    inline constexpr std::size_t UNDO_STACK_CAPACITY = 100;
}

#endif
