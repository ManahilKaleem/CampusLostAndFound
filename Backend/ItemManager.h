
#ifndef ITEMMANAGER_H
#define ITEMMANAGER_H

#include <string>
#include <vector>
#include <cstddef>
using std::size_t;
#include "Item.h"
#include "ItemSnapshot.h"
#include "LinkedList.h"
#include "Persistence.h"
#include "ActivityManager.h"

using std::string;
using std::vector;

class ItemManager
{
private:
    LinkedList items;
    Persistence persistence;
    ActivityManager* activityManager;

    bool saveItems() const;

public:
    ItemManager();

    void setActivityManager(
        ActivityManager* manager
    );

    bool initialize();

    bool addItem(
        const Item& item,
        const string& performedBy,
        const string& performedByRole
    );

    bool updateItem(
        int itemId,
        const Item& updatedItem,
        const string& performedBy,
        const string& performedByRole
    );

    bool deleteItem(
        int itemId,
        const string& performedBy,
        const string& performedByRole
    );

    bool getItem(
        int itemId,
        Item& result
    ) const;

    bool itemExists(int itemId) const;

    vector<ItemSnapshot> getAllItems() const;

    vector<ItemSnapshot> getFoundItems() const;

    vector<ItemSnapshot> searchItems(
        const string& query
    ) const;

    vector<ItemSnapshot> filterItems(
        const string& category,
        const string& status
    ) const;

    void sortItemsById();

    size_t getItemCount() const;

    bool isEmpty() const;
};

#endif
