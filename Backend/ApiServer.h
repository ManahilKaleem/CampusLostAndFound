
#ifndef APISERVER_H
#define APISERVER_H

#include <string>
#include <cstddef>

#include "httplib.h"
#include <nlohmann/json.hpp>

#include "Config.h"
#include "AuthManager.h"
#include "ItemManager.h"
#include "ClaimManager.h"
#include "ActivityManager.h"
#include "UndoManager.h"
#include "Session.h"

class ApiServer
{
private:
    httplib::Server server;

    AuthManager* authManager;
    ItemManager* itemManager;
    ClaimManager* claimManager;
    ActivityManager* activityManager;
    UndoManager* undoManager;

    void setupRoutes();
    void setupCors();

    bool authenticateRequest(
        const httplib::Request& request,
        httplib::Response& response,
        Session& session
    ) const;

    std::string getBearerToken(
        const httplib::Request& request
    ) const;

    void sendJson(
        httplib::Response& response,
        int statusCode,
        const nlohmann::json& data
    ) const;

    void sendError(
        httplib::Response& response,
        int statusCode,
        const std::string& message
    ) const;

    bool parseJsonBody(
        const httplib::Request& request,
        nlohmann::json& data,
        httplib::Response& response
    ) const;

    // Public API
    void handleHealth(
        const httplib::Request& request,
        httplib::Response& response
    );

    void handlePublicFoundItems(
        const httplib::Request& request,
        httplib::Response& response
    );

    void handlePublicSubmitClaim(
        const httplib::Request& request,
        httplib::Response& response
    );

    // Authentication API
    void handleAdminLogin(
        const httplib::Request& request,
        httplib::Response& response
    );

    void handleAdminLogout(
        const httplib::Request& request,
        httplib::Response& response
    );

    // Admin API
    void handleGetItems(
        const httplib::Request& request,
        httplib::Response& response
    );

    void handleAddItem(
        const httplib::Request& request,
        httplib::Response& response
    );

    void handleUpdateItem(
        const httplib::Request& request,
        httplib::Response& response
    );

    void handleDeleteItem(
        const httplib::Request& request,
        httplib::Response& response
    );

    void handleGetClaims(
        const httplib::Request& request,
        httplib::Response& response
    );

    void handleApproveClaim(
        const httplib::Request& request,
        httplib::Response& response
    );

    void handleRejectClaim(
        const httplib::Request& request,
        httplib::Response& response
    );

    void handleDashboard(
        const httplib::Request& request,
        httplib::Response& response
    );

    void handleGetActivities(
        const httplib::Request& request,
        httplib::Response& response
    );

    void handleUndo(
        const httplib::Request& request,
        httplib::Response& response
    );

public:
    ApiServer(
        AuthManager& auth,
        ItemManager& items,
        ClaimManager& claims,
        ActivityManager& activities,
        UndoManager& undo
    );

    bool start();
    void stop();
};

#endif
