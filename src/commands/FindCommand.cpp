#include "commands/FindCommand.hpp"
#include "auth/TokenFetch.hpp"
#include"network/HttpClient.hpp"
#include "network/driveClient/DriveClient.hpp"


void FindCommand::execute(const int argc,const std::vector<std::string> &args)
{
    if (argc < 3 )
    {
        std::cerr << "Too Less Arguments..." <<"\n";
        throw;
    }
    
    std::string ItemName="";
    
    if (argc == 4)
    {
        std::string ItemName = args[2];
    }    
 
    std::string ItemType = args[1];

    std::string accessToken = TokenFetch::fetchAccessToken();
 
    DriveClient drive(accessToken);

    std::cout << drive.findItems(ItemType,ItemName);

}