#include<iostream>
#include"ICommand.hpp"
#pragma once
class WhoAmICommand: public ICommand
{
    public:
        void execute(const int argc,const std::vector<std::string> &args);
};