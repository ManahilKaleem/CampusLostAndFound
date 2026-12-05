#include "Persistence.h"
#include "Config.h"

#include <fstream>
#include <filesystem>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace
{
    // ---------------- ITEM SNAPSHOT ----------------

    json itemToJson(const ItemSnapshot& item)
    {
        return {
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
        };
    }

    ItemSnapshot itemFromJson(const json& data)
    {
        ItemSnapshot item;

        item.id = data.value("id", 0);
        item.name = data.value("name", "");
        item.category = data.value("category", "");
        item.description = data.value("description", "");
        item.location = data.value("location", "");
        item.status = data.value("status", "Lost");

        item.reporterType = data.value("reporterType", "");
        item.reportedBy = data.value("reportedBy", "");
        item.reporterId = data.value("reporterId", "");
        item.reporterDepartment =
            data.value("reporterDepartment", "");

        item.recordedBy = data.value("recordedBy", "");

        item.createdAt = data.value("createdAt", "");
        item.updatedAt = data.value("updatedAt", "");

        return item;
    }

    // ---------------- CLAIM ----------------

    json claimToJson(const Claim& claim)
    {
        return {
            {"claimId", claim.claimId},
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
        };
    }

    Claim claimFromJson(const json& data)
    {
        Claim claim;

        claim.claimId = data.value("claimId", 0);
        claim.itemId = data.value("itemId", 0);

        claim.claimantType = data.value("claimantType", "");
        claim.claimantName = data.value("claimantName", "");
        claim.claimantId = data.value("claimantId", "");
        claim.claimantDepartment =
            data.value("claimantDepartment", "");

        claim.contactInformation =
            data.value("contactInformation", "");

        claim.claimDescription =
            data.value("claimDescription", "");

        claim.status = data.value("status", "Pending");

        claim.submittedAt = data.value("submittedAt", "");
        claim.reviewedAt = data.value("reviewedAt", "");

        claim.reviewedBy = data.value("reviewedBy", "");
        claim.reviewNote = data.value("reviewNote", "");

        return claim;
    }

    // ---------------- CLAIM SNAPSHOT ----------------

    json claimSnapshotToJson(const ClaimSnapshot& claim)
    {
        return {
            {"claimId", claim.claimId},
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
        };
    }

    ClaimSnapshot claimSnapshotFromJson(const json& data)
    {
        ClaimSnapshot claim;

        claim.claimId = data.value("claimId", 0);
        claim.itemId = data.value("itemId", 0);

        claim.claimantType = data.value("claimantType", "");
        claim.claimantName = data.value("claimantName", "");
        claim.claimantId = data.value("claimantId", "");
        claim.claimantDepartment =
            data.value("claimantDepartment", "");

        claim.contactInformation =
            data.value("contactInformation", "");

        claim.claimDescription =
            data.value("claimDescription", "");

        claim.status = data.value("status", "Pending");

        claim.submittedAt = data.value("submittedAt", "");
        claim.reviewedAt = data.value("reviewedAt", "");

        claim.reviewedBy = data.value("reviewedBy", "");
        claim.reviewNote = data.value("reviewNote", "");

        return claim;
    }

    // ---------------- ACTIVITY ----------------

    string activityTypeToString(ActivityType type)
    {
        switch (type)
        {
            case ActivityType::AdminLogin:
                return "AdminLogin";

            case ActivityType::AdminLogout:
                return "AdminLogout";

            case ActivityType::ItemAdded:
                return "ItemAdded";

            case ActivityType::ItemUpdated:
                return "ItemUpdated";

            case ActivityType::ItemDeleted:
                return "ItemDeleted";

            case ActivityType::ClaimSubmitted:
                return "ClaimSubmitted";

            case ActivityType::ClaimApproved:
                return "ClaimApproved";

            case ActivityType::ClaimRejected:
                return "ClaimRejected";

            case ActivityType::ItemRestored:
                return "ItemRestored";

            default:
                return "AdminLogin";
        }
    }

    ActivityType activityTypeFromString(const string& type)
    {
        if (type == "AdminLogout")
            return ActivityType::AdminLogout;

        if (type == "ItemAdded")
            return ActivityType::ItemAdded;

        if (type == "ItemUpdated")
            return ActivityType::ItemUpdated;

        if (type == "ItemDeleted")
            return ActivityType::ItemDeleted;

        if (type == "ClaimSubmitted")
            return ActivityType::ClaimSubmitted;

        if (type == "ClaimApproved")
            return ActivityType::ClaimApproved;

        if (type == "ClaimRejected")
            return ActivityType::ClaimRejected;

        if (type == "ItemRestored")
            return ActivityType::ItemRestored;

        return ActivityType::AdminLogin;
    }

    json activityToJson(const Activity& activity)
    {
        return {
            {"activityId", activity.activityId},
            {"activityType",
                activityTypeToString(activity.activityType)},
            {"performedBy", activity.performedBy},
            {"performedByRole", activity.performedByRole},
            {"relatedItemId", activity.relatedItemId},
            {"relatedClaimId", activity.relatedClaimId},
            {"description", activity.description},
            {"timestamp", activity.timestamp}
        };
    }

    Activity activityFromJson(const json& data)
    {
        Activity activity;

        activity.activityId = data.value("activityId", 0);

        activity.activityType = activityTypeFromString(
            data.value("activityType", "AdminLogin")
        );

        activity.performedBy = data.value("performedBy", "");
        activity.performedByRole =
            data.value("performedByRole", "");

        activity.relatedItemId =
            data.value("relatedItemId", 0);

        activity.relatedClaimId =
            data.value("relatedClaimId", 0);

        activity.description = data.value("description", "");
        activity.timestamp = data.value("timestamp", "");

        return activity;
    }

    // ---------------- UNDO ACTION ----------------

    string undoTypeToString(UndoActionType type)
    {
        switch (type)
        {
            case UndoActionType::AddItem:
                return "AddItem";

            case UndoActionType::UpdateItem:
                return "UpdateItem";

            case UndoActionType::DeleteItem:
                return "DeleteItem";

            case UndoActionType::ApproveClaim:
                return "ApproveClaim";

            case UndoActionType::RejectClaim:
                return "RejectClaim";

            default:
                return "AddItem";
        }
    }

    UndoActionType undoTypeFromString(const string& type)
    {
        if (type == "UpdateItem")
            return UndoActionType::UpdateItem;

        if (type == "DeleteItem")
            return UndoActionType::DeleteItem;

        if (type == "ApproveClaim")
            return UndoActionType::ApproveClaim;

        if (type == "RejectClaim")
            return UndoActionType::RejectClaim;

        return UndoActionType::AddItem;
    }

    json undoActionToJson(const UndoAction& action)
    {
        json previousItems = json::array();
        json previousClaims = json::array();

        for (const ItemSnapshot& item : action.previousItems)
        {
            previousItems.push_back(itemToJson(item));
        }

        for (const ClaimSnapshot& claim : action.previousClaims)
        {
            previousClaims.push_back(
                claimSnapshotToJson(claim)
            );
        }

        return {
            {"actionType", undoTypeToString(action.actionType)},
            {"previousItems", previousItems},
            {"previousClaims", previousClaims},
            {"createdItemIds", action.createdItemIds},
            {"createdClaimIds", action.createdClaimIds},
            {"itemId", action.itemId},
            {"claimId", action.claimId},
            {"performedBy", action.performedBy},
            {"performedAt", action.performedAt},
            {"description", action.description}
        };
    }

    UndoAction undoActionFromJson(const json& data)
    {
        UndoAction action;

        action.actionType = undoTypeFromString(
            data.value("actionType", "AddItem")
        );

        action.itemId = data.value("itemId", 0);
        action.claimId = data.value("claimId", 0);

        action.performedBy = data.value("performedBy", "");
        action.performedAt = data.value("performedAt", "");
        action.description = data.value("description", "");

        if (data.contains("previousItems") &&
            data["previousItems"].is_array())
        {
            for (const auto& item : data["previousItems"])
            {
                action.previousItems.push_back(
                    itemFromJson(item)
                );
            }
        }

        if (data.contains("previousClaims") &&
            data["previousClaims"].is_array())
        {
            for (const auto& claim : data["previousClaims"])
            {
                action.previousClaims.push_back(
                    claimSnapshotFromJson(claim)
                );
            }
        }

        if (data.contains("createdItemIds") &&
            data["createdItemIds"].is_array())
        {
            action.createdItemIds =
                data["createdItemIds"].get<vector<int>>();
        }

        if (data.contains("createdClaimIds") &&
            data["createdClaimIds"].is_array())
        {
            action.createdClaimIds =
                data["createdClaimIds"].get<vector<int>>();
        }

        return action;
    }

    // ---------------- FILE HELPERS ----------------

    bool saveJsonFile(
        const string& filePath,
        const json& data
    )
    {
        string temporaryPath = filePath + ".tmp";

        {
            std::ofstream file(
                temporaryPath,
                std::ios::out | std::ios::trunc
            );

            if (!file.is_open())
                return false;

            file << data.dump(4);

            if (!file.good())
            {
                file.close();
                std::filesystem::remove(temporaryPath);
                return false;
            }
        }

        std::error_code error;

        std::filesystem::remove(filePath, error);
        error.clear();

        std::filesystem::rename(
            temporaryPath,
            filePath,
            error
        );

        if (error)
        {
            std::filesystem::remove(temporaryPath);
            return false;
        }

        return true;
    }

    bool loadJsonFile(
        const string& filePath,
        json& data
    )
    {
        if (!std::filesystem::exists(filePath))
        {
            data = json::array();
            return true;
        }

        std::ifstream file(filePath);

        if (!file.is_open())
            return false;

        try
        {
            file >> data;

            return data.is_array();
        }
        catch (...)
        {
            return false;
        }
    }
}

