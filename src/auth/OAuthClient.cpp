
#include "auth/OAuthClient.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
// '/r' sends the cursor back to the starting of the line 
/*
POST /token HTTP/1.1
Host: oauth2.googleapis.com
Content-Type: application/x-www-form-urlencoded
Content-Length: 123

code=...
&client_id=...
&redirect_uri=...
&grant_type=authorization_code
&code_verifier=...

*/
using asio::ip::tcp;


OAuthClient::OAuthClient(
    std::string clientId,
    std::string redirectUri,
    std::string clientSecret
)
    : client_id(std::move(clientId)),
      redirect_uri(std::move(redirectUri)),
      client_secret(std::move(clientSecret))
{
}





void OAuthClient::exchangeCodeForToken(std::string &verifier,std::string &authCode)
{
    try{
        std::string body =
                "code=" + authCode +
                "&client_id=" + client_id +
                "&redirect_uri=" + redirect_uri +
                "&grant_type=authorization_code" +
                "&code_verifier=" + verifier;
        if (!client_secret.empty())
        {
            body += "&client_secret=" + client_secret;
        }

        std::string request = 
                "POST /token HTTP/1.1\r\n"
                "Host: oauth2.googleapis.com\r\n"
                "Content-Type: application/x-www-form-urlencoded\r\n"
                "Content-Length: "+std::to_string(body.size())+"\r\n"
                "\r\n"+body;


        //std::cout << "\n===== REQUEST =====\n";
        //std::cout << request;
        //std::cout << "\n===================\n";
        
        //std::cout << "\n===== BODY =====\n";
        //std::cout << body;
        //std::cout << "\n================\n";




        asio::io_context io;

        tcp::resolver resolver(io);
        
        auto endpoints = resolver.resolve("oauth2.googleapis.com","443");
        
        asio::ssl::context sslContext(asio::ssl::context::tls_client);
        asio::ssl::stream<tcp::socket> socket(io, sslContext);
        
        asio::connect(               //tries to connect to all the endpoints listed
                                     //in endpoints next_layer ssl - > tcp;
            socket.next_layer(),
            endpoints             
        );

        socket.handshake(asio::ssl::stream_base::client);

        asio::write(socket,asio::buffer(request));

        asio::streambuf response;

        asio::read_until(socket,response,"\r\n\r\n"); 
        /*
        learned something network might send more than the delimiter including the delimiter 
        the analogy is like getting boxes of 15 apples and u want to stop when i get a mango 
        if u get a mango u will have to keep that 14 apples also 

        /r sends the cursor to the start of the line which might create some anomaly
        */
        
        std::istream stream(&response);
        
        std::string line;
        while (std::getline(stream, line))
        {   
            //std::cout << line << '\n';    // not using << '\n' gets a random cli bug
            if (line == "\r")
                break;
        }
        
        std::string chunkSizeHex;
        
        asio::read_until(socket, response, "\r\n");   
        std::getline(stream, chunkSizeHex);
        
        std::size_t chunkSize = std::stoul(chunkSizeHex,nullptr,16);
        
        /*
        we use nullptr bcz we dont care about the char that could not be prased 
        if we used a valid addrs it will send the index of the char that could not be prased to the 
        given addrs
        */
        
        /*
        response size is smaller that means more that has to come 
        which we get to know via chunksize+2 (for trailing char i.e \r\n)
        so the below if cond. is like if the current response size is smaller than the
        left over data then read exactly the bytesNeeded and store them in response 
        */

        if (response.size() < chunkSize+2)
        {
            std::size_t bytesNeeded = chunkSize+2-response.size();

            asio::read(socket,response,asio::transfer_exactly(bytesNeeded));
        }

        std::string json(chunkSize,'\0');
        stream.read(json.data(),chunkSize);
        
        //moves the cursor from /r and /n 
        char cr,lf;
        stream.get(cr); 
        stream.get(lf);

        //std::cout << json;

        nlohmann::json tokenResponse = nlohmann::json::parse(json);
        
        std::string accessToken = tokenResponse["access_token"];
        std::string refreshToken = tokenResponse["refresh_token"];
        int expiresIn = tokenResponse["expires_in"];
        std::string scope = tokenResponse["scope"];
        std::string tokenType = tokenResponse["token_type"];

        std::ofstream file("tokens.json");
        if (!file)
        {
            throw std::runtime_error("Failed to open tokens.json");
        }

        file << tokenResponse.dump(4);
        file.close();
        //std::cout << "Headers received\n";
        //std::cout << "Buffer after headers: "<< response.size() << '\n';




}catch(const std::exception& e)
{
    std::cerr << e.what() << '\n';
}
}