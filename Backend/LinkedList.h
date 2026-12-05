
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <string>
#include <vector>
#include <cstddef>

#include "Item.h"
#include "ItemSnapshot.h"

using std::string;
using std::vector;
using std::size_t;

class LinkedList
{
private:
    Item* head;
    size_t itemCount;

    // Merge Sort helper functions
    Item* getMiddle(Item* start);
    Item* mergeSortedLists(Item* left, Item* right);
    Item* mergeSort(Item* start);

    // Case-insensitive text matching
    bool containsText(const string& text, const string& query) const;

    // Copy item data without copying its linked-list pointer
    void copyItemData(Item& destination, const Item& source) const;

public:
    // Constructor and destructor
    LinkedList();
    ~LinkedList();

    // Prevent accidental shallow copying
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // Item insertion and retrieval
    bool insertItem(const Item& item);
    bool getItem(int id, Item& result) const;
    bool getItemSnapshot(int id, ItemSnapshot& snapshot) const;

    // Item searching and filtering
    bool itemExists(int id) const;
    vector<ItemSnapshot> getAllItems() const;
    vector<ItemSnapshot> getFoundItems() const;

    vector<ItemSnapshot> searchItems(
        const string& query
    ) const;

    vector<ItemSnapshot> filterItems(
        const string& category,
        const string& status
    ) const;

    // Item modification
    bool updateItem(int id, const Item& updatedItem);
    bool deleteItem(int id, ItemSnapshot* deletedSnapshot = nullptr);

    // Snapshot restoration for Undo
    bool restoreItem(const ItemSnapshot& snapshot);

    bool updateItemFromSnapshot(
        const ItemSnapshot& snapshot
    );

    // Sorting
    void sortById();

    // List information and memory management
    size_t getCount() const;
    bool isEmpty() const;
    void clear();
};

#endif