// ==================================================
//                  PERSISTENCE
// ==================================================

bool Persistence::initializeStorage() const
{
    return ensureDirectoryExists();
}

bool Persistence::ensureDirectoryExists() const
{
    try
    {
        std::filesystem::create_directories(
            AppConfig::DATA_DIRECTORY
        );

        return std::filesystem::exists(
            AppConfig::DATA_DIRECTORY
        );
    }
    catch (...)
    {
        return false;
    }
}

// ---------------- ITEMS ----------------

bool Persistence::saveItems(
    const vector<ItemSnapshot>& items
) const
{
    if (!ensureDirectoryExists())
        return false;

    json data = json::array();

    for (const ItemSnapshot& item : items)
    {
        data.push_back(itemToJson(item));
    }

    return saveJsonFile(AppConfig::ITEMS_FILE, data);
}

bool Persistence::loadItems(
    vector<ItemSnapshot>& items
) const
{
    json data;

    if (!loadJsonFile(AppConfig::ITEMS_FILE, data))
        return false;

    try
    {
        vector<ItemSnapshot> loadedItems;

        for (const auto& item : data)
        {
            loadedItems.push_back(itemFromJson(item));
        }

        items = std::move(loadedItems);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

// ---------------- CLAIMS ----------------

bool Persistence::saveClaims(
    const vector<Claim>& claims
) const
{
    if (!ensureDirectoryExists())
        return false;

    json data = json::array();

    for (const Claim& claim : claims)
    {
        data.push_back(claimToJson(claim));
    }

    return saveJsonFile(AppConfig::CLAIMS_FILE, data);
}

bool Persistence::loadClaims(
    vector<Claim>& claims
) const
{
    json data;

    if (!loadJsonFile(AppConfig::CLAIMS_FILE, data))
        return false;

    try
    {
        vector<Claim> loadedClaims;

        for (const auto& claim : data)
        {
            loadedClaims.push_back(claimFromJson(claim));
        }

        claims = std::move(loadedClaims);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

// ---------------- ACTIVITIES ----------------

bool Persistence::saveActivities(
    const vector<Activity>& activities
) const
{
    if (!ensureDirectoryExists())
        return false;

    json data = json::array();

    for (const Activity& activity : activities)
    {
        data.push_back(activityToJson(activity));
    }

    return saveJsonFile(AppConfig::ACTIVITY_FILE, data);
}

bool Persistence::loadActivities(
    vector<Activity>& activities
) const
{
    json data;

    if (!loadJsonFile(AppConfig::ACTIVITY_FILE, data))
        return false;

    try
    {
        vector<Activity> loadedActivities;

        for (const auto& activity : data)
        {
            loadedActivities.push_back(
                activityFromJson(activity)
            );
        }

        activities = std::move(loadedActivities);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

// ---------------- UNDO HISTORY ----------------

bool Persistence::saveUndoHistory(
    const vector<UndoAction>& actions
) const
{
    if (!ensureDirectoryExists())
        return false;

    json data = json::array();

    for (const UndoAction& action : actions)
    {
        data.push_back(undoActionToJson(action));
    }

    return saveJsonFile(
        AppConfig::UNDO_HISTORY_FILE,
        data
    );
}

bool Persistence::loadUndoHistory(
    vector<UndoAction>& actions
) const
{
    json data;

    if (!loadJsonFile(AppConfig::UNDO_HISTORY_FILE, data))
        return false;

    try
    {
        vector<UndoAction> loadedActions;

        for (const auto& action : data)
        {
            loadedActions.push_back(
                undoActionFromJson(action)
            );
        }

        actions = std::move(loadedActions);
        return true;
    }
    catch (...)
    {
        return false;
    }
}