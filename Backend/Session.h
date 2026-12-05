#ifndef SESSION_H
#define SESSION_H

#include <string>

using std::string;

struct Session
{
    string token;

    int adminId;
    string username;
    string role;

    string createdAt;
    string expiresAt;

    bool isActive;

    Session()
    {
        adminId = 0;
        role = "Admin";
        isActive = false;
    }
};

#endif