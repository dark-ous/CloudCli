#include "commands/LoginCommand.hpp"


void LoginCommand::execute(const int argc,const std::vector<std::string> &args)
{
    authManager::login();
    
}

