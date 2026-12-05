
#ifndef CLAIMMANAGER_H
#define CLAIMMANAGER_H

#include <string>
#include <vector>
#include <cstddef>
#include "ClaimSnapshot.h"
#include "Claim.h"
#include "Queue.h"
#include "Persistence.h"
#include "ItemManager.h"
#include "ActivityManager.h"

using std::string;
using std::vector;
using std::size_t;

class ClaimManager
{
private:
    Queue pendingClaims;
    vector<Claim> allClaims;

    Persistence persistence;
    ItemManager* itemManager;
    ActivityManager* activityManager;

    int nextClaimId;

    int generateNextClaimId() const;

    bool saveClaims() const;

    bool updateClaimStatus(
        int claimId,
        const string& status,
        const string& reviewedBy,
        const string& reviewNote
    );

public:
    ClaimManager();

    void setItemManager(ItemManager* manager);

    void setActivityManager(ActivityManager* manager);

    bool initialize();

    bool submitClaim(
        const Claim& claim,
        int& createdClaimId
    );

    bool approveClaim(
        int claimId,
        const string& reviewedBy,
        const string& reviewNote
    );
    bool restoreClaimFromUndo(
    const ClaimSnapshot& snapshot
);
    bool rejectClaim(
        int claimId,
        const string& reviewedBy,
        const string& reviewNote
    );

    bool getClaimById(
        int claimId,
        Claim& result
    ) const;

    vector<Claim> getAllClaims() const;

    vector<Claim> getPendingClaims() const;

    size_t getClaimCount() const;

    size_t getPendingClaimCount() const;

    bool processNextClaim(
        Claim& processedClaim
    );
};

#endif
