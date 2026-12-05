
#ifndef ITEM_H
#define ITEM_H

#include <string>

using std::string;

struct Item
{
    // Unique item identification
    int id;

    // Basic item information
    string name;
    string category;
    string description;
    string location;

    // Item status: Lost, Found, Claimed, Returned
    string status;

    // Person who reported the item
    string reporterType;
    string reportedBy;
    string reporterId;
    string reporterDepartment;

    // Admin who recorded or last managed the item
    string recordedBy;

    // Backend-generated timestamps
    string createdAt;
    string updatedAt;

    // Singly Linked List pointer
    Item* next;

    // Constructor
    Item()
    {
        id = 0;
        status = "Lost";
        next = nullptr;
    }
};

#endif
