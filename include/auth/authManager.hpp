#pragma once
#include<string>
#include <iostream>
#include "localserver/localserver.hpp"

namespace authManager
{
    void login();
    void logout();
    
    bool isLoggedIn();
    void whoami();
    
    void PKCE();
    void OAuthClient();
    void TokenStorage();
}