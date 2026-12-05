#include "LinkedList.h"

#include <algorithm>
#include <cctype>
#include <utility>

LinkedList::LinkedList()
{
    head = nullptr;
    itemCount = 0;
}

LinkedList::~LinkedList()
{
    clear();
}

void LinkedList::copyItemData(
    Item& destination,
    const Item& source
) const
{
    destination.id = source.id;
    destination.name = source.name;
    destination.category = source.category;
    destination.description = source.description;
    destination.location = source.location;
    destination.status = source.status;

    destination.reporterType = source.reporterType;
    destination.reportedBy = source.reportedBy;
    destination.reporterId = source.reporterId;
    destination.reporterDepartment = source.reporterDepartment;

    destination.recordedBy = source.recordedBy;

    destination.createdAt = source.createdAt;
    destination.updatedAt = source.updatedAt;
}

bool LinkedList::insertItem(const Item& item)
{
    if (item.id <= 0 || itemExists(item.id))
    {
        return false;
    }

    Item* newItem = new Item();

    copyItemData(*newItem, item);
    newItem->next = nullptr;

    if (head == nullptr)
    {
        head = newItem;
    }
    else
    {
        Item* current = head;

        while (current->next != nullptr)
        {
            current = current->next;
        }

        current->next = newItem;
    }

    itemCount++;
    return true;
}

bool LinkedList::getItem(int id, Item& result) const
{
    Item* current = head;

    while (current != nullptr)
    {
        if (current->id == id)
        {
            copyItemData(result, *current);
            result.next = nullptr;
            return true;
        }

        current = current->next;
    }

    return false;
}

bool LinkedList::getItemSnapshot(
    int id,
    ItemSnapshot& snapshot
) const
{
    Item* current = head;

    while (current != nullptr)
    {
        if (current->id == id)
        {
            snapshot = ItemSnapshot(*current);
            return true;
        }

        current = current->next;
    }

    return false;
}

bool LinkedList::itemExists(int id) const
{
    Item* current = head;

    while (current != nullptr)
    {
        if (current->id == id)
        {
            return true;
        }

        current = current->next;
    }

    return false;
}

vector<ItemSnapshot> LinkedList::getAllItems() const
{
    vector<ItemSnapshot> items;
    items.reserve(itemCount);

    Item* current = head;

    while (current != nullptr)
    {
        items.push_back(ItemSnapshot(*current));
        current = current->next;
    }

    return items;
}

vector<ItemSnapshot> LinkedList::getFoundItems() const
{
    vector<ItemSnapshot> items;

    Item* current = head;

    while (current != nullptr)
    {
        if (current->status == "Found")
        {
            items.push_back(ItemSnapshot(*current));
        }

        current = current->next;
    }

    return items;
}

bool LinkedList::containsText(
    const string& text,
    const string& query
) const
{
    if (query.empty())
    {
        return true;
    }

    string searchableText = text;
    string searchableQuery = query;

    transform(
        searchableText.begin(),
        searchableText.end(),
        searchableText.begin(),
        [](unsigned char character)
        {
            return static_cast<char>(tolower(character));
        }
    );

    transform(
        searchableQuery.begin(),
        searchableQuery.end(),
        searchableQuery.begin(),
        [](unsigned char character)
        {
            return static_cast<char>(tolower(character));
        }
    );

    return searchableText.find(searchableQuery) != string::npos;
}

vector<ItemSnapshot> LinkedList::searchItems(
    const string& query
) const
{
    vector<ItemSnapshot> results;

    Item* current = head;

    while (current != nullptr)
    {
        bool matched =
            containsText(current->name, query) ||
            containsText(current->category, query) ||
            containsText(current->description, query) ||
            containsText(current->location, query) ||
            containsText(current->status, query);

        if (matched)
        {
            results.push_back(ItemSnapshot(*current));
        }

        current = current->next;
    }

    return results;
}

vector<ItemSnapshot> LinkedList::filterItems(
    const string& category,
    const string& status
) const
{
    vector<ItemSnapshot> results;

    Item* current = head;

    while (current != nullptr)
    {
        bool categoryMatches =
            category.empty() ||
            containsText(current->category, category);

        bool statusMatches =
            status.empty() ||
            containsText(current->status, status);

        if (categoryMatches && statusMatches)
        {
            results.push_back(ItemSnapshot(*current));
        }

        current = current->next;
    }

    return results;
}

