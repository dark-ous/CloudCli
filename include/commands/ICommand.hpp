//Allows CommandRouter to treat all commands as the same type.
//polymorphic base class

#pragma once
#include<vector>
#include<string>
class ICommand
{
public:
    virtual ~ICommand() = default; // virtual ~ICommand(){}

    virtual void execute(const int argc,const std::vector<std::string> &args) = 0;
};