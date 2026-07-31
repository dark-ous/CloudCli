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



    /*
    for(std::size_t i = 1; i<argc; i++)
    {
     
        //application/vnd.google-apps.folder
        std::string body;
        std::string FolderName = args[i];

        body += "--BOUNDARY\r\n";
        body += "Content-Type: application/json; charset=UTF-8\r\n";
        
        body += "\r\n";
        body += "{\"name\":\""+FolderName+"\",\"mimeType\": \"application/vnd.google-apps.folder\"}";
        body += "\r\n";
        body += "--BOUNDARY\r\n";
        body += "Content-Type: text/plain\r\n";
        body += "\r\n";
        
        body += "\r\n";
        body += "--BOUNDARY--\r\n";


        std::string request;
        request+="POST /upload/drive/v3/files HTTP/1.1\r\n";
        request+="Host: www.googleapis.com\r\n";
        request+="Authorization: Bearer "+ accessToken +"\r\n";
        request+="Content-Type: multipart/related; boundary=BOUNDARY\r\n";
        request += "Content-Length: " + std::to_string(body.size()) + "\r\n";
        request+="Connection: close\r\n";
        request+="\r\n";
        
        
        request += body;


        HttpClient client;

        client.connect(
                "www.googleapis.com",
                "443"
            );

        client.send(request);
       
        std::cout << "Folder Created" <<"\n";
        
        //std::cout << response;
    }
    */


}