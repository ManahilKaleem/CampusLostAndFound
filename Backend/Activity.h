
#ifndef ACTIVITY_H
#define ACTIVITY_H

#include <string>

using std::string;

enum class ActivityType
{
    AdminLogin,
    AdminLogout,
    ItemAdded,
    ItemUpdated,
    ItemDeleted,
    ClaimSubmitted,
    ClaimApproved,
    ClaimRejected,
    ItemRestored
};

struct Activity
{
    // Unique activity identification
    int activityId;

    // Type of activity
    ActivityType activityType;

    // Admin or user responsible for the activity
    string performedBy;
    string performedByRole;

    // Affected record
    int relatedItemId;
    int relatedClaimId;

    // Activity description
    string description;

    // Backend-generated timestamp
    string timestamp;

    Activity()
    {
        activityId = 0;
        activityType = ActivityType::AdminLogin;
        relatedItemId = 0;
        relatedClaimId = 0;
    }
};

#endif
