#pragma once

#include <string>

class PKCE
{
public:
    static std::string generateVerifier();
    static std::string generateChallenge(
        const std::string& verifier
    );

private:
    static std::string base64UrlEncode(
        const unsigned char* data,
        size_t length
    );
};