#include "network/driveClient/DriveClient.hpp"
#include "network/driveClient/DriveClient.hpp"
#include <fstream>
#include <nlohmann/json.hpp>
#include <network/HttpResponse.hpp>
#include "utils/utils.hpp"
#include <filesystem>

namespace fs = std::filesystem;

DriveClient::DriveClient(const std::string accessToken)
    : m_accessToken(accessToken)
{

    m_client.connect(
        "www.googleapis.com",
        "443");
}

std::string DriveClient::sendRequest(const std::string &method,
                                     const std::string &path,
                                     const std::string &requestBody,
                                     const std::string &requestType)
{

    std::string request;

    request += method + " " + path + " " + "HTTP/1.1\r\n";
    request += "Host: www.googleapis.com\r\n";
    request += "Authorization: Bearer " + m_accessToken + "\r\n";
    request += "Connection: keep-alive \r\n";

    // add switch statement later on here for requestType
    if (!requestBody.empty() && requestType == "json")
    {
        request += "Content-Type: application/json\r\n";
        request += "Content-Length:" + std::to_string(requestBody.size()) + "\r\n";
    }

    if (requestType == "file")
    {
        request += "Content-Type: multipart/related; boundary=BOUNDARY\r\n";
        request += "Content-Length:" + std::to_string(requestBody.size()) + "\r\n";
    }

    if (requestType == "text")
    {
        request += "Content-Type: text/plain; boundary=BOUNDARY\r\n";
        request += "Content-Length:" + std::to_string(requestBody.size()) + "\r\n";
    }

    request += "\r\n";

    if (!requestBody.empty())
    {
        request += requestBody;
    }

    m_client.send(request);

    HttpResponse response = m_client.receive();
    //return response.headers["Location"];
     return response.body;
}

int DriveClient::resumable_Request(
                                            const std::string &RESUMABLEURL,
                                            const std::uintmax_t &CHUNKSIZE,
                                            const std::uintmax_t &chunkStart,
                                            const std::uintmax_t &fileSize,
                                            const std::vector<char> &buffer)
{

    std::string request;
  
    std::uintmax_t chunkEnd = chunkStart+CHUNKSIZE-1;

    request += "PUT " + RESUMABLEURL + " HTTP/1.1\r\n";
    
    request += "Host: www.googleapis.com\r\n";
    request += "Authorization: Bearer " + m_accessToken + "\r\n";
    request += "Connection: keep-alive \r\n";

    request += "Content-Length:"+ std::to_string(CHUNKSIZE) + "\r\n";
    request += "Content-Range: bytes " + std::to_string(chunkStart)+"-"+std::to_string(chunkEnd)+"/"+std::to_string(fileSize)+"\r\n";
    
    request+="Content-Type: application/octet-stream \r\n";
    
    request += "\r\n";

    if (!buffer.empty())
    {
        request.append(buffer.data(),buffer.size());
    }
  
    m_client.send(request);

    HttpResponse response = m_client.receive();

    return response.statusCode;

}

std::string DriveClient::getItemName(const std::string &ItemID)
{
    std::string requestBody;
    std::string temp = "/drive/v3/files/" + ItemID + "?fields=name";
    std::string response = sendRequest("GET",
                                       temp,
                                       requestBody,
                                       "json");

    nlohmann::json responseJson = nlohmann::json::parse(response);

    std::string ItemName = responseJson["name"];
    
    if (ItemName == "My Drive")
    {
        return "root";
    }
    return ItemName;
}

std::string pwdPath;

std::string DriveClient::pwdUsingID(const std::string &DirectoryID)
{
    std::string requestBody;

    std::string path = "/drive/v3/files/" + DirectoryID + "?fields=parents";
    std::string response = sendRequest("GET",
                                       path,
                                       requestBody,
                                       "json");

    nlohmann::json responseJson = nlohmann::json::parse(response);

    std::string parentID = responseJson["parents"][0];

    std::string nametemp = getItemName(responseJson["parents"][0]);

    if (nametemp != "root")
    {
        pwdUsingID(parentID);
    };
    pwdPath += nametemp + '/';

    std::cout << '\r' << pwdPath;
    
    return parentID;
};

std::string DriveClient::getDirectoryItems(const std::string &query)
{
    std::string requestBody;

    std::string requestPath = "/drive/v3/files?q=" + query + "&fields=files(id,name,mimeType,size)";
    std::string response = sendRequest("GET",
                                       requestPath,
                                       requestBody,
                                       "json");

    return response;
};

