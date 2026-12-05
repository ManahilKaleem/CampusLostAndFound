
#ifndef UNDOMANAGER_H
#define UNDOMANAGER_H

#include <string>
#include <vector>
#include <cstddef>

#include "Stack.h"
#include "Persistence.h"
#include "ItemManager.h"
#include "ClaimManager.h"
#include "ClaimSnapshot.h"
using std::string;
using std::vector;
using std::size_t;

class UndoManager
{
private:
    Stack undoHistory;
    Persistence persistence;

    ItemManager* itemManager;
    ClaimManager* claimManager;

    bool saveHistory() const;

public:
    UndoManager();
    bool restoreClaimFromUndo(
    const ClaimSnapshot& snapshot
    );
    void setItemManager(ItemManager* manager);

    void setClaimManager(ClaimManager* manager);

    bool initialize();

    bool recordAction(const UndoAction& action);

    bool undoLastAction(
        const string& performedBy,
        string& message
    );

    bool getLatestAction(
        UndoAction& action
    ) const;

    vector<UndoAction> getUndoHistory() const;

    size_t getHistoryCount() const;

    bool isEmpty() const;

    void clearHistory();
};

#endif
