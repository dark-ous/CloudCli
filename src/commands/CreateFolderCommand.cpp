#include "commands/CreateFolderCommand.hpp"
#include "network/HttpClient.hpp"
#include "network/driveClient/DriveClient.hpp"

void CreateFolderCommand::execute(const int argc,const std::vector<std::string> &args)
{

    std::string accessToken = TokenFetch::fetchAccessToken();
    std::string folderName = args[1];
      

    DriveClient drive(accessToken);
  

    std::string folderID = drive.createFolder(folderName,"root");

    std::cout << "Folder Was Created with ID : "<< folderID << "\n";

}