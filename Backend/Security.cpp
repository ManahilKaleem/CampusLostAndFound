
#include "Security.h"

#include <winsock2.h>
#include <windows.h>
#include <bcrypt.h>

#include <vector>

using std::string;
using std::size_t;
using std::vector;

namespace
{
    const ULONG HASH_ITERATIONS = 310000;
    const ULONG HASH_LENGTH = 32;

    bool decodeHex(
        const string& hex,
        vector<unsigned char>& bytes
    )
    {
        if (hex.empty() || hex.length() % 2 != 0)
            return false;

        bytes.clear();
        bytes.reserve(hex.length() / 2);

        for (size_t i = 0; i < hex.length(); i += 2)
        {
            auto hexValue = [](char c) -> int
            {
                if (c >= '0' && c <= '9')
                    return c - '0';

                if (c >= 'a' && c <= 'f')
                    return c - 'a' + 10;

                if (c >= 'A' && c <= 'F')
                    return c - 'A' + 10;

                return -1;
            };

            int high = hexValue(hex[i]);
            int low = hexValue(hex[i + 1]);

            if (high < 0 || low < 0)
                return false;

            bytes.push_back(
                static_cast<unsigned char>(
                    (high << 4) | low
                )
            );
        }

        return true;
    }
}

// Generate cryptographically secure random bytes

bool Security::generateRandomBytes(
    unsigned char* buffer,
    size_t length
)
{
    if (buffer == nullptr || length == 0 ||
        length > 0xFFFFFFFFULL)
    {
        return false;
    }

    NTSTATUS status = BCryptGenRandom(
        nullptr,
        buffer,
        static_cast<ULONG>(length),
        BCRYPT_USE_SYSTEM_PREFERRED_RNG
    );

    return BCRYPT_SUCCESS(status);
}

// Convert bytes into hexadecimal text

string Security::toHex(
    const unsigned char* data,
    size_t length
)
{
    const char HEX[] = "0123456789abcdef";

    if (data == nullptr || length == 0)
        return "";

    string result;
    result.reserve(length * 2);

    for (size_t i = 0; i < length; i++)
    {
        result.push_back(HEX[data[i] >> 4]);
        result.push_back(HEX[data[i] & 0x0F]);
    }

    return result;
}

// Generate secure session token

bool Security::generateToken(
    string& token,
    size_t byteLength
)
{
    if (byteLength < 32 || byteLength > 128)
        return false;

    vector<unsigned char> randomBytes(byteLength);

    if (!generateRandomBytes(
        randomBytes.data(),
        randomBytes.size()
    ))
    {
        return false;
    }

    token = toHex(
        randomBytes.data(),
        randomBytes.size()
    );

    return !token.empty();
}

// Generate password salt

bool Security::generateSalt(string& salt)
{
    unsigned char randomBytes[32];

    if (!generateRandomBytes(
        randomBytes,
        sizeof(randomBytes)
    ))
    {
        return false;
    }

    salt = toHex(
        randomBytes,
        sizeof(randomBytes)
    );

    return !salt.empty();
}

// Generate PBKDF2 SHA-256 password hash

bool Security::hashPassword(
    const string& password,
    const string& salt,
    string& passwordHash
)
{
    if (password.empty() || password.length() > 1024)
        return false;

    vector<unsigned char> saltBytes;

    if (!decodeHex(salt, saltBytes))
        return false;

    if (saltBytes.size() < 16 || saltBytes.size() > 64)
        return false;

    BCRYPT_ALG_HANDLE algorithm = nullptr;

    NTSTATUS status = BCryptOpenAlgorithmProvider(
        &algorithm,
        BCRYPT_SHA256_ALGORITHM,
        nullptr,
        BCRYPT_ALG_HANDLE_HMAC_FLAG
    );

    if (!BCRYPT_SUCCESS(status))
        return false;

    vector<unsigned char> hash(HASH_LENGTH);

    status = BCryptDeriveKeyPBKDF2(
        algorithm,
        reinterpret_cast<PUCHAR>(
            const_cast<char*>(password.data())
        ),
        static_cast<ULONG>(password.length()),
        saltBytes.data(),
        static_cast<ULONG>(saltBytes.size()),
        HASH_ITERATIONS,
        hash.data(),
        HASH_LENGTH,
        0
    );

    BCryptCloseAlgorithmProvider(algorithm, 0);

    if (!BCRYPT_SUCCESS(status))
        return false;

    passwordHash = toHex(
        hash.data(),
        hash.size()
    );

    return !passwordHash.empty();
}

// Verify entered password

bool Security::verifyPassword(
    const string& password,
    const string& salt,
    const string& storedHash
)
{
    if (storedHash.length() != HASH_LENGTH * 2)
        return false;

    string calculatedHash;

    if (!hashPassword(
        password,
        salt,
        calculatedHash
    ))
    {
        return false;
    }

    return constantTimeEquals(
        calculatedHash,
        storedHash
    );
}

// Constant-time string comparison

bool Security::constantTimeEquals(
    const string& first,
    const string& second
)
{
    if (first.length() != second.length())
        return false;

    unsigned char difference = 0;

    for (size_t i = 0; i < first.length(); i++)
    {
        difference |= static_cast<unsigned char>(
            first[i] ^ second[i]
        );
    }

    return difference == 0;
}
