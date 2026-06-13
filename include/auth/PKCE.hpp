#pragma once
#include<string>
#include <openssl/rand.h>
#include<iostream>
class PKCE
{
public:
    std::string generateVerifier();
    std::string generateChallenge(const std::string &verifier);
};