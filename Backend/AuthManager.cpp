
#include "AuthManager.h"
#include "Security.h"
#include "Config.h"

#include <nlohmann/json.hpp>

#include <fstream>
#include <filesystem>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <algorithm>

using std::string;
using std::vector;

using json = nlohmann::json;

namespace
{
    const string ADMIN_FILE =
        string(AppConfig::DATA_DIRECTORY) + "/admins.json";

    const int ACCOUNT_LOCK_MINUTES = 5;

    string getCurrentTime()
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

    string getFutureTime(int minutes)
    {
        std::time_t future =
            std::time(nullptr) + (minutes * 60);

        std::tm timeInfo{};

        localtime_s(&timeInfo, &future);

        std::ostringstream output;
        output << std::put_time(
            &timeInfo,
            "%Y-%m-%dT%H:%M:%S"
        );

        return output.str();
    }

    bool isValidText(const string& value)
    {
        return !value.empty() &&
               value.find_first_not_of(" \t\n\r") != string::npos;
    }

    json adminToJson(const Admin& admin)
    {
        return {
            {"adminId", admin.adminId},
            {"username", admin.username},
            {"passwordHash", admin.passwordHash},
            {"passwordSalt", admin.passwordSalt},
            {"fullName", admin.fullName},
            {"email", admin.email},
            {"role", admin.role},
            {"isActive", admin.isActive},
            {"createdAt", admin.createdAt},
            {"lastLoginAt", admin.lastLoginAt}
        };
    }

    Admin jsonToAdmin(const json& data)
    {
        Admin admin;

        admin.adminId = data.value("adminId", 0);
        admin.username = data.value("username", "");
        admin.passwordHash = data.value("passwordHash", "");
        admin.passwordSalt = data.value("passwordSalt", "");
        admin.fullName = data.value("fullName", "");
        admin.email = data.value("email", "");
        admin.role = data.value("role", "Admin");
        admin.isActive = data.value("isActive", true);
        admin.createdAt = data.value("createdAt", "");
        admin.lastLoginAt = data.value("lastLoginAt", "");

        return admin;
    }
}

// Constructor

AuthManager::AuthManager()
{
    failedLoginAttempts = 0;
    lockedUsername = "";
    lockExpiresAt = "";

    loadAdmins();
}

// Load admin accounts

bool AuthManager::loadAdmins()
{
    admins.clear();

    try
    {
        std::filesystem::create_directories(
            AppConfig::DATA_DIRECTORY
        );

        if (!std::filesystem::exists(ADMIN_FILE))
            return true;

        std::ifstream file(ADMIN_FILE);

        if (!file.is_open())
            return false;

        json data;
        file >> data;
        file.close();

        if (!data.is_array())
            return false;

        for (const auto& entry : data)
        {
            admins.push_back(jsonToAdmin(entry));
        }

        return true;
    }
    catch (...)
    {
        admins.clear();
        return false;
    }
}

// Save admin accounts

bool AuthManager::saveAdmins() const
{
    try
    {
        std::filesystem::create_directories(
            AppConfig::DATA_DIRECTORY
        );

        json data = json::array();

        for (const Admin& admin : admins)
        {
            data.push_back(adminToJson(admin));
        }

        string tempFile = ADMIN_FILE + ".tmp";

        {
            std::ofstream file(
                tempFile,
                std::ios::out | std::ios::trunc
            );

            if (!file.is_open())
                return false;

            file << data.dump(4);

            if (!file.good())
                return false;
        }

        std::error_code error;

        std::filesystem::rename(
            tempFile,
            ADMIN_FILE,
            error
        );

        if (error)
        {
            std::filesystem::remove(ADMIN_FILE, error);
            error.clear();

            std::filesystem::rename(
                tempFile,
                ADMIN_FILE,
                error
            );
        }

        return !error;
    }
    catch (...)
    {
        return false;
    }
}

// Initialize first admin account

bool AuthManager::initializeAdmin(
    const string& username,
    const string& password,
    const string& fullName,
    const string& email
)
{
    if (!loadAdmins())
        return false;

    if (!admins.empty())
        return false;

    if (!isValidText(username) ||
        !isValidText(fullName) ||
        !isValidText(email) ||
        password.length() < 8 ||
        password.length() > 1024)
    {
        return false;
    }

    Admin admin;

    admin.adminId = 1;
    admin.username = username;
    admin.fullName = fullName;
    admin.email = email;
    admin.role = "Admin";
    admin.isActive = true;
    admin.createdAt = getCurrentTime();

    if (!Security::generateSalt(admin.passwordSalt))
        return false;

    if (!Security::hashPassword(
        password,
        admin.passwordSalt,
        admin.passwordHash
    ))
    {
        return false;
    }

    admins.push_back(admin);

    if (!saveAdmins())
    {
        admins.clear();
        return false;
    }

    return true;
}

