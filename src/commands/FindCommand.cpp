#include "commands/FindCommand.hpp"
#include "auth/TokenFetch.hpp"
#include"network/HttpClient.hpp"
#include "network/driveClient/DriveClient.hpp"


void FindCommand::execute(const int argc,const std::vector<std::string> &args)
{

    std::string ItemName = args[1];
    std::string ItemType = args[2];

    std::string accessToken = TokenFetch::fetchAccessToken();
    DriveClient drive(accessToken);

    drive.findItems(ItemName,ItemType);




}