#include"commands/WhoAmICommand.hpp"
#include"auth/authManager.hpp"
#include <iostream>

void WhoAmICommand::execute(const int argc,const std::vector<std::string> &args){
        std::cout<< "Who Am I\n";
        authManager::whoami();
}

