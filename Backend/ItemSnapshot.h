
#ifndef ITEMSNAPSHOT_H
#define ITEMSNAPSHOT_H

#include <string>
#include "Item.h"

using std::string;

struct ItemSnapshot
{
    int id;

    string name;
    string category;
    string description;
    string location;
    string status;

    string reporterType;
    string reportedBy;
    string reporterId;
    string reporterDepartment;

    string recordedBy;

    string createdAt;
    string updatedAt;

    // Default constructor
    ItemSnapshot()
    {
        id = 0;
    }

    // Create a snapshot from an existing item
    explicit ItemSnapshot(const Item& item)
    {
        id = item.id;

        name = item.name;
        category = item.category;
        description = item.description;
        location = item.location;
        status = item.status;

        reporterType = item.reporterType;
        reportedBy = item.reportedBy;
        reporterId = item.reporterId;
        reporterDepartment = item.reporterDepartment;

        recordedBy = item.recordedBy;

        createdAt = item.createdAt;
        updatedAt = item.updatedAt;
    }
};

#endif
