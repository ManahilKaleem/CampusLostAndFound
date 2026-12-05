
#include "ApiServer.h"

#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

using nlohmann::json;
using std::string;

ApiServer::ApiServer(
    AuthManager& auth,
    ItemManager& items,
    ClaimManager& claims,
    ActivityManager& activities,
    UndoManager& undo
)
{
    authManager = &auth;
    itemManager = &items;
    claimManager = &claims;
    activityManager = &activities;
    undoManager = &undo;
}

void ApiServer::sendJson(
    httplib::Response& response,
    int statusCode,
    const json& data
) const
{
    response.status = statusCode;
    response.set_content(data.dump(), "application/json");
}

void ApiServer::sendError(
    httplib::Response& response,
    int statusCode,
    const string& message
) const
{
    sendJson(response, statusCode, {
        {"success", false},
        {"message", message}
    });
}

bool ApiServer::parseJsonBody(
    const httplib::Request& request,
    json& data,
    httplib::Response& response
) const
{
    try
    {
        data = json::parse(request.body);

        if (!data.is_object())
        {
            sendError(response, 400, "Invalid JSON object.");
            return false;
        }

        return true;
    }
    catch (const json::exception&)
    {
        sendError(response, 400, "Invalid JSON request body.");
        return false;
    }
}

string ApiServer::getBearerToken(
    const httplib::Request& request
) const
{
    if (!request.has_header("Authorization"))
        return "";

    string header = request.get_header_value("Authorization");
    const string prefix = "Bearer ";

    if (header.size() < prefix.size())
        return "";

    if (header.compare(0, prefix.size(), prefix) != 0)
        return "";

    return header.substr(prefix.size());
}

bool ApiServer::authenticateRequest(
    const httplib::Request& request,
    httplib::Response& response,
    Session& session
) const
{
    string token = getBearerToken(request);

    if (token.empty())
    {
        sendError(response, 401, "Authentication required.");
        return false;
    }

    if (!authManager->validateSession(token, session))
    {
        sendError(response, 401, "Invalid or expired session.");
        return false;
    }

    return true;
}

void ApiServer::setupCors()
{
    server.set_pre_routing_handler(
        [this](const httplib::Request& request,
               httplib::Response& response)
        {
            response.set_header(
                "Access-Control-Allow-Origin",
                AppConfig::FRONTEND_ORIGIN
            );

            response.set_header(
                "Access-Control-Allow-Headers",
                "Content-Type, Authorization"
            );

            response.set_header(
                "Access-Control-Allow-Methods",
                "GET, POST, PUT, DELETE, OPTIONS"
            );

            response.set_header(
                "Access-Control-Allow-Credentials",
                "true"
            );

            if (request.method == "OPTIONS")
            {
                response.status = 204;
                return httplib::Server::HandlerResponse::Handled;
            }

            return httplib::Server::HandlerResponse::Unhandled;
        }
    );
}

void ApiServer::setupRoutes()
{
    setupCors();

    // Public routes
    server.Get("/api/health",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleHealth(req, res);
        });

    server.Get("/api/public/found-items",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handlePublicFoundItems(req, res);
        });

    server.Post("/api/public/claims",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handlePublicSubmitClaim(req, res);
        });

    // Authentication routes
    server.Post("/api/admin/login",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleAdminLogin(req, res);
        });

    server.Post("/api/admin/logout",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleAdminLogout(req, res);
        });

    // Admin item routes
    server.Get("/api/admin/items",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleGetItems(req, res);
        });

    server.Post("/api/admin/items",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleAddItem(req, res);
        });

    server.Put(R"(/api/admin/items/(\d+))",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleUpdateItem(req, res);
        });

    server.Delete(R"(/api/admin/items/(\d+))",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleDeleteItem(req, res);
        });

    // Admin claim routes
    server.Get("/api/admin/claims",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleGetClaims(req, res);
        });

    server.Post(R"(/api/admin/claims/(\d+)/approve)",
        
        
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleApproveClaim(req, res);
        });

    server.Post(R"(/api/admin/claims/(\d+)/reject)",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleRejectClaim(req, res);
        });

    // Dashboard, activity and undo
    server.Get("/api/admin/dashboard",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleDashboard(req, res);
        });

    server.Get("/api/admin/activities",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleGetActivities(req, res);
        });

    server.Post("/api/admin/undo",
        [this](const httplib::Request& req, httplib::Response& res)
        {
            handleUndo(req, res);
        });
}

