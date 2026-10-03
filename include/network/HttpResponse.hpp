#include <unordered_map>
#pragma once 
struct HttpResponse
{
    int statusCode=0;

    std::string statusMessage;
    std::unordered_map<std::string,std::string> headers;
    std::string body;

};