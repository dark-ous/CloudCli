#pragma once
#include<iostream>
#include<vector>
#include<string>
#include<asio.hpp>

class LocalServer
{
public:
    void start();
    void stop();
    std::string getAuthCode();
};