bool ApiServer::start()
{
    setupRoutes();

    std::cout << "Campus Lost & Found API Server starting...\n";
    std::cout << "Address: "
              << AppConfig::SERVER_HOST
              << ":"
              << AppConfig::SERVER_PORT
              << "\n";

    return server.listen(
        AppConfig::SERVER_HOST,
        AppConfig::SERVER_PORT
    );
}

void ApiServer::stop()
{
    server.stop();
}

void ApiServer::handleHealth(
    const httplib::Request& request,
    httplib::Response& response
)
{
    (void)request;

    sendJson(response, 200, {
        {"success", true},
        {"message", "Campus Lost & Found API is running."}
    });
}

void ApiServer::handlePublicFoundItems(
    const httplib::Request& request,
    httplib::Response& response
)
{
    (void)request;

    std::vector<ItemSnapshot> items =
        itemManager->getFoundItems();

    json result = json::array();

    for (const ItemSnapshot& item : items)
    {
        result.push_back({
            {"id", item.id},
            {"name", item.name},
            {"category", item.category},
            {"description", item.description},
            {"location", item.location},
            {"status", item.status},
            {"createdAt", item.createdAt}
        });
    }

    sendJson(response, 200, {
        {"success", true},
        {"count", result.size()},
        {"items", result}
    });
}

void ApiServer::handlePublicSubmitClaim(
    const httplib::Request& request,
    httplib::Response& response
)
{
    json data;

    if (!parseJsonBody(request, data, response))
        return;

    if (!data.contains("itemId") ||
        !data["itemId"].is_number_integer())
    {
        sendError(response, 400, "Valid item ID is required.");
        return;
    }

    const string requiredFields[] = {
        "claimantType",
        "claimantName",
        "claimantId",
        "claimantDepartment",
        "contactInformation",
        "claimDescription"
    };

    for (const string& field : requiredFields)
    {
        if (!data.contains(field) ||
            !data[field].is_string() ||
            data[field].get<string>().empty())
        {
            sendError(
                response,
                400,
                "Missing or invalid field: " + field
            );
            return;
        }
    }

    Claim claim;

    claim.itemId = data["itemId"].get<int>();
    claim.claimantType = data["claimantType"].get<string>();
    claim.claimantName = data["claimantName"].get<string>();
    claim.claimantId = data["claimantId"].get<string>();
    claim.claimantDepartment =
        data["claimantDepartment"].get<string>();
    claim.contactInformation =
        data["contactInformation"].get<string>();
    claim.claimDescription =
        data["claimDescription"].get<string>();

    int newClaimId = 0;

    if (!claimManager->submitClaim(claim, newClaimId))
    {
        sendError(
            response,
            400,
            "Claim could not be submitted. Check the item and try again."
        );
        return;
    }

    sendJson(response, 201, {
        {"success", true},
        {"message", "Claim submitted successfully."},
        {"claimId", newClaimId}
    });
}

void ApiServer::handleAdminLogin(
    const httplib::Request& request,
    httplib::Response& response
)
{
    json data;

    if (!parseJsonBody(request, data, response))
        return;

    if (!data.contains("username") ||
        !data.contains("password") ||
        !data["username"].is_string() ||
        !data["password"].is_string())
    {
        sendError(response, 400, "Username and password are required.");
        return;
    }

    Session session;
    string errorMessage;

    if (!authManager->login(
            data["username"].get<string>(),
            data["password"].get<string>(),
            session,
            errorMessage))
    {
        sendError(response, 401, errorMessage);
        return;
    }

    sendJson(response, 200, {
        {"success", true},
        {"message", "Login successful."},
        {"token", session.token},
        {"username", session.username},
        {"role", session.role},
        {"expiresAt", session.expiresAt}
    });
}

