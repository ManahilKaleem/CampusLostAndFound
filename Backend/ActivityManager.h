
#ifndef ACTIVITYMANAGER_H
#define ACTIVITYMANAGER_H

#include <vector>
#include <string>
#include "Activity.h"
#include "Persistence.h"

using std::vector;
using std::string;

class ActivityManager
{
private:
    vector<Activity> activities;
    Persistence persistence;
    int nextActivityId;

    int generateNextActivityId() const;

public:
    ActivityManager();

    bool initialize();

    bool addActivity(
        ActivityType activityType,
        const string& performedBy,
        const string& performedByRole,
        const string& description,
        int relatedItemId = 0,
        int relatedClaimId = 0
    );

    vector<Activity> getAllActivities() const;

    vector<Activity> getRecentActivities(
        size_t limit
    ) const;

    bool saveActivities() const;

    size_t getActivityCount() const;

    void clearActivities();
};

#endif