// Check whether an account is locked

bool AuthManager::isAccountLocked(
    const string& username
) const
{
    if (lockedUsername != username ||
        lockExpiresAt.empty())
    {
        return false;
    }

    return getCurrentTime() < lockExpiresAt;
}

// Record failed login attempt

void AuthManager::recordFailedLogin(
    const string& username
)
{
    if (lockedUsername != username)
    {
        lockedUsername = username;
        failedLoginAttempts = 0;
        lockExpiresAt = "";
    }

    failedLoginAttempts++;

    if (failedLoginAttempts >= AppConfig::MAX_LOGIN_ATTEMPTS)
    {
        lockExpiresAt = getFutureTime(
            ACCOUNT_LOCK_MINUTES
        );
    }
}

// Clear failed login attempts

void AuthManager::clearFailedAttempts(
    const string& username
)
{
    if (lockedUsername == username)
    {
        failedLoginAttempts = 0;
        lockedUsername = "";
        lockExpiresAt = "";
    }
}

// Create a new admin session

bool AuthManager::createSession(
    const Admin& admin,
    Session& newSession
)
{
    Session session;

    if (!Security::generateToken(session.token))
        return false;

    session.adminId = admin.adminId;
    session.username = admin.username;
    session.role = admin.role;
    session.createdAt = getCurrentTime();

    session.expiresAt = getFutureTime(
        AppConfig::SESSION_DURATION_MINUTES
    );

    session.isActive = true;

    sessions.push_back(session);

    newSession = session;

    return true;
}

// Check session expiration

bool AuthManager::isSessionExpired(
    const Session& session
) const
{
    return getCurrentTime() >= session.expiresAt;
}

// Admin login

bool AuthManager::login(
    const string& username,
    const string& password,
    Session& newSession,
    string& errorMessage
)
{
    errorMessage = "";

    if (!isValidText(username) || password.empty())
    {
        errorMessage = "Username and password are required.";
        return false;
    }

    if (isAccountLocked(username))
    {
        errorMessage = "Account temporarily locked. Try again later.";
        return false;
    }

    Admin* foundAdmin = nullptr;

    for (Admin& admin : admins)
    {
        if (admin.username == username)
        {
            foundAdmin = &admin;
            break;
        }
    }

    if (foundAdmin == nullptr ||
        !foundAdmin->isActive ||
        !Security::verifyPassword(
            password,
            foundAdmin->passwordSalt,
            foundAdmin->passwordHash
        ))
    {
        recordFailedLogin(username);

        errorMessage = "Invalid username or password.";

        if (isAccountLocked(username))
        {
            errorMessage =
                "Too many failed attempts. Account temporarily locked.";
        }

        return false;
    }

    clearFailedAttempts(username);

    foundAdmin->lastLoginAt = getCurrentTime();

    if (!saveAdmins())
    {
        errorMessage = "Unable to save admin login information.";
        return false;
    }

    if (!createSession(*foundAdmin, newSession))
    {
        errorMessage = "Unable to create secure session.";
        return false;
    }

    return true;
}

// Validate session token

bool AuthManager::validateSession(
    const string& token,
    Session& validSession
)
{
    if (token.empty())
        return false;

    for (Session& session : sessions)
    {
        if (session.token == token &&
            session.isActive)
        {
            if (isSessionExpired(session))
            {
                session.isActive = false;
                return false;
            }

            validSession = session;
            return true;
        }
    }

    return false;
}

// Admin logout

bool AuthManager::logout(const string& token)
{
    if (token.empty())
        return false;

    for (Session& session : sessions)
    {
        if (session.token == token &&
            session.isActive)
        {
            session.isActive = false;
            return true;
        }
    }

    return false;
}

// Remove expired sessions

void AuthManager::removeExpiredSessions()
{
    for (Session& session : sessions)
    {
        if (session.isActive &&
            isSessionExpired(session))
        {
            session.isActive = false;
        }
    }

    sessions.erase(
        std::remove_if(
            sessions.begin(),
            sessions.end(),
            [](const Session& session)
            {
                return !session.isActive;
            }
        ),
        sessions.end()
    );
}

// Clear all active sessions

void AuthManager::clearAllSessions()
{
    sessions.clear();
}

// Find admin by ID

bool AuthManager::getAdminById(
    int adminId,
    Admin& result
) const
{
    for (const Admin& admin : admins)
    {
        if (admin.adminId == adminId)
        {
            result = admin;
            return true;
        }
    }

    return false;
}

// Get total admin count

size_t AuthManager::getAdminCount() const
{
    return admins.size();
}
