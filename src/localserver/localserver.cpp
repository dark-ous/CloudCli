#include "localserver/localserver.hpp"

using asio::ip::tcp;
using std::string;
void prasehttpRequest(const string &request_line)
{

    std::cout << request_line<<"\n";
    string method;
    string path;
    string version;

    std::cout << path;


};

void read_request(tcp::socket &socket)
{
    asio::streambuf buffer; //rawbytes
    asio::read_until(socket, buffer, "\r\n");

    std::istream request_stream(&buffer);
    string request_line;

    std::getline(request_stream, request_line);
    std::cout << request_line << '\n';
    prasehttpRequest(request_line);
}



void handle_connection(tcp::acceptor &server,tcp::socket &socket){
    std::cout << "Waiting for connection!\n";
    server.accept(socket);
    std::cout << "Client connected!\n";
    read_request(socket);
}


void LocalServer::start(){
    asio::io_context io;
    tcp::acceptor server(io,tcp::endpoint(tcp::v4(),8080));
    tcp::socket socket(io);
    
    std::cout << "Starting Local Server....\n";
    handle_connection(server,socket);
}


