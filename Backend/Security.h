
#ifndef SECURITY_H
#define SECURITY_H

#include <string>
#include <cstddef>

class Security
{
public:
    static bool generateRandomBytes(
        unsigned char* buffer,
        std::size_t length
    );

    static std::string toHex(
        const unsigned char* data,
        std::size_t length
    );

    static bool generateToken(
        std::string& token,
        std::size_t byteLength = 32
    );

    static bool generateSalt(
        std::string& salt
    );

    static bool hashPassword(
        const std::string& password,
        const std::string& salt,
        std::string& passwordHash
    );

    static bool verifyPassword(
        const std::string& password,
        const std::string& salt,
        const std::string& storedHash
    );

    static bool constantTimeEquals(
        const std::string& first,
        const std::string& second
    );
};

#endif
