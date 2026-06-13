#include "commands/VersionCommand.hpp"
#include <iostream>

void VersionCommand::execute(const int argc,const std::vector<std::string> &args)
{   
    if(!(argc-1)){
        std::cout << "CloudCtl v0.1.0\n";
    }
    else{
        std::cout << "too many arguments!\n";
    }

}