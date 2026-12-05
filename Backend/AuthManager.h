#ifndef AUTHMANAGER_H
#define AUTHMANAGER_H

#include <string>
#include <vector>
#include <cstddef>

#include "Admin.h"
#include "Session.h"
#include "Config.h"

using std::string;
using std::vector;
using std::size_t;

class AuthManager
{
private:
    vector<Admin> admins;
    vector<Session> sessions;

    int failedLoginAttempts;
    string lockedUsername;
    string lockExpiresAt;

    bool loadAdmins();
    bool saveAdmins() const;

    bool isAccountLocked(const string& username) const;
    void recordFailedLogin(const string& username);
    void clearFailedAttempts(const string& username);

    bool createSession(
        const Admin& admin,
        Session& newSession
    );

    bool isSessionExpired(const Session& session) const;

public:
    AuthManager();

    // Initial admin setup
    bool initializeAdmin(
        const string& username,
        const string& password,
        const string& fullName,
        const string& email
    );

    // Admin authentication
    bool login(
        const string& username,
        const string& password,
        Session& newSession,
        string& errorMessage
    );

    // Session validation
    bool validateSession(
        const string& token,
        Session& validSession
    );

    // Logout
    bool logout(const string& token);

    // Session management
    void removeExpiredSessions();
    void clearAllSessions();

    // Admin information
    bool getAdminById(
        int adminId,
        Admin& result
    ) const;

    size_t getAdminCount() const;
};

#endif