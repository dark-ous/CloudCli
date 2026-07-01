#pragma once
#include<iostream>
#include<string>

struct Token
{
    std::string accessToken;
    std::string refreshToken;
    int expiresIn;
};