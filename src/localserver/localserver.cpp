#include "localserver/localserver.hpp"

using asio::ip::tcp;
using std::string;
void sendSuccessPage(
    tcp::socket& socket
)
{
    std::string html = R"(
            <!DOCTYPE html>
            <html>
            <head>
                <title>CloudCli</title>
                <style>
                    * {
                        margin: 0;
                        padding: 0;
                        box-sizing: border-box;
                    }

                    body {
                        height: 100vh;
                        display: flex;
                        justify-content: center;
                        align-items: center;
                        background: #0f172a;
                        font-family: Arial, sans-serif;
                        color: white;
                    }

                    .card {
                        background: #1e293b;
                        padding: 2rem;
                        border-radius: 12px;
                        text-align: center;
                        width: 400px;
                        box-shadow: 0 10px 30px rgba(0,0,0,0.3);
                    }

                    h1 {
                        margin-bottom: 1rem;
                    }

                    p {
                        color: #cbd5e1;
                        margin-bottom: 1rem;
                    }

                    .success {
                    color: #56dc42;
                        font-size: 4rem;
                        margin-bottom: 1rem;
                    }
                </style>
            </head>
            <body>
                <div class="card">
                    <div class="success">Success</div>
                    <h1>CloudCli Connected</h1>
                    <p>Google Drive authentication completed successfully.</p>
                    <p>You may now close this tab and return to your terminal.</p>
                </div>
            </body>
            </html>
            )";	

    std::string response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: " +
        std::to_string(html.size()) +
        "\r\n\r\n" +
        html;

    asio::write(
        socket,
        asio::buffer(response)
    );
}

std::string prasehttpRequest(const std::string &request_line)
{   
    std::stringstream ss(request_line);
    
    std::string method;
    std::string path;
    std::string version;

    if (ss >> method >> path >> version) {
   
        std::string authorizationCode;
        
        size_t codeStart=path.find("code=");
        //size_t codeStart = path.find("code=");

        if (codeStart == std::string::npos)
        {
            throw std::runtime_error("Authorization code not found.");
        }

      
        codeStart+=5;
        size_t codeEnd=path.find("&",codeStart);

        authorizationCode=path.substr(codeStart,codeEnd-codeStart);
        //std::cout << authorizationCode<<"\n";

        return authorizationCode;

    } else {
        //std::cout << "Error: Invalid HTTP request line format.\n";
        throw std::runtime_error("Error : Invalid HTTP request line format.\n");
    }

    
}



std::string read_request(tcp::socket &socket)
{
    asio::streambuf buffer;
    asio::read_until(socket, buffer, "\r\n"); //rawbytes
 
    std::istream request_stream(&buffer);
    string request_line;

    std::getline(request_stream, request_line);
    std::cout << request_line << '\n';
    
    
    sendSuccessPage(socket);
    
    return prasehttpRequest(request_line);
}



std::string handle_connection(tcp::acceptor &server,tcp::socket &socket){
    
    std::cout << "Waiting for connection!\n";
    server.accept(socket);
    
    std::cout << "Client connected!\n";
    
    
    return read_request(socket);
}


std::string LocalServer::start(){
    
    asio::io_context io;
    tcp::acceptor server(io,tcp::endpoint(tcp::v4(),8080));
    tcp::socket socket(io);
    
    std::cout << "Starting Local Server....\n";
    
    
    
    return handle_connection(server,socket);;
}


