#include<cli/commandRouter.hpp>
#include"commands/HelpCommand.hpp"
#include"commands/VersionCommand.hpp"
#include"commands/LoginCommand.hpp"
#include"commands/WhoAmICommand.hpp"
#include "commands/ICommand.hpp"

CommandRouter::CommandRouter()
    {
        commands["version"] =
        std::make_unique<VersionCommand>();

        commands["help"] =
        std::make_unique<HelpCommand>();

        commands["login"] =
        std::make_unique<LoginCommand>();
        
        commands["whoami"] =
        std::make_unique<WhoAmICommand>();
    };

void CommandRouter::route(const int argc,const std::vector<std::string> &args)
{
    auto it = commands.find(args[0]);
    if (it!=commands.end()){
        it->second->execute(argc,args);
    };
}