void ApiServer::handleAdminLogout(
    const httplib::Request& request,
    httplib::Response& response
)
{
    Session session;

    if (!authenticateRequest(request, response, session))
        return;

    string token = getBearerToken(request);

    if (!authManager->logout(token))
    {
        sendError(response, 400, "Logout failed.");
        return;
    }

    sendJson(response, 200, {
        {"success", true},
        {"message", "Logged out successfully."}
    });
}

void ApiServer::handleGetItems(
    const httplib::Request& request,
    httplib::Response& response
)
{
    Session session;

    if (!authenticateRequest(request, response, session))
        return;

    std::vector<ItemSnapshot> items =
        itemManager->getAllItems();

    json result = json::array();

    for (const ItemSnapshot& item : items)
    {
        result.push_back({
            {"id", item.id},
            {"name", item.name},
            {"category", item.category},
            {"description", item.description},
            {"location", item.location},
            {"status", item.status},
            {"reporterType", item.reporterType},
            {"reportedBy", item.reportedBy},
            {"reporterId", item.reporterId},
            {"reporterDepartment", item.reporterDepartment},
            {"recordedBy", item.recordedBy},
            {"createdAt", item.createdAt},
            {"updatedAt", item.updatedAt}
        });
    }

    sendJson(response, 200, {
        {"success", true},
        {"count", result.size()},
        {"items", result}
    });
}

void ApiServer::handleAddItem(
    const httplib::Request& request,
    httplib::Response& response
)
{
    Session session;

    if (!authenticateRequest(request, response, session))
        return;

    json data;

    if (!parseJsonBody(request, data, response))
        return;

    const string requiredFields[] = {
        "name", "category", "description", "location", "status",
        "reporterType", "reportedBy", "reporterId",
        "reporterDepartment"
    };

    for (const string& field : requiredFields)
    {
        if (!data.contains(field) ||
            !data[field].is_string() ||
            data[field].get<string>().empty())
        {
            sendError(response, 400, "Missing or invalid field: " + field);
            return;
        }
    }

    if (!data.contains("id") ||
        !data["id"].is_number_integer())
    {
        sendError(response, 400, "Valid item ID is required.");
        return;
    }

    Item item;

    item.id = data["id"].get<int>();
    item.name = data["name"].get<string>();
    item.category = data["category"].get<string>();
    item.description = data["description"].get<string>();
    item.location = data["location"].get<string>();
    item.status = data["status"].get<string>();
    item.reporterType = data["reporterType"].get<string>();
    item.reportedBy = data["reportedBy"].get<string>();
    item.reporterId = data["reporterId"].get<string>();
    item.reporterDepartment = data["reporterDepartment"].get<string>();
    item.recordedBy = session.username;

    if (item.status != "Lost" && item.status != "Found")
    {
        sendError(response, 400, "Status must be Lost or Found.");
        return;
    }

    if (!itemManager->addItem(item, session.username, session.role))
    {
        sendError(response, 400, "Item could not be added. Check the ID.");
        return;
    }
UndoAction undoAction;

undoAction.actionType = UndoActionType::AddItem;
undoAction.createdItemIds.push_back(item.id);
undoAction.performedBy = session.username;
undoAction.description = "Added item: " + item.name;

if (!undoManager->recordAction(undoAction))
{
    itemManager->deleteItem(item.id, session.username, session.role);

    sendError(response, 500, "Item added, but undo history could not be saved.");
    return;
}
    sendJson(response, 201, {
        {"success", true},
        {"message", "Item added successfully."},
        {"itemId", item.id}
    });
}

