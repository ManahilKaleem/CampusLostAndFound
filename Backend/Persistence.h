#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include <string>
#include <vector>

#include "ItemSnapshot.h"
#include "Claim.h"
#include "UndoAction.h"
#include "Activity.h"

using std::string;
using std::vector;

class Persistence
{
public:
    Persistence() = default;

    bool initializeStorage() const;

    // Items
    bool saveItems(
        const vector<ItemSnapshot>& items
    ) const;

    bool loadItems(
        vector<ItemSnapshot>& items
    ) const;

    // Claims
    bool saveClaims(
        const vector<Claim>& claims
    ) const;

    bool loadClaims(
        vector<Claim>& claims
    ) const;

    // Activity records
    bool saveActivities(
        const vector<Activity>& activities
    ) const;

    bool loadActivities(
        vector<Activity>& activities
    ) const;

    // Undo history
    bool saveUndoHistory(
        const vector<UndoAction>& actions
    ) const;

    bool loadUndoHistory(
        vector<UndoAction>& actions
    ) const;

private:
    bool ensureDirectoryExists() const;
};

#endif