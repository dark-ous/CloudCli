#pragma once
#include<iostream>
#include<vector>
#include<string>
#include<asio.hpp>

class LocalServer
{
public:
    static void start();
    static void stop();
    std::string getAuthCode();
};