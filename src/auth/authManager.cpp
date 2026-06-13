#include "auth/authManager.hpp"

namespace authManager
{
    void login()
    {

        LocalServer server;        
        server.start();
        
        
        //std::cout << "Google Drive login not implemented yet.\n";
        
    };



    void logout()
    {
        std::cout << "Logged out.\n";
    }

    bool isLoggedIn()
    {
        return false;
    }
    
    void whoami(){
        std::cout<<"idk\n";
    }
    
    void PKCE(){
        std::cout << "PKCE skeleton\n";
    }
    
    void OAuthClient(){
    	std::cout  << "0auth\n";
    }

    void TokenStorage(){
    	std::cout << "token storage\n";
    }

}
