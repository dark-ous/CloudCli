#pragma once

#include <array>
#include <stdexcept>
#include <string>
#include <openssl/rand.h>
#include <openssl/sha.h>
#include <vector>

namespace PKCE
{

    std::string generateVerifier();
    std::string generateChallenge(const std::string& verifier);
    std::string base64UrlEncode(const unsigned char* data,size_t length);
};