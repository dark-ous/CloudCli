
#pragma once
#include<iostream>
#include "auth/authManager.hpp"
#include "ICommand.hpp"

class LoginCommand: public ICommand
{
public:
    void execute(const int argc,const std::vector<std::string> &args);
};