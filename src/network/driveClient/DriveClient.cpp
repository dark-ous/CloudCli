#include "network/driveClient/DriveClient.hpp"
#include "network/driveClient/DriveClient.hpp"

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
                                const std::string &jsonBody)
{


    std::string request;

    request+=method+" "+path+" "+"HTTP/1.1\r\n";
    request+="Host: www.googleapis.com\r\n";
    request+="Authorization: Bearer "+ m_accessToken +"\r\n";
    request+="Connection: close \r\n";



    if(!jsonBody.empty()){
        request+="Content-Type: application/json\r\n";
        request+="Content-Length:"+std::to_string(jsonBody.size())+"\r\n";
      
    }
    request+="\r\n";
    if(!jsonBody.empty())
    {
        request+=jsonBody;
    }

    m_client.send(request);
 

    HttpResponse response = m_client.receive();

    return response.body;

}


std::string DriveClient::createFolder(const std::string &folderName,const std::string &parentID="root")
{

    std::cout << "checkcf\n";

    

    nlohmann::json jsonBody={
        {"name",folderName},
        {"mimeType","application/vnd.google-apps.folder"}
    };
    
    std::string response=sendRequest("POST","/drive/v3/files",jsonBody.dump());
    std::cout << response << "\n";

    /*
    if(response.find("id")!=std::string::npos)
    {
        int pos = response.find("id");
        
    }
    */

    return "";


}



