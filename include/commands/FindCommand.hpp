#include<iostream>
#include<network/HttpClient.hpp>
#include<commands/ICommand.hpp>
#pragma once

class FindCommand:public ICommand

{
    public:
        void execute(const int argc,const std::vector<std::string> &args);


};