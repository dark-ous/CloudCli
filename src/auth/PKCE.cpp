#include <openssl/rand.h>
#include <string>
#include <vector>
#include <stdexcept>
#include "auth/PKCE.hpp"

std::string PKCE::generateVerifier()
{
    const int verifierLength = 32;

    std::vector<unsigned char> buffer(verifierLength);

    if (RAND_bytes(buffer.data(), buffer.size()) != 1)
    {
        throw std::runtime_error(
            "Failed to generate random bytes"
        );
    }

    static const char chars[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789"
        "-._~";

    std::string verifier;
    verifier.reserve(64);

    for (unsigned char byte : buffer)
    {
        unsigned char randomByte = byte;

        int characterIndex = randomByte % (sizeof(chars) - 1);

        verifier += chars[characterIndex];
    }

    return verifier;
}