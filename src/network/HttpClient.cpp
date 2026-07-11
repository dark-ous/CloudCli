#include "network/HttpClient.hpp"
#include <fstream>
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



/*
this member function is for only chunked response 
for a normal response with content-length this will crash causing a system_error

now u got 2 options 
1) refactor ur code 
2) add a if logic to check if the response has content-length or not ( chunked or not tb precise)
and then proceed accordingly 
 
*/


bool isContentLength(std::string line)
{    
    
    int pos = line.find(":");

    if (pos==-1){
        return false;
    }

    std::string key = line.substr(0,pos);
    std::string value = line.substr(pos+1);
    
    if (key == "Content-Length")
    {

        return true;
    }

    return false;
}

std::string getContentLength(std::string line)
{    

    int pos = line.find(":");

    if (pos==-1){
        return "empty";
    }

    std::string key = line.substr(0,pos);
    std::string value = line.substr(pos+1);
    
    

    if (value.front()==' ')
    {
        value.erase(0,1);
    }
    if (value.back()=='\r')
    {
        value.pop_back();
    }


    if (key == "Content-Length")
    {
        //std::cout <<"["<<value<< "]\n";
    }

    return value;
}

std::string HttpClient::receive_v1()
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

std::string HttpClient::getHeaders()
{   

    asio::streambuf response;

    //std::size_t headerByte=0;

    asio::read_until(socket, response, "\r\n\r\n");
    
    std::istream stream(&response);
    std::string line;

    std::string headers;


    while(std::getline(stream,line))
    {   
        
        headers+=line.substr(0,line.find("\r")) + "\n";
        if (line == "\r")
        {
            break;
        }   
    }
    return headers;
    
}




std::basic_streambuf<char>*HttpClient::receive_v2()
{   

    asio::streambuf response;

    //std::size_t headerByte=0;

    asio::read_until(socket, response, "\r\n\r\n");
    
    std::istream stream(&response);
    std::string line;


    while(std::getline(stream,line))
    {   
        if (line == "\r")
        {
            break;
        }
        
    }

    
    return stream.rdbuf();
    
}

void HttpClient::disconnect(){
    
};




