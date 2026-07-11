#include "commands/ListCommand.hpp"
#include "auth/TokenFetch.hpp"
#include "network/HttpClient.hpp"

void ListCommand::execute(const int argc,const std::vector<std::string> &args)
{
    std::string accessToken = TokenFetch::fetchAccessToken();

    
    std::string request =
                "GET /drive/v3/files?q='root'+in+parents&fields=files(id,name,mimeType,size) HTTP/1.1\r\n"
                "Host: www.googleapis.com\r\n"
                "Authorization: Bearer " + accessToken + "\r\n"
                "Connection: close\r\n"
                "\r\n";

    HttpClient client;
    client.connect(
            "oauth2.googleapis.com",
            "443"
        );

    client.send(request);
    
    //std::cout << client.receive_v1();
    std::string response = client.receive_v1();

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