#pragma once
#include<iostream>
#include<vector>
#include<string>
#include<asio.hpp>

class LocalServer
{
public:
    static std::string start();
    static void stop();
    std::string getAuthCode();
private:
    static std::string prasehttpRequest(const std::string &request_line);
};