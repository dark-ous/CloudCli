#include "commands/ListCommand.hpp"
#include "auth/TokenFetch.hpp"
#include "network/HttpClient.hpp"
#include "utils/utils.hpp"
#include "network/driveClient/DriveClient.hpp"

void ListCommand::execute(const int argc,const std::vector<std::string> &args)
{
    std::string accessToken = TokenFetch::fetchAccessToken();

    std::string FolderID="root"; //to make it dynamic
    
    if(args[1]!="-file" & args[1]!="-folder")
    {
        FolderID=args[1];
    }

    std::string query="'"+FolderID+"'"+" in parents ";
    
    for (int i = 1 ; i<argc ; i++)
    {   

        std::string flag=args[i];
        
        if(flag=="-file")
        {
            query+="and mimeType!='application/vnd.google-apps.folder'";
        }
        if(flag=="-folder")
        {
            query+="and mimeType='application/vnd.google-apps.folder'";
        }
        else{
            query+="and mimeType='application/vnd.google-apps.folder'";
        }

    }

    query=Util::urlEncoder(query);

    DriveClient drive(accessToken);

    std::string response = drive.getDirectoryItems(query);
   
    auto files = nlohmann::json::parse(response);
    
    std::cout
    << std::left
    << std::setw(30) << "Name"
    << std::setw(30) << "Type"
    << std::setw(25) << "id"
    << '\n';
    
    std::cout << std::string(120, '-') << '\n';
    
    for (const auto& file : files["files"])
    {
        std::string name = file["name"];
        std::string id = file["id"];
        
        std::string type =
            file["mimeType"] == "application/vnd.google-apps.folder"
            ? "DIR"
            : "FILE";

        std::cout
            << std::left
            << std::setw(40) << name
            << std::setw(10) << type
            << std::setw(10) << id
            << '\n';

    }

}