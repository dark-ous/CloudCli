#include "network/HttpClient.hpp"

HttpClient::HttpClient()
    : resolver(io),
      sslContext(asio::ssl::context::tls_client),
      socket(io, sslContext)
{}

void HttpClient::connect(const std::string &host , const std::string &port)
{

    auto endpoints = resolver.resolve(host,port);
    asio::connect(
        socket.next_layer(),
        endpoints
    );

    socket.handshake(asio::ssl::stream_base::client);

    
}

void HttpClient::send(const std::string &request)
{
    asio::write(socket,asio::buffer(request));
 
}

std::string HttpClient::receive()
{
    asio::streambuf response;
 
    asio::read_until(socket, response, "\r\n\r\n");
    
    std::istream stream(&response);
    std::string line;
    
    while(std::getline(stream,line))
    {
        //std::cout << line << "\n";
        if (line == "\r")
        {
            break;
        }

    }
    std::string chunkSizeHex;
    asio::read_until(socket,response,"\r\n");
    std::getline(stream,chunkSizeHex);
    std::size_t chunkSize = std::stoul(chunkSizeHex,nullptr,16);
    

    if (response.size() < chunkSize+2)
    {
        std::size_t bytesNeeded = chunkSize+2 - response.size();
        asio::read(socket,response,asio::transfer_exactly(bytesNeeded));
    }

    std::string json(chunkSize,'\0');
    stream.read(json.data(),chunkSize);
    //std::cout << json;

    return json;

}

void HttpClient::disconnect(){
    
};




