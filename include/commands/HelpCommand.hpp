#pragma once
#include "ICommand.hpp"
class HelpCommand : public ICommand
{
public:
    void execute(const int argc,const std::vector<std::string> &args);
    
};