#include <unordered_map>
#pragma once 
struct HttpResponse
{
    int statusCode=0;

    std::string statuMessage;
    std::unordered_map<std::string,std::string> headers;
    std::string body;

};