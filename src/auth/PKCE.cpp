#include "auth/PKCE.hpp"
#include <array>
#include <stdexcept>
#include <string>
#include <openssl/rand.h>
#include <openssl/sha.h>
#include <vector>
std::string PKCE::base64UrlEncode(
    const unsigned char* data,
    size_t length
)
{
    int encodedLength =
        4 * ((static_cast<int>(length) + 2) / 3);

    std::vector<unsigned char> encoded(
        encodedLength + 1
    );

    EVP_EncodeBlock(
        encoded.data(),
        data,
        static_cast<int>(length)
    );

    std::string result(
        reinterpret_cast<char*>(encoded.data())
    );

    result.erase(result.find('\0'));

    for (char& c : result)
    {
        if (c == '+')
            c = '-';
        else if (c == '/')
            c = '_';
    }

    while (!result.empty() &&
           result.back() == '=')
    {
        result.pop_back();
    }

    return result;
}


std::string PKCE::generateVerifier()
{
    std::array<unsigned char, 32> bytes;

    if (RAND_bytes(bytes.data(),
                   static_cast<int>(bytes.size())) != 1)
    {
        throw std::runtime_error(
            "Failed to generate verifier"
        );
    }

    return base64UrlEncode(
        bytes.data(),
        bytes.size()
    );
}