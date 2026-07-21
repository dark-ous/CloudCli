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

    return value;
    
}


int getResponseCode(std::string &line)
{  
    int responseCode=std::stoi(line.substr(8,4));
    return responseCode;
}

std::string checkResponse(std::string &line)
{

    int singleDigit=getResponseCode(line)/100;
    
    if (singleDigit==2)
    {
        std::string msg= line.substr(12,line.size()-12);
        return "Your Request was Success : " + msg;
        //return "";
    }

    if (singleDigit==4)
    {
        std::string msg= line.substr(12,line.size()-12);
        return "Your Request Failed :" + msg + '\n';
    }

    if (singleDigit==5)
    {
        std::string msg= line.substr(12,line.size()-12);
        return "Server Failed :" + msg + '\n';
    }

    return "Invalid Response";
}


std::string HttpClient::chunkedResponse()
{
    asio::streambuf response;
 
    asio::read_until(socket, response, "\r\n\r\n");

    std::istream stream(&response);

    std::string line;
    
    int temp=0;
    while(std::getline(stream,line))
    {

        if (temp==0)
        {
            std::cout << checkResponse(line) << "\n";
            temp++;
        }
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

std::string HttpClient::printResponse()
{   
    asio::streambuf response;

    asio::read_until(socket, response, "\r\n\r\n");

    std::istream stream(&response);

    //std::cout << response.size();  
    
    std::string line;

    std::size_t contentLength=0;

    int temp=0;
    while(std::getline(stream,line))
    {    
        if (temp==0)
        {
            std::cout << checkResponse(line);
            temp++;
        }
        //std::cout << line <<"\n";
        //response_parsed+=line.substr(0,line.find("\r")) + "\n";
        if(isContentLength(line))
        {
            contentLength = std::stoi(getContentLength(line));
            //std::cout << (contentLength)<<"\n";
        }
        if (line == "\r")
        {
            break;
        }
    }
    
    std::size_t alreadyBufferred = response.size();
    
    std::string response_parsed; 
    
    if(alreadyBufferred<contentLength)
    {
        asio::read(socket,response,asio::transfer_exactly(contentLength-alreadyBufferred));
        std::istream streamv(&response);
        std::string linev;
        while(std::getline(streamv,linev))
        {
            response_parsed+= linev + "\n";
        };
    }

    std::cout << response_parsed<<'\n';

    return response_parsed;
    
}



std::basic_streambuf<char>* HttpClient::bufferResponse()
{   
    asio::streambuf response;

    asio::read_until(socket, response, "\r\n\r\n");
    
    std::istream stream(&response);
    std::string line;

    while(std::getline(stream,line))
    {   
        std::cout << line << "\n";
        if (line == "\r")
        {
            break;
        }
    }
    
    return stream.rdbuf();
    
}

void HttpClient::disconnect(){
    
};




