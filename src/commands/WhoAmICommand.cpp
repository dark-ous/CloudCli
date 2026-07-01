#include"commands/WhoAmICommand.hpp"
#include"auth/authManager.hpp"
#include <iostream>
#include"network/HttpClient.cpp"
#include <nlohmann/json.hpp>
#include <fstream>

std::string fetchAccessToken()
{
        std::ifstream file("tokens.json");

        nlohmann::json json;
        file >> json;
        std::string accessToken=json["access_token"];
        return accessToken;
}


void WhoAmICommand::execute(const int argc,const std::vector<std::string> &args){
        
        

        HttpClient client;
        
        client.connect(
            "oauth2.googleapis.com",
            "443"
        );

        std::string accessToken=fetchAccessToken();

        std::string request =
                "GET /drive/v3/about?fields=user HTTP/1.1\r\n"
                "Host: www.googleapis.com\r\n"
                "Authorization: Bearer " + accessToken + "\r\n"
                "Connection: close\r\n"
                "\r\n";

        client.send(request);
        
        std::cout <<client.receive();  //json output
}

