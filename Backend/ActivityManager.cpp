
#include "ActivityManager.h"

#include <algorithm>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <cstddef>

using std::size_t;

namespace
{
    string getActivityTime()
    {
        std::time_t now = std::time(nullptr);
        std::tm timeInfo{};

        localtime_s(&timeInfo, &now);

        std::ostringstream output;

        output << std::put_time(
            &timeInfo,
            "%Y-%m-%dT%H:%M:%S"
        );

        return output.str();
    }
}

// Constructor

ActivityManager::ActivityManager()
{
    nextActivityId = 1;
}

// Initialize activity manager

bool ActivityManager::initialize()
{
    activities.clear();

    if (!persistence.initializeStorage())
        return false;

    if (!persistence.loadActivities(activities))
        return false;

    nextActivityId = generateNextActivityId();

    return true;
}

// Generate next activity ID

int ActivityManager::generateNextActivityId() const
{
    int highestId = 0;

    for (const Activity& activity : activities)
    {
        if (activity.activityId > highestId)
        {
            highestId = activity.activityId;
        }
    }

    return highestId + 1;
}

// Add a new activity

bool ActivityManager::addActivity(
    ActivityType activityType,
    const string& performedBy,
    const string& performedByRole,
    const string& description,
    int relatedItemId,
    int relatedClaimId
)
{
    if (performedBy.empty() ||
        description.empty())
    {
        return false;
    }

    Activity activity;

    activity.activityId = nextActivityId;
    activity.activityType = activityType;
    activity.performedBy = performedBy;
    activity.performedByRole = performedByRole;
    activity.description = description;
    activity.relatedItemId = relatedItemId;
    activity.relatedClaimId = relatedClaimId;
    activity.timestamp = getActivityTime();

    activities.push_back(activity);

    if (!saveActivities())
    {
        activities.pop_back();
        return false;
    }

    nextActivityId++;

    return true;
}

// Get all activities

vector<Activity> ActivityManager::getAllActivities() const
{
    return activities;
}

// Get recent activities

vector<Activity> ActivityManager::getRecentActivities(
    size_t limit
) const
{
    vector<Activity> recentActivities;

    size_t count = std::min(
        limit,
        activities.size()
    );

    for (size_t i = 0; i < count; i++)
    {
        recentActivities.push_back(
            activities[activities.size() - 1 - i]
        );
    }

    return recentActivities;
}

// Save activities

bool ActivityManager::saveActivities() const
{
    return persistence.saveActivities(activities);
}

// Get activity count

size_t ActivityManager::getActivityCount() const
{
    return activities.size();
}

// Clear all activities

void ActivityManager::clearActivities()
{
    vector<Activity> previousActivities = activities;

    activities.clear();

    if (!saveActivities())
    {
        activities = previousActivities;
        return;
    }

    nextActivityId = 1;
}
