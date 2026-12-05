
#include "ClaimManager.h"
#include "Config.h"

#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

namespace
{
    string getClaimTime()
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

    Claim createClaimFromSnapshot(
        const ClaimSnapshot& snapshot
    )
    {
        Claim claim;

        claim.claimId = snapshot.claimId;
        claim.itemId = snapshot.itemId;
        claim.claimantType = snapshot.claimantType;
        claim.claimantName = snapshot.claimantName;
        claim.claimantId = snapshot.claimantId;
        claim.claimantDepartment = snapshot.claimantDepartment;
        claim.contactInformation = snapshot.contactInformation;
        claim.claimDescription = snapshot.claimDescription;
        claim.status = snapshot.status;
        claim.submittedAt = snapshot.submittedAt;
        claim.reviewedAt = snapshot.reviewedAt;
        claim.reviewedBy = snapshot.reviewedBy;
        claim.reviewNote = snapshot.reviewNote;

        return claim;
    }
}

// Constructor

ClaimManager::ClaimManager()
{
    itemManager = nullptr;
    activityManager = nullptr;
    nextClaimId = 1;
}

// Connect ItemManager

void ClaimManager::setItemManager(
    ItemManager* manager
)
{
    itemManager = manager;
}

// Connect ActivityManager

void ClaimManager::setActivityManager(
    ActivityManager* manager
)
{
    activityManager = manager;
}

// Initialize claim manager

bool ClaimManager::initialize()
{
    allClaims.clear();
    pendingClaims.clear();

    if (!persistence.initializeStorage())
        return false;

    if (!persistence.loadClaims(allClaims))
        return false;

    for (const Claim& claim : allClaims)
    {
        if (claim.status == "Pending")
        {
            if (!pendingClaims.Enqueue(claim))
            {
                pendingClaims.clear();
                allClaims.clear();
                return false;
            }
        }
    }

    nextClaimId = generateNextClaimId();

    return true;
}

// Generate next claim ID

int ClaimManager::generateNextClaimId() const
{
    int highestId = 0;

    for (const Claim& claim : allClaims)
    {
        if (claim.claimId > highestId)
            highestId = claim.claimId;
    }

    return highestId + 1;
}

// Save all claims

bool ClaimManager::saveClaims() const
{
    return persistence.saveClaims(allClaims);
}

// Submit a new claim

bool ClaimManager::submitClaim(
    const Claim& claim,
    int& createdClaimId
)
{
    createdClaimId = 0;

    if (itemManager == nullptr)
        return false;

    if (claim.itemId <= 0 ||
        claim.claimantName.empty() ||
        claim.claimantType.empty() ||
        claim.contactInformation.empty() ||
        claim.claimDescription.empty())
    {
        return false;
    }

    Item item;

    if (!itemManager->getItem(claim.itemId, item))
        return false;

    if (item.status != "Found")
        return false;

    if (pendingClaims.isFull())
        return false;

    Claim newClaim = claim;

    newClaim.claimId = nextClaimId;
    newClaim.status = "Pending";
    newClaim.submittedAt = getClaimTime();
    newClaim.reviewedAt = "";
    newClaim.reviewedBy = "";
    newClaim.reviewNote = "";

    if (!pendingClaims.Enqueue(newClaim))
        return false;

    allClaims.push_back(newClaim);

    if (!saveClaims())
    {
        allClaims.pop_back();
        pendingClaims.removeClaim(newClaim.claimId);
        return false;
    }

    createdClaimId = nextClaimId;
    nextClaimId++;

    if (activityManager != nullptr)
    {
        activityManager->addActivity(
            ActivityType::ClaimSubmitted,
            newClaim.claimantName,
            newClaim.claimantType,
            "Submitted a claim for item ID " +
                std::to_string(newClaim.itemId),
            newClaim.itemId,
            newClaim.claimId
        );
    }

    return true;
}

// Update claim status

