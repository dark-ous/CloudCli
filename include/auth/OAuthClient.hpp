#pragma once
#include <string>
#include<iostream>
#include<asio.hpp>
#include <asio/ssl.hpp>
class OAuthClient
{
public:
    
    OAuthClient(
        std::string clientId,
        std::string redirectUri
    );
    
    void exchangeCodeForToken(std::string &verifier,std::string &authCode);
    
    void refreshToken();

private:
    std::string client_id;
    std::string redirect_uri;
};