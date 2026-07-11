#include<iostream>
#include<string>
#include "ICommand.hpp"
#pragma once

class CreateFolderCommand:public ICommand
{
    public:
        void execute(const int argc,const std::vector<std::string> &args);



};