void ApiServer::handleUpdateItem(
    const httplib::Request& request,
    httplib::Response& response
)
{
    Session session;

    if (!authenticateRequest(request, response, session))
        return;

    if (request.matches.size() < 2)
    {
        sendError(response, 400, "Invalid item ID.");
        return;
    }

    int itemId = 0;

    try
    {
        itemId = std::stoi(request.matches[1].str());
    }
    catch (...)
    {
        sendError(response, 400, "Invalid item ID.");
        return;
    }

    Item existingItem;

    if (!itemManager->getItem(itemId, existingItem))
    {
        sendError(response, 404, "Item not found.");
        return;
    }

    json data;

    if (!parseJsonBody(request, data, response))
        return;

    const string fields[] = {
        "name", "category", "description", "location", "status",
        "reporterType", "reportedBy", "reporterId",
        "reporterDepartment"
    };

    for (const string& field : fields)
    {
        if (!data.contains(field) || !data[field].is_string())
        {
            sendError(response, 400, "Missing or invalid field: " + field);
            return;
        }
    }

    Item updatedItem = existingItem;

    updatedItem.name = data["name"].get<string>();
    updatedItem.category = data["category"].get<string>();
    updatedItem.description = data["description"].get<string>();
    updatedItem.location = data["location"].get<string>();
    updatedItem.status = data["status"].get<string>();
    updatedItem.reporterType = data["reporterType"].get<string>();
    updatedItem.reportedBy = data["reportedBy"].get<string>();
    updatedItem.reporterId = data["reporterId"].get<string>();
    updatedItem.reporterDepartment =
        data["reporterDepartment"].get<string>();

    if (updatedItem.status != "Lost" &&
        updatedItem.status != "Found")
    {
        sendError(response, 400, "Status must be Lost or Found.");
        return;
    }

    if (!itemManager->updateItem(
            itemId, updatedItem, session.username, session.role))
    {
        sendError(response, 400, "Item could not be updated.");
        return;
    }
UndoAction undoAction;

undoAction.actionType = UndoActionType::UpdateItem;
undoAction.previousItems.push_back(ItemSnapshot(existingItem));
undoAction.performedBy = session.username;
undoAction.description = "Updated item: " + existingItem.name;

if (!undoManager->recordAction(undoAction))
{
    itemManager->updateItem(
        itemId, existingItem, session.username, session.role
    );

    sendError(response, 500, "Undo history could not be saved.");
    return;
}
    sendJson(response, 200, {
        {"success", true},
        {"message", "Item updated successfully."}
    });
}

void ApiServer::handleDeleteItem(
    const httplib::Request& request,
    httplib::Response& response
)
{
    Session session;

    if (!authenticateRequest(request, response, session))
        return;

    if (request.matches.size() < 2)
    {
        sendError(response, 400, "Invalid item ID.");
        return;
    }

    int itemId = 0;

    try
    {
        itemId = std::stoi(request.matches[1].str());
    }
    catch (...)
    {
        sendError(response, 400, "Invalid item ID.");
        return;
    }

    // Get original item before deletion
    Item existingItem;

    if (!itemManager->getItem(itemId, existingItem))
    {
        sendError(response, 404, "Item not found.");
        return;
    }

    // Delete item
    if (!itemManager->deleteItem(
            itemId, session.username, session.role))
    {
        sendError(response, 404, "Item could not be deleted.");
        return;
    }

    // Record undo action
    UndoAction undoAction;

    undoAction.actionType = UndoActionType::DeleteItem;
    undoAction.previousItems.push_back(ItemSnapshot(existingItem));
    undoAction.performedBy = session.username;
    undoAction.description = "Deleted item: " + existingItem.name;

    if (!undoManager->recordAction(undoAction))
    {
        itemManager->addItem(
            existingItem, session.username, session.role
        );

        sendError(response, 500, "Undo history could not be saved.");
        return;
    }

    sendJson(response, 200, {
        {"success", true},
        {"message", "Item deleted successfully."}
    });
}

