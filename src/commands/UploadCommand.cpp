#include "commands/UploadCommand.hpp"
#include "auth/TokenFetch.hpp"
#include"network/HttpClient.hpp"

void UploadCommand::execute(const int argc,const std::vector<std::string> &args)
{

    
    std::string accessToken = TokenFetch::fetchAccessToken();


    for (size_t i=1 ; i < argc ; i++)
    {
        //std::cout << "File Path :" <<args[i] << '\n';
        std::ifstream file(args[i]);
        
        if (!file.is_open()) {
            std::cerr << "Error opening file!" << std::endl;
        }
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string fileContent=buffer.str();
        //std::cout << fileContent;

        std::string body;

        body += "--BOUNDARY\r\n";
        body += "Content-Type: application/json; charset=UTF-8\r\n";
        body += "\r\n";
        body += "{\"name\":\""+args[i]+"\"}";
        body += "\r\n";

        body += "--BOUNDARY\r\n";
        body += "Content-Type: text/plain\r\n";
        body += "\r\n";

        body += fileContent;

        body += "\r\n";
        body += "--BOUNDARY--\r\n";

        std::string request;

        request+="POST /upload/drive/v3/files?uploadType=multipart HTTP/1.1\r\n";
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
        //std::string response = ;
        client.printResponse();
        //std::cout << client.getBody() << '\n';
        //std::cout << client.chunkedResponse() << '\n';
    }   

};