bool ClaimManager::updateClaimStatus(
    int claimId,
    const string& status,
    const string& reviewedBy,
    const string& reviewNote
)
{
    if (status != "Approved" && status != "Rejected")
        return false;

    if (reviewedBy.empty())
        return false;

    for (Claim& claim : allClaims)
    {
        if (claim.claimId == claimId)
        {
            if (claim.status != "Pending")
                return false;

            Claim previousClaim = claim;

            claim.status = status;
            claim.reviewedAt = getClaimTime();
            claim.reviewedBy = reviewedBy;
            claim.reviewNote = reviewNote;

            pendingClaims.removeClaim(claimId);

            if (!saveClaims())
            {
                claim = previousClaim;
                pendingClaims.Enqueue(previousClaim);
                return false;
            }

            if (activityManager != nullptr)
            {
                ActivityType activityType =
                    (status == "Approved")
                    ? ActivityType::ClaimApproved
                    : ActivityType::ClaimRejected;

                activityManager->addActivity(
                    activityType,
                    reviewedBy,
                    "Admin",
                    status + " claim ID " +
                        std::to_string(claimId),
                    claim.itemId,
                    claimId
                );
            }

            return true;
        }
    }

    return false;
}

// Approve a claim

bool ClaimManager::approveClaim(
    int claimId,
    const string& reviewedBy,
    const string& reviewNote
)
{
    return updateClaimStatus(
        claimId,
        "Approved",
        reviewedBy,
        reviewNote
    );
}

// Reject a claim

bool ClaimManager::rejectClaim(
    int claimId,
    const string& reviewedBy,
    const string& reviewNote
)
{
    return updateClaimStatus(
        claimId,
        "Rejected",
        reviewedBy,
        reviewNote
    );
}

// Find claim by ID

bool ClaimManager::getClaimById(
    int claimId,
    Claim& result
) const
{
    for (const Claim& claim : allClaims)
    {
        if (claim.claimId == claimId)
        {
            result = claim;
            return true;
        }
    }

    return false;
}

// Get all claims

vector<Claim> ClaimManager::getAllClaims() const
{
    return allClaims;
}

// Get pending claims in FIFO order

vector<Claim> ClaimManager::getPendingClaims() const
{
    return pendingClaims.getAllClaims();
}

// Get total claim count

size_t ClaimManager::getClaimCount() const
{
    return allClaims.size();
}

// Get pending claim count

size_t ClaimManager::getPendingClaimCount() const
{
    return pendingClaims.getSize();
}

// View the next pending claim without removing it

bool ClaimManager::processNextClaim(
    Claim& processedClaim
)
{
    return pendingClaims.peek(processedClaim);
}

// Restore a claim to its previous state during Undo

bool ClaimManager::restoreClaimFromUndo(
    const ClaimSnapshot& snapshot
)
{
    if (snapshot.claimId <= 0)
        return false;

    for (Claim& claim : allClaims)
    {
        if (claim.claimId != snapshot.claimId)
            continue;

        Claim previousClaim = claim;

        // Restore previous claim data
        claim = createClaimFromSnapshot(snapshot);

        // Rebuild the circular queue in claim submission order
        pendingClaims.clear();

        for (const Claim& savedClaim : allClaims)
        {
            if (savedClaim.status == "Pending")
            {
                if (!pendingClaims.Enqueue(savedClaim))
                {
                    // Restore previous state if queue rebuilding fails
                    claim = previousClaim;
                    pendingClaims.clear();

                    for (const Claim& oldClaim : allClaims)
                    {
                        if (oldClaim.status == "Pending")
                            pendingClaims.Enqueue(oldClaim);
                    }

                    return false;
                }
            }
        }

        // Save restored claim data
        if (!saveClaims())
        {
            claim = previousClaim;
            pendingClaims.clear();

            for (const Claim& oldClaim : allClaims)
            {
                if (oldClaim.status == "Pending")
                    pendingClaims.Enqueue(oldClaim);
            }

            return false;
        }

        return true;
    }

    return false;
}

