#include <commands/DownloadCommand.hpp>
#include <fstream>
#include<nlohmann/json.hpp>

std::string getRequest(std::string fileId,std::string accessToken)
{    
    std::string request;

    request+="GET /drive/v3/files/"+fileId+"?alt=media HTTP/1.1\r\n";
    request+="Host: www.googleapis.com\r\n";
    request+="Authorization: Bearer "+ accessToken +"\r\n";
    request+="Content-Length: 0 \r\n";
    request+="Accept: application/json \r\n";
    request+="Connection: close \r\n";
    request+="\r\n";

    return request;
}


std::string getName(std::string fileId,std::string accessToken)
{
    std::string request;
    //GET https://www.googleapis.com/drive/v3/files/FILE_ID?fields=id,name,mimeType,thumbnailLink
    request+="GET /drive/v3/files/"+fileId+"?fields=name HTTP/1.1\r\n";
    request+="Host: www.googleapis.com\r\n";
    request+="Authorization: Bearer "+ accessToken +"\r\n";
    request+="Content-Length: 0 \r\n";
    request+="Accept: application/json \r\n";
    request+="Connection: close \r\n";
    request+="\r\n";

    return request;

}

void DownloadCommand::execute(const int argc,const std::vector<std::string> &args)
{

    std::string accessToken = TokenFetch::fetchAccessToken();
    
    HttpClient client;
    //https://www.googleapis.comhttps:/drive/v3/files/1S-8g067ckbeq4vGen48vw2ic2oPV0PZM?alt=media&source=downloadUrl
    
    client.connect(
        "www.googleapis.com",
       "443");

    for(int i = 1; i < argc ;i++){

        std::string dataRequest= getRequest(args[i],accessToken);
        std::string nameRequest= getName(args[i],accessToken);
        
        client.send(nameRequest);
        HttpResponse response = client.receive();
        std::string nameResponse = response.body;


        auto nameJson = nlohmann::json::parse(nameResponse);
        std::string name = nameJson["name"];
        std::cout << name;
        
        client.send(dataRequest);

        std::ofstream output(name,std::ios::binary);        
        output << client.bufferResponse();
        //std::cout << client.receive();
        
    }

    //for(const auto& file : args )
    //{   
    //    std::cout << file ;
    //    //getRequest(i)
    //}

    
//
    
    


}