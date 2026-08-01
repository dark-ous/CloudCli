#include "commands/UploadFolderCommand.hpp"
#include "network/HttpClient.hpp"
#include "network/driveClient/DriveClient.hpp"

#include <filesystem>

namespace fs = std::filesystem;


void iteratorforFolder(auto &Folder,std::string &parentID,DriveClient &drive)
{

for( auto const &dir_entry : fs::directory_iterator{Folder})
    {
        std::cout << "checks" << "\n";
        
        
        
        std::cout <<  dir_entry.path() << "\n";
        
        if (fs::is_directory(dir_entry.path()))
        {   std::cout << "checks" << "\n";
            std::string folderID = drive.createFolder(fs::path(dir_entry.path()).filename(),parentID);
            std::cout << "checks" << "\n";
            std::cout << "Folder Created " <<fs::path(dir_entry.path()).filename() << "\n";
            std::cout << "Folder Was Created with ID : "<< folderID << "\n";
            std::cout << "checks" << "\n";
            iteratorforFolder(dir_entry.path(),folderID,drive);
            
        }else{
            drive.uploadFile(dir_entry.path(),parentID);
        }

    }

}




void UploadFolderCommand::execute(const int argc,const std::vector<std::string> &args)
{

    const fs::path Folder(args[1]);

  
    std::string accessToken = TokenFetch::fetchAccessToken();
    //std::string folderName = args[1];  
    
    DriveClient drive(accessToken);
  
    std::string folderID = drive.createFolder(Folder.filename(),"root");
    
    std::cout << "Folder Was Created with ID : "<< folderID << "\n";
    iteratorforFolder(Folder,folderID,drive);

 


}