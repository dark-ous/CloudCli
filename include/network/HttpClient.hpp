#pragma once
#include <string>
#include<iostream>
#include<asio.hpp>
#include <asio/ssl.hpp>
#include "auth/TokenFetch.hpp"

class HttpClient
{
    public:
        
        HttpClient();

        void connect(
                const std::string& host,
                const std::string& port);
       
        void send(const std::string &request);
       
        std::string chunkedResponse();
        
        std::basic_streambuf<char>* bufferResponse();
        
        std::string printResponse();
        
        std::string urlEncorder(const std::string &url);
      
        void disconnect();

    private:

        asio::io_context io;
    
        asio::ip::tcp::resolver resolver;
    
        asio::ssl::context sslContext;
    
        asio::ssl::stream<asio::ip::tcp::socket> socket;

};

