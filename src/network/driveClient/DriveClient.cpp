#include "network/driveClient/DriveClient.hpp"
#include "network/driveClient/DriveClient.hpp"
#include <fstream>
#include <nlohmann/json.hpp>


DriveClient::DriveClient(const std::string accessToken)
                :m_accessToken(accessToken)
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

    request+=method+" "+path+" "+"HTTP/1.1\r\n";
    request+="Host: www.googleapis.com\r\n";
    request+="Authorization: Bearer "+ m_accessToken +"\r\n";
    request+="Connection: close \r\n";


    // add switch statement later on here for requestType
    if(!requestBody.empty() && requestType=="json"){
        request+="Content-Type: application/json\r\n";
        request+="Content-Length:"+std::to_string(requestBody.size())+"\r\n";
    }

    if(requestType=="file")
    {
       request+="Content-Type: multipart/related; boundary=BOUNDARY\r\n";
        request+="Content-Length:"+std::to_string(requestBody.size())+"\r\n";         
    }
    
    request+="\r\n";

    if(!requestBody.empty())
    {
        request+=requestBody;
    }

    m_client.send(request);
 

    HttpResponse response = m_client.receive();

    return response.body;

}


std::string DriveClient::createFolder(const std::string &folderName,const std::string &parentID="root")
{

    nlohmann::json requestBody={
        {"name",folderName},
        {"mimeType","application/vnd.google-apps.folder"}
    };
    
    std::string response=sendRequest("POST",
                                    "/drive/v3/files",
                                    requestBody.dump(),
                                    "json");

    nlohmann::json responseJson=nlohmann::json::parse(response);
    
    return responseJson["id"];


}

std::string DriveClient::uploadFile(const std::string &fileName,const std::string &parentID="root")
{

    std::ifstream file(fileName);
        
    if (!file.is_open()) {
        std::cerr << "Error opening file!" << std::endl;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string fileContent=buffer.str();
    std::string requestBody;

    requestBody += "--BOUNDARY\r\n";
    requestBody += "Content-Type: application/json; charset=UTF-8\r\n\r\n";
    
    requestBody += "{\"name\":\""+fileName+"\"}";
    
    requestBody += "\r\n";
    requestBody += "--BOUNDARY\r\n";
    requestBody += "Content-Type: text/plain\r\n";
    requestBody += "\r\n";
    
    requestBody += fileContent;
    
    requestBody += "\r\n";
    requestBody += "--BOUNDARY--\r\n";


    
    std::string response=sendRequest("POST",
                                    "/upload/drive/v3/files?uploadType=multipart",
                                    requestBody,
                                    "file");

    std::cout << response << "\n";

    return "";
        



}









