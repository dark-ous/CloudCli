#include "commands/RemoveItemCommand.hpp"



void RemoveItemCommand::execute(const int argc,const std::vector<std::string> &args)
{
    
    std::string accessToken = TokenFetch::fetchAccessToken();
    std::string ItemID=args[1];

    std::string request;
    
    request+="DELETE /drive/v2/files/"+ItemID+" HTTP/1.1\r\n";
    request+="Host: www.googleapis.com\r\n";
    request+="Authorization: Bearer "+ accessToken +"\r\n";
    request += "Content-Length:0\r\n";
    request+="Connection: close\r\n";
    request+="\r\n";

    HttpClient client;
    
    client.connect(
            "oauth2.googleapis.com",
            "443"
        );
    
    client.send(request);
    
    client.printResponse();
    //std::cout << client.chunkedResponse();
    
}