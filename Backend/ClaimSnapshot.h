
#ifndef CLAIMSNAPSHOT_H
#define CLAIMSNAPSHOT_H

#include <string>
#include "Claim.h"

using std::string;

struct ClaimSnapshot
{
    int claimId;
    int itemId;

    string claimantType;
    string claimantName;
    string claimantId;
    string claimantDepartment;
    string contactInformation;

    string claimDescription;
    string status;

    string submittedAt;
    string reviewedAt;

    string reviewedBy;
    string reviewNote;

    ClaimSnapshot()
    {
        claimId = 0;
        itemId = 0;
    }

    explicit ClaimSnapshot(const Claim& claim)
    {
        claimId = claim.claimId;
        itemId = claim.itemId;

        claimantType = claim.claimantType;
        claimantName = claim.claimantName;
        claimantId = claim.claimantId;
        claimantDepartment = claim.claimantDepartment;
        contactInformation = claim.contactInformation;

        claimDescription = claim.claimDescription;
        status = claim.status;

        submittedAt = claim.submittedAt;
        reviewedAt = claim.reviewedAt;

        reviewedBy = claim.reviewedBy;
        reviewNote = claim.reviewNote;
    }
};

#endif
