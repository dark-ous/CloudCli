#include<iostream>
#include<string>
#include "cli/commandRouter.hpp"
#include "commands/VersionCommand.hpp"
#include "commands/HelpCommand.hpp"
#include "auth/authManager.hpp"


//void printArgv(int argc, std::vector<std::string> &args)
//{
//    for(int i = 0; i < argc-1; i++)
//    {   
//       
//        std::cout << args[i] << ' ';
//    }
//    std::cout << '\n';
//}


int main ( int argc , char* argv[]){



    //if(argc < 2){
    //    std::cout << "Command Usage : /gd {command}"<< "\n";
    //    return 1;
    //};

    std::vector<std::string> args(argv+1,argv+argc);
    
    while(true){
        std::cout << "root" << ">";

        std::string command;        
        std::getline(std::cin,command);
        
        if (command == "exit")
        {
            break;
        }

        std::istringstream stream(command);
        std::vector<std::string> commandArgs;

        std::string arg;
        while(stream >> arg )
        {
            commandArgs.push_back(arg);
        }

        for(int i = 0 ; i<commandArgs.size();i++ ){
            std::cout << commandArgs[0] << "\n";
        }

        if(command.empty())
        {
            continue;
        }

        CommandRouter router;
        
        router.route(
            commandArgs.size(),commandArgs
        );

        //std::string commandName = argv[0];
        ////std::vector commandArgs= {argv.begin()+1,argv.end()};
        //
        //
        
        //router.route(argc-1,args);
    }

    //
    //if (command == "version"){
    //    VersionCommand ver;
    //    ver.execute();
    //}
    //
    //else if (command == "help"){
    //    HelpCommand help;
    //    help.execute();
    //}
//
    //else if (command =="login"){
    //    
    //    auth::login();    
    //}
//
    //else if (command == "upload"){
    //std::cout << "Command Usage : /gd {command}"<< "\n";
    //}
//
    //else if (command == "download"){
    //std::cout << "Command Usage : /gd {command}"<< "\n";
    //}
//
    //else if (command == "sync"){
    //std::cout << "Command Usage : /gd {command}"<< "\n";
    //};
//
    

}