void ApiServer::handleGetClaims(
    const httplib::Request& request,
    httplib::Response& response
)
{
    Session session;

    if (!authenticateRequest(request, response, session))
        return;

    std::vector<Claim> claims = claimManager->getAllClaims();

    json result = json::array();

    for (const Claim& claim : claims)
    {
        result.push_back({
           {"id", claim.claimId},
            {"itemId", claim.itemId},
            {"claimantType", claim.claimantType},
            {"claimantName", claim.claimantName},
            {"claimantId", claim.claimantId},
            {"claimantDepartment", claim.claimantDepartment},
            {"contactInformation", claim.contactInformation},
            {"claimDescription", claim.claimDescription},
            {"status", claim.status},
            {"submittedAt", claim.submittedAt},
            {"reviewedAt", claim.reviewedAt},
            {"reviewedBy", claim.reviewedBy},
            {"reviewNote", claim.reviewNote}
        });
    }

    sendJson(response, 200, {
        {"success", true},
        {"count", result.size()},
        {"claims", result}
    });
}
void ApiServer::handleApproveClaim(
    const httplib::Request& request,
    httplib::Response& response
)
{
    Session session;

    if (!authenticateRequest(request, response, session))
        return;

    if (request.matches.size() < 2)
    {
        sendError(response, 400, "Invalid claim ID.");
        return;
    }

    int claimId = 0;

    try
    {
        claimId = std::stoi(request.matches[1].str());
    }
    catch (...)
    {
        sendError(response, 400, "Invalid claim ID.");
        return;
    }

    json data = json::object();

    if (!request.body.empty())
    {
        if (!parseJsonBody(request, data, response))
            return;
    }

    string reviewNote = "";

    if (data.contains("reviewNote"))
    {
        if (!data["reviewNote"].is_string())
        {
            sendError(response, 400, "Invalid review note.");
            return;
        }

        reviewNote = data["reviewNote"].get<string>();
    }

    // Get original claim before approval
    Claim existingClaim;

    if (!claimManager->getClaimById(claimId, existingClaim))
    {
        sendError(response, 404, "Claim not found.");
        return;
    }

    ClaimSnapshot snapshot(existingClaim);

    // Approve claim
    if (!claimManager->approveClaim(
            claimId, session.username, reviewNote))
    {
        sendError(response, 400, "Claim could not be approved.");
        return;
    }

    // Record undo action
    UndoAction undoAction;

    undoAction.actionType = UndoActionType::ApproveClaim;
    undoAction.previousClaims.push_back(snapshot);
    undoAction.performedBy = session.username;
   undoAction.description = "Approved claim ID: " + std::to_string(claimId);

    if (!undoManager->recordAction(undoAction))
    {
        claimManager->restoreClaimFromUndo(snapshot);

        sendError(response, 500, "Undo history could not be saved.");
        return;
    }

    sendJson(response, 200, {
        {"success", true},
        {"message", "Claim approved successfully."},
        {"claimId", claimId}
    });
}

void ApiServer::handleRejectClaim(
    const httplib::Request& request,
    httplib::Response& response
)
{
    Session session;

    if (!authenticateRequest(request, response, session))
        return;

    if (request.matches.size() < 2)
    {
        sendError(response, 400, "Invalid claim ID.");
        return;
    }

    int claimId = 0;

    try
    {
        claimId = std::stoi(request.matches[1].str());
    }
    catch (...)
    {
        sendError(response, 400, "Invalid claim ID.");
        return;
    }

    json data = json::object();

    if (!request.body.empty())
    {
        if (!parseJsonBody(request, data, response))
            return;
    }

    string reviewNote = "";

    if (data.contains("reviewNote"))
    {
        if (!data["reviewNote"].is_string())
        {
            sendError(response, 400, "Invalid review note.");
            return;
        }

        reviewNote = data["reviewNote"].get<string>();
    }

    // Get original claim before rejection
    Claim existingClaim;

    if (!claimManager->getClaimById(claimId, existingClaim))
    {
        sendError(response, 404, "Claim not found.");
        return;
    }

    ClaimSnapshot snapshot(existingClaim);

    if (!claimManager->rejectClaim(
            claimId, session.username, reviewNote))
    {
        sendError(response, 400, "Claim could not be rejected.");
        return;
    }
UndoAction undoAction;

undoAction.actionType = UndoActionType::RejectClaim;
undoAction.previousClaims.push_back(snapshot);
undoAction.performedBy = session.username;
undoAction.description =
    "Rejected claim ID: " + std::to_string(claimId);

if (!undoManager->recordAction(undoAction))
{
    claimManager->restoreClaimFromUndo(snapshot);

    sendError(response, 500, "Undo history could not be saved.");
    return;
}
    sendJson(response, 200, {
        {"success", true},
        {"message", "Claim rejected successfully."},
        {"claimId", claimId}
    });
}

