#pragma once
#include <string>
#include<iostream>
#include<asio.hpp>
#include <asio/ssl.hpp>


class HttpClient
{
    public:
        
        HttpClient();

        void connect(
                const std::string& host,
                const std::string& port);
       
        void send(const std::string &request);
       
        std::string receive_v1();
        std::basic_streambuf<char>* receive_v2();
        
        std::string getResponse();
      

        void disconnect();

    private:

        asio::io_context io;
    
        asio::ip::tcp::resolver resolver;
    
        asio::ssl::context sslContext;
    
        asio::ssl::stream<asio::ip::tcp::socket> socket;

};

