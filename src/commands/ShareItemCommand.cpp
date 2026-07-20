#include "commands/ShareItemCommand.hpp"

void ShareItemCommand::execute(const int argc,const std::vector<std::string> &args)
{
    
    std::string accessToken = TokenFetch::fetchAccessToken();
    std::string ItemID=args[1];

    std::string request;

    //request+="POST /drive/v3/files/"+ItemID+"/permissions HTTP/1.1\r\n";
    request+="GET /drive/v3/files/"+ItemID+"?fields=shared,webViewLink HTTP/1.1\r\n";
    request+="Host: www.googleapis.com\r\n";
    request+="Authorization: Bearer "+ accessToken +"\r\n";
    request+="Content-Length: 0 \r\n";
    request+="Content-Type: application/json\r\n";
    request+="Connection: close\r\n";
    request+="\r\n";

    HttpClient client;
    
    client.connect(
            "oauth2.googleapis.com",
            "443"
        );
    
    client.send(request);
    
    std::string response = client.chunkedResponse();
    
    std::cout << response << "\n";
    
    /* 
    refine the below logic to check if this item 
    is shared or not if not prompt the user and if yes 
    dont ig idk maybe show the list of users this is shared with
    maybe owners let see 
    */



    //int pos = response.find(":");

    //std::string shared = response.substr(3,pos);
    //std::string valid = response.substr(pos+1);
    
    //std::cout << shared,valid;

    //if (valid=="true")
    //{
    //    std::cout << "The above link can be used to share with the users";
    //}
    //if (valid=="false")
    //{
    //    std::cout << "Mention Item is not shared with anyone \n"
    //                "User ./cloudctl perm to give access to anyone or a specific user." << "\n";
    //}

    
}