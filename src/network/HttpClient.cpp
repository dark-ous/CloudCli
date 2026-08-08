#include <fstream>
#include "network/HttpClient.hpp"
#include "network/HttpResponse.hpp"
#include"utils/utils.hpp"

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


HttpResponse HttpClient::receive()
{
    
    HttpResponse response;

    asio::streambuf responsebuff;
 
    asio::read_until(socket, responsebuff, "\r\n\r\n");

    std::istream stream(&responsebuff);

    std::string line;
    
    std::getline(stream,line);

    std::stringstream streamLine(line);

    std::string version;

    streamLine >> version;
    streamLine >> response.statusCode;
    
    //std::cout << response.statusCode << "\n";

    while(std::getline(stream,line))
    {
        
        //std::cout << line << "\n";

        int pos = line.find(":");
        
        if(line =="\r" || line.empty())
        {
            break;
        }

        if(pos==std::string::npos)
        {
            continue;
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

        response.headers[key]=value;

    }

    if(response.headers.count("Content-Length"))
    {
        //std::cout << "Content-Length" << "\n";
        
        printResponse(response,
                        stream,
                        responsebuff);
    }
    if(response.headers["Transfer-Encoding"]=="chunked")
    {
        //std::cout << "TransferedEncoding" << "\n";
        
        chunkedResponse(response,
                        stream,
                        responsebuff);
    }

    return response;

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


std::string HttpClient::chunkedResponse(
                            HttpResponse &response,
                            std::istream &stream,
                            asio::streambuf &responsebuff)
{
    if(response.statusCode==204)
    {
        return response.body;
    }


    while(true)
    {
        
        asio::read_until(socket,responsebuff,"\r\n");

        std::string chunkSizeHex;

        std::getline(stream,chunkSizeHex);
        
        if(!chunkSizeHex.empty() && chunkSizeHex.back() == '\n')
        {
            chunkSizeHex.pop_back();
            chunkSizeHex.pop_back();
        }
        
        std::size_t chunkSize = std::stoul(chunkSizeHex,nullptr,16);
        
        //std::cout << chunkSize << "\n";

        while(responsebuff.size() < chunkSize +2)
        {
            asio::read(socket,responsebuff,asio::transfer_at_least(1));
        }

        std::string chunk(chunkSize,'\0');
        stream.read(chunk.data(),chunkSize);

        response.body+=chunk;
        
        char cr,lf;
        stream.get(cr);
        stream.get(lf);

        if (chunkSize==0){
            break;
        }

        
    }
        
    return response.body;
    
   
}      

 

 

std::string HttpClient::printResponse(
                            HttpResponse &response,
                            std::istream &stream,
                            asio::streambuf &responsebuff
)
{   

    //try
    //{
    //    asio::read_until(socket, responsebuff, "\r\n");
    //}
    //catch(std::system_error &e)
    //{
    //    if(!e.code()==1){
    //        std::cout << e.what() <<"\n";
    //    }
    //    
    //}
 
    std::string line;

    std::size_t contentLength=std::stoi(response.headers["Content-Length"]);

    std::size_t alreadyBufferred = responsebuff.size();
    
    if(alreadyBufferred<contentLength)
    {
        asio::read(socket,responsebuff,asio::transfer_exactly(contentLength-alreadyBufferred));
    }

    response.body.assign(
        std::istreambuf_iterator<char>(stream),
        std::istreambuf_iterator<char>()
    );
    
    return response.body;
    
}



std::basic_streambuf<char>* HttpClient::bufferResponse()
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
    
    return stream.rdbuf();
    
}

void HttpClient::disconnect(){
    
};




