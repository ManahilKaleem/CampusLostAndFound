#ifndef ADMIN_H
#define ADMIN_H

#include <string>

using std::string;

struct Admin
{
    int adminId;

    string username;
    string passwordHash;
    string passwordSalt;

    string fullName;
    string email;

    string role;
    bool isActive;

    string createdAt;
    string lastLoginAt;

    Admin()
    {
        adminId = 0;
        role = "Admin";
        isActive = true;
    }
};

#endif