#ifndef UNDOACTION_H
#define UNDOACTION_H

#include <string>
#include <vector>

#include "ItemSnapshot.h"
#include "ClaimSnapshot.h"

using std::string;
using std::vector;

enum class UndoActionType
{
    AddItem,
    UpdateItem,
    DeleteItem,
    ApproveClaim,
    RejectClaim
};

struct UndoAction
{
    UndoActionType actionType;

    // Previous states of affected records
    vector<ItemSnapshot> previousItems;
    vector<ClaimSnapshot> previousClaims;

    // Records created by the action
    vector<int> createdItemIds;
    vector<int> createdClaimIds;

    int itemId;
    int claimId;

    string performedBy;
    string performedAt;
    string description;

    UndoAction()
    {
        actionType = UndoActionType::AddItem;

        itemId = 0;
        claimId = 0;
    }
};

#endif