bool LinkedList::updateItem(
    int id,
    const Item& updatedItem
)
{
    if (updatedItem.id != id)
    {
        return false;
    }

    Item* current = head;

    while (current != nullptr)
    {
        if (current->id == id)
        {
            copyItemData(*current, updatedItem);
            return true;
        }

        current = current->next;
    }

    return false;
}

bool LinkedList::deleteItem(
    int id,
    ItemSnapshot* deletedSnapshot
)
{
    Item* current = head;
    Item* previous = nullptr;

    while (current != nullptr)
    {
        if (current->id == id)
        {
            if (deletedSnapshot != nullptr)
            {
                *deletedSnapshot = ItemSnapshot(*current);
            }

            if (previous == nullptr)
            {
                head = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            delete current;
            itemCount--;

            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

bool LinkedList::restoreItem(
    const ItemSnapshot& snapshot
)
{
    if (snapshot.id <= 0 || itemExists(snapshot.id))
    {
        return false;
    }

    Item restoredItem;

    restoredItem.id = snapshot.id;
    restoredItem.name = snapshot.name;
    restoredItem.category = snapshot.category;
    restoredItem.description = snapshot.description;
    restoredItem.location = snapshot.location;
    restoredItem.status = snapshot.status;

    restoredItem.reporterType = snapshot.reporterType;
    restoredItem.reportedBy = snapshot.reportedBy;
    restoredItem.reporterId = snapshot.reporterId;
    restoredItem.reporterDepartment = snapshot.reporterDepartment;

    restoredItem.recordedBy = snapshot.recordedBy;

    restoredItem.createdAt = snapshot.createdAt;
    restoredItem.updatedAt = snapshot.updatedAt;

    return insertItem(restoredItem);
}

bool LinkedList::updateItemFromSnapshot(
    const ItemSnapshot& snapshot
)
{
    Item updatedItem;

    updatedItem.id = snapshot.id;
    updatedItem.name = snapshot.name;
    updatedItem.category = snapshot.category;
    updatedItem.description = snapshot.description;
    updatedItem.location = snapshot.location;
    updatedItem.status = snapshot.status;

    updatedItem.reporterType = snapshot.reporterType;
    updatedItem.reportedBy = snapshot.reportedBy;
    updatedItem.reporterId = snapshot.reporterId;
    updatedItem.reporterDepartment = snapshot.reporterDepartment;

    updatedItem.recordedBy = snapshot.recordedBy;

    updatedItem.createdAt = snapshot.createdAt;
    updatedItem.updatedAt = snapshot.updatedAt;

    return updateItem(snapshot.id, updatedItem);
}

Item* LinkedList::getMiddle(Item* start)
{
    if (start == nullptr || start->next == nullptr)
    {
        return start;
    }

    Item* slow = start;
    Item* fast = start->next;

    while (fast != nullptr && fast->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

Item* LinkedList::mergeSortedLists(
    Item* left,
    Item* right
)
{
    if (left == nullptr)
    {
        return right;
    }

    if (right == nullptr)
    {
        return left;
    }

    Item* result = nullptr;

    if (left->id <= right->id)
    {
        result = left;
        result->next = mergeSortedLists(left->next, right);
    }
    else
    {
        result = right;
        result->next = mergeSortedLists(left, right->next);
    }

    return result;
}

Item* LinkedList::mergeSort(Item* start)
{
    if (start == nullptr || start->next == nullptr)
    {
        return start;
    }

    Item* middle = getMiddle(start);
    Item* secondHalf = middle->next;

    middle->next = nullptr;

    Item* left = mergeSort(start);
    Item* right = mergeSort(secondHalf);

    return mergeSortedLists(left, right);
}

void LinkedList::sortById()
{
    head = mergeSort(head);
}

size_t LinkedList::getCount() const
{
    return itemCount;
}

bool LinkedList::isEmpty() const
{
    return head == nullptr;
}

void LinkedList::clear()
{
    Item* current = head;

    while (current != nullptr)
    {
        Item* nextItem = current->next;
        delete current;
        current = nextItem;
    }

    head = nullptr;
    itemCount = 0;
}