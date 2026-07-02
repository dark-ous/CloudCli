#include<iostream>
#include<string>
#include "ICommand.hpp"
#include<nlohmann/json.hpp>

#pragma once


class ListCommand:public ICommand
{
    public:
        void execute(const int argc,const std::vector<std::string> &args);

};