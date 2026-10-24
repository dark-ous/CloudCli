#include "commands/UploadCommand.hpp"
#include "auth/TokenFetch.hpp"
#include "network/driveClient/DriveClient.hpp"


void UploadCommand::execute(const int argc,const std::vector<std::string> &args)
{

    std::string accessToken = TokenFetch::fetchAccessToken();
    std::string fileName = args[1];
      
    DriveClient drive(accessToken);

    std::string folderID = drive.uploadFile(fileName,"root");

};