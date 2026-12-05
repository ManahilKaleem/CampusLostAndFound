
#include "ItemManager.h"

#include <ctime>
#include <iomanip>
#include <sstream>

namespace
{
    string getItemTime()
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

    bool isValidStatus(const string& status)
    {
        return status == "Lost" || status == "Found";
    }
}

// Constructor

ItemManager::ItemManager()
{
    activityManager = nullptr;
}

// Connect ActivityManager

void ItemManager::setActivityManager(
    ActivityManager* manager
)
{
    activityManager = manager;
}

// Initialize item manager and load saved items

bool ItemManager::initialize()
{
    items.clear();

    if (!persistence.initializeStorage())
        return false;

    vector<ItemSnapshot> savedItems;

    if (!persistence.loadItems(savedItems))
        return false;

    for (const ItemSnapshot& snapshot : savedItems)
    {
        if (!items.restoreItem(snapshot))
        {
            items.clear();
            return false;
        }
    }

    return true;
}

// Save all items

bool ItemManager::saveItems() const
{
    return persistence.saveItems(
        items.getAllItems()
    );
}

// Add a new item

bool ItemManager::addItem(
    const Item& item,
    const string& performedBy,
    const string& performedByRole
)
{
    if (item.id <= 0 ||
        item.name.empty() ||
        item.category.empty() ||
        item.location.empty() ||
        !isValidStatus(item.status))
    {
        return false;
    }

    if (items.itemExists(item.id))
        return false;

    Item newItem = item;

    string currentTime = getItemTime();

    newItem.createdAt = currentTime;
    newItem.updatedAt = currentTime;
    newItem.recordedBy = performedBy;
    newItem.next = nullptr;

    if (!items.insertItem(newItem))
        return false;

    if (!saveItems())
    {
        items.deleteItem(item.id);
        return false;
    }

    if (activityManager != nullptr)
    {
        activityManager->addActivity(
            ActivityType::ItemAdded,
            performedBy,
            performedByRole,
            "Added item: " + newItem.name,
            newItem.id
        );
    }

    return true;
}

// Update an existing item

bool ItemManager::updateItem(
    int itemId,
    const Item& updatedItem,
    const string& performedBy,
    const string& performedByRole
)
{
    ItemSnapshot previousSnapshot;

    if (!items.getItemSnapshot(
        itemId,
        previousSnapshot
    ))
    {
        return false;
    }

    if (updatedItem.name.empty() ||
        updatedItem.category.empty() ||
        updatedItem.location.empty() ||
        !isValidStatus(updatedItem.status))
    {
        return false;
    }

    Item newItem = updatedItem;

    newItem.id = itemId;
    newItem.createdAt = previousSnapshot.createdAt;
    newItem.updatedAt = getItemTime();
    newItem.recordedBy = performedBy;
    newItem.next = nullptr;

    if (!items.updateItem(itemId, newItem))
        return false;

    if (!saveItems())
    {
        items.updateItemFromSnapshot(
            previousSnapshot
        );

        return false;
    }

    if (activityManager != nullptr)
    {
        activityManager->addActivity(
            ActivityType::ItemUpdated,
            performedBy,
            performedByRole,
            "Updated item: " + newItem.name,
            itemId
        );
    }

    return true;
}

// Delete an item

bool ItemManager::deleteItem(
    int itemId,
    const string& performedBy,
    const string& performedByRole
)
{
    ItemSnapshot deletedSnapshot;

    if (!items.deleteItem(
        itemId,
        &deletedSnapshot
    ))
    {
        return false;
    }

    if (!saveItems())
    {
        items.restoreItem(deletedSnapshot);
        return false;
    }

    if (activityManager != nullptr)
    {
        activityManager->addActivity(
            ActivityType::ItemDeleted,
            performedBy,
            performedByRole,
            "Deleted item: " + deletedSnapshot.name,
            itemId
        );
    }

    return true;
}

// Get item by ID

bool ItemManager::getItem(
    int itemId,
    Item& result
) const
{
    return items.getItem(itemId, result);
}

// Check whether item exists

bool ItemManager::itemExists(int itemId) const
{
    return items.itemExists(itemId);
}

// Get all items

vector<ItemSnapshot> ItemManager::getAllItems() const
{
    return items.getAllItems();
}

// Get only found items

vector<ItemSnapshot> ItemManager::getFoundItems() const
{
    return items.getFoundItems();
}

// Search items

vector<ItemSnapshot> ItemManager::searchItems(
    const string& query
) const
{
    return items.searchItems(query);
}

// Filter items

vector<ItemSnapshot> ItemManager::filterItems(
    const string& category,
    const string& status
) const
{
    return items.filterItems(category, status);
}

// Sort items by ID using Merge Sort

void ItemManager::sortItemsById()
{
    items.sortById();
    saveItems();
}

// Get total item count

size_t ItemManager::getItemCount() const
{
    return items.getCount();
}

// Check whether item list is empty

bool ItemManager::isEmpty() const
{
    return items.isEmpty();
}
