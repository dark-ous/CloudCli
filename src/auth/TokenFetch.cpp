#include<iostream>
#include<nlohmann/json.hpp>
#include<fstream>
#include"auth/TokenFetch.hpp"
#include<string>

std::string TokenFetch::fetchAccessToken()
{
        std::ifstream file("tokens.json");

        nlohmann::json json;
        
        file >> json;

        std::string accessToken=json["access_token"];
        
        return accessToken;
}