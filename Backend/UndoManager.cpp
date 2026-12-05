
#include "UndoManager.h"

#include <string>
#include <vector>

namespace
{
    Item createItemFromSnapshot(const ItemSnapshot& snapshot)
    {
        Item item;

        item.id = snapshot.id;
        item.name = snapshot.name;
        item.category = snapshot.category;
        item.description = snapshot.description;
        item.location = snapshot.location;
        item.status = snapshot.status;

        item.reporterType = snapshot.reporterType;
        item.reportedBy = snapshot.reportedBy;
        item.reporterId = snapshot.reporterId;
        item.reporterDepartment = snapshot.reporterDepartment;

        item.recordedBy = snapshot.recordedBy;
        item.createdAt = snapshot.createdAt;
        item.updatedAt = snapshot.updatedAt;

        item.next = nullptr;

        return item;
    }
}

UndoManager::UndoManager()
    : itemManager(nullptr),
      claimManager(nullptr)
{
}

void UndoManager::setItemManager(ItemManager* manager)
{
    itemManager = manager;
}

void UndoManager::setClaimManager(ClaimManager* manager)
{
    claimManager = manager;
}

bool UndoManager::initialize()
{
    std::vector<UndoAction> actions;

    if (!persistence.loadUndoHistory(actions))
        return false;

    undoHistory.clear();

    for (const UndoAction& action : actions)
    {
        if (!undoHistory.push(action))
            return false;
    }

    return true;
}

bool UndoManager::saveHistory() const
{
    return persistence.saveUndoHistory(
        undoHistory.getAllActions()
    );
}

bool UndoManager::recordAction(const UndoAction& action)
{
    if (undoHistory.isFull())
        return false;

    if (!undoHistory.push(action))
        return false;

    if (!saveHistory())
    {
        UndoAction removedAction;
        undoHistory.pop(removedAction);
        return false;
    }

    return true;
}

bool UndoManager::undoLastAction(
    const string& performedBy,
    string& message)
{
    if (itemManager == nullptr || claimManager == nullptr)
    {
        message = "Undo Manager is not connected properly.";
        return false;
    }

    UndoAction action;

    if (!undoHistory.peek(action))
    {
        message = "No action available to undo.";
        return false;
    }

    bool success = true;

    switch (action.actionType)
    {
        case UndoActionType::AddItem:
        {
            for (int id : action.createdItemIds)
            {
                if (!itemManager->deleteItem(
                        id, performedBy, "Admin"))
                {
                    success = false;
                    break;
                }
            }
            break;
        }

        case UndoActionType::UpdateItem:
        {
            for (const ItemSnapshot& snapshot : action.previousItems)
            {
                Item item = createItemFromSnapshot(snapshot);

                if (!itemManager->updateItem(
                        snapshot.id, item, performedBy, "Admin"))
                {
                    success = false;
                    break;
                }
            }
            break;
        }

        case UndoActionType::DeleteItem:
        {
            for (const ItemSnapshot& snapshot : action.previousItems)
            {
                Item item = createItemFromSnapshot(snapshot);

                if (!itemManager->addItem(
                        item, performedBy, "Admin"))
                {
                    success = false;
                    break;
                }
            }
            break;
        }

        case UndoActionType::ApproveClaim:
        case UndoActionType::RejectClaim:
        {
            for (const ClaimSnapshot& snapshot : action.previousClaims)
            {
                if (!claimManager->restoreClaimFromUndo(snapshot))
                {
                    success = false;
                    break;
                }
            }
            break;
        }

        default:
        {
            success = false;
            break;
        }
    }

    if (!success)
    {
        message = "Undo failed. The action could not be reversed.";
        return false;
    }

    UndoAction removedAction;

    if (!undoHistory.pop(removedAction))
    {
        message = "Action was reversed, but history could not be updated.";
        return false;
    }

    if (!saveHistory())
    {
        message = "Action was reversed, but history could not be saved.";
        return false;
    }

    message = "Last action successfully undone.";
    return true;
}

bool UndoManager::getLatestAction(UndoAction& action) const
{
    return undoHistory.peek(action);
}

std::vector<UndoAction> UndoManager::getUndoHistory() const
{
    return undoHistory.getAllActions();
}

size_t UndoManager::getHistoryCount() const
{
    return undoHistory.getSize();
}

bool UndoManager::isEmpty() const
{
    return undoHistory.isEmpty();
}

void UndoManager::clearHistory()
{
    undoHistory.clear();
    saveHistory();
}
