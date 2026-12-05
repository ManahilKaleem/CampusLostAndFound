
#ifndef CLAIM_H
#define CLAIM_H

#include <string>

using std::string;

struct Claim
{
    // Unique claim identification
    int claimId;

    // ID of the found item being claimed
    int itemId;

    // Claimant information
    string claimantType;
    string claimantName;
    string claimantId;
    string claimantDepartment;
    string contactInformation;

    // Why the claimant believes the item belongs to them
    string claimDescription;

    // Claim status: Pending, Approved, Rejected
    string status;

    // Backend-generated timestamps
    string submittedAt;
    string reviewedAt;

    // Admin review information
    string reviewedBy;
    string reviewNote;

    // Default constructor
    Claim()
    {
        claimId = 0;
        itemId = 0;
        status = "Pending";
    }
};

#endif