void ApiServer::handleDashboard(
    const httplib::Request& request,
    httplib::Response& response
)
{
    Session session;

    if (!authenticateRequest(request, response, session))
        return;

    std::vector<ItemSnapshot> items =
        itemManager->getAllItems();

    std::vector<Claim> claims =
        claimManager->getAllClaims();

    int lostItems = 0;
    int foundItems = 0;
    int pendingClaims = 0;
    int approvedClaims = 0;
    int rejectedClaims = 0;

    for (const ItemSnapshot& item : items)
    {
        if (item.status == "Lost")
            lostItems++;

        else if (item.status == "Found")
            foundItems++;
    }

    for (const Claim& claim : claims)
    {
        if (claim.status == "Pending")
            pendingClaims++;

        else if (claim.status == "Approved")
            approvedClaims++;

        else if (claim.status == "Rejected")
            rejectedClaims++;
    }

    sendJson(response, 200, {
        {"success", true},
        {"statistics", {
            {"totalItems", items.size()},
            {"lostItems", lostItems},
            {"foundItems", foundItems},
            {"totalClaims", claims.size()},
            {"pendingClaims", pendingClaims},
            {"approvedClaims", approvedClaims},
            {"rejectedClaims", rejectedClaims}
        }}
    });
}

void ApiServer::handleGetActivities(
    const httplib::Request& request,
    httplib::Response& response
)
{
    Session session;

    if (!authenticateRequest(request, response, session))
        return;

    std::vector<Activity> activities =
        activityManager->getRecentActivities(50);

    json result = json::array();

    for (const Activity& activity : activities)
    {
        string type;

        switch (activity.activityType)
        {
            case ActivityType::AdminLogin:
                type = "AdminLogin";
                break;

            case ActivityType::AdminLogout:
                type = "AdminLogout";
                break;

            case ActivityType::ItemAdded:
                type = "ItemAdded";
                break;

            case ActivityType::ItemUpdated:
                type = "ItemUpdated";
                break;

            case ActivityType::ItemDeleted:
                type = "ItemDeleted";
                break;

            case ActivityType::ClaimSubmitted:
                type = "ClaimSubmitted";
                break;

            case ActivityType::ClaimApproved:
                type = "ClaimApproved";
                break;

            case ActivityType::ClaimRejected:
                type = "ClaimRejected";
                break;

            case ActivityType::ItemRestored:
                type = "ItemRestored";
                break;

            default:
                type = "Unknown";
                break;
        }

        result.push_back({
            {"activityId", activity.activityId},
            {"type", type},
            {"performedBy", activity.performedBy},
            {"performedByRole", activity.performedByRole},
            {"relatedItemId", activity.relatedItemId},
            {"relatedClaimId", activity.relatedClaimId},
            {"description", activity.description},
            {"timestamp", activity.timestamp}
        });
    }

    sendJson(response, 200, {
        {"success", true},
        {"count", result.size()},
        {"activities", result}
    });
}

void ApiServer::handleUndo(
    const httplib::Request& request,
    httplib::Response& response
)
{
    Session session;

    if (!authenticateRequest(request, response, session))
        return;

    string message;

    if (!undoManager->undoLastAction(
            session.username, message))
    {
        sendError(response, 400, message);
        return;
    }

    sendJson(response, 200, {
        {"success", true},
        {"message", message}
    });
}
