#include "commands/GivePermCommand.hpp"

void GivePermCommand::execute(const int argc,const std::vector<std::string> &args)
{
    
    std::string accessToken = TokenFetch::fetchAccessToken();
    
    std::string ItemID=args[1];

    std::string type;
    std::string role;
    std::string email="";

    for(std::size_t i=2 ; i < argc; i++){
        std::string flag=args[i];
   
        if(flag=="--role")
        {
            role=args[i+1];
        }
        
        if(flag=="--type")
        {
            type=args[i+1];
        }
        
        if (type=="user")
        {
            if(flag=="--email")
            {
                email=args[i+1];
            }
            
        }
    }

    std::string body;

    body+="{\n";
    body+="\"type\" : \""+type+"\",\n";
    body+="\"role\" : \""+role+"\"\n";

    if (!email.empty())
    {
        body+=",\"emailAddress\" : \""+email+"\"\n";
    }
    
    body+="}\r\n";
    
    std::string request;
    request+="POST /drive/v3/files/"+ItemID+"/permissions HTTP/1.1\r\n";
    //request+="GET /drive/v3/files/"+ItemID+"?fields=shared HTTP/1.1\r\n";
    request+="Host: www.googleapis.com\r\n";
    request+="Authorization: Bearer "+ accessToken +"\r\n";
    request+="Content-Length:"+std::to_string(body.size())+"\r\n";
    request+="Content-Type: application/json\r\n";
    request+="Connection: close\r\n";
    request+="\r\n";
    request+=body;

    //std::cout << request <<"\n";

    HttpClient client;
    
    client.connect(
            "oauth2.googleapis.com",
            "443"
        );
    
    client.send(request);
    
    std::cout << client.printResponse();
    //std::cout << client.chunkedResponse();

}