std::string DriveClient::getItemInstanceFromID(const std::string &ID, const std::string &Flags)
{
    std::string requestBody;

    std::string requestPath = "/drive/v3/files/" + ID;
    std::string response = sendRequest("GET",
                                       requestPath,
                                       requestBody,
                                       "json");

    return response;
};

std::string DriveClient::getItemsFromName(const std::string &Name)
{
    std::string requestBody;

    std::string query = "name='" + Name + "'";
    query = Util::urlEncoder(query);

    std::string requestPath = "/drive/v3/files?q=" + query + "&fields=files(id,name,mimeType,createdTime)";
    std::string response = sendRequest("GET",
                                       requestPath,
                                       requestBody,
                                       "json");

    return response;
};

std::string DriveClient::createFolder(const std::string &folderName, const std::string &parentID = "root")
{

    nlohmann::json requestBody = {
        {"name", folderName},
        {"mimeType", "application/vnd.google-apps.folder"},
        {"parents", {parentID}}};

    std::string response = sendRequest("POST",
                                       "/drive/v3/files",
                                       requestBody.dump(),
                                       "json");

    nlohmann::json responseJson = nlohmann::json::parse(response);

    return responseJson["id"];
};

// one week expiration ( resumable link generator)
std::string DriveClient::resumable_URI(const std::string &name, const std::string &type)
{
    nlohmann::json metadata = {
        {"name", name},
        {"mimeType", "text/plain"}};

    std::string path = "/upload/drive/v3/files?uploadType=resumable";
    std::string response = sendRequest("POST",
                                       path,
                                       metadata.dump(),
                                       "text");

    return response;
}

std::string DriveClient::uploadFile(const std::string &filePath, const std::string &parentID = "root")
{

    std::string fileName = fs::path(filePath).filename();


    std::uintmax_t fileSize = static_cast<std::uintmax_t>(fs::file_size(fs::path(filePath)));


    std::uintmax_t UPLOADTHRESHOLD=5242880;

    if (fileSize)
    {

        std::uintmax_t CHUNKSIZE=1024*1024;

        std::ifstream file(filePath,std::ios::binary);
        
        if(!file.is_open())
        {
            std::cerr << "Failed while Opening the File !\n" ;
        }

        std::string RESUMABLEURL = resumable_URI(fileName, "txt");
        
        if(RESUMABLEURL.empty())
        {
            std::cerr << "Invalid resumable URL !\n";
        }
        
        //removes the https://www.google.com from the starting of the url
        std::cout << "Resumable URL Generated !";
        RESUMABLEURL=RESUMABLEURL.substr(26); 
        
        std::uintmax_t chunkStart=0;
        
        int CHUNK=1;
        int TOTALCHUNKS=fileSize/CHUNKSIZE;
        if (typeid(TOTALCHUNKS) == typeid(float)) {
            TOTALCHUNKS=static_cast<int>(TOTALCHUNKS);
            TOTALCHUNKS+=1;
        }
        std::cout << "Upload Started!";
        while(chunkStart < fileSize)
        {   
           
            std::uintmax_t remaining = fileSize - chunkStart;
            std::uintmax_t currentCHUNKSIZE=std::min(CHUNKSIZE,remaining);
         
            //filebuffer
            std::vector<char>buffer(CHUNKSIZE);

            file.read(buffer.data(),CHUNKSIZE);

            if(resumable_Request(RESUMABLEURL,
                                CHUNKSIZE,
                                chunkStart,
                                fileSize,
                                buffer)>400)
            {
                std::cerr << "Uploaded Failed on Chunk " << CHUNK <<"\n";
            };
            
            std::cout <<CHUNK<<"/"<<TOTALCHUNKS <<" Uploaded\n";
            CHUNK++;

            chunkStart+=currentCHUNKSIZE;
        }

    }

    return "File Uploaded Successfully ";
}


std::string DriveClient::findItems(
                                    const std::string &ItemName ,
                                    const std::string &MimeType)
{
  
    std::string query="name='"+ItemName+"'";
        
    //if (MimeType == "folder")
    //{
    //    query+="and mimeType='application/vnd.google-apps.folder'";
    //}
    //if (MimeType == "file")
    //{
    //    query+="and mimeType='application/vnd.google-apps.file'";
    //}
    std::cout << query;
    query=Util::urlEncoder(query);

    std::string path="/drive/v3/files?q="+query;
    
    std::string response = sendRequest("GET",path,"","json");

    std::cout << response << "\n";
    return "anything1";

}