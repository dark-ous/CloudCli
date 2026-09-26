#include<iostream>
#include<string>
#include "cli/commandRouter.hpp"
#include "commands/VersionCommand.hpp"
#include "commands/HelpCommand.hpp"
#include "auth/authManager.hpp"

int main ( int argc , char* argv[]){

    if(argc < 2){
        std::cout << "Command Usage : /cloudctl {command}"<< "\n";
        return 1;
    };
    std::vector<std::string> args(argv+1,argv+argc);
    
    std::string commandName = argv[0];
 
    CommandRouter router;
    router.route(argc-1,args);
}