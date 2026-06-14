#include "auth/authManager.hpp"
#include "auth/PKCE.hpp"
#include "auth/AuthorizationUrlBuilder.hpp"

namespace authManager
{
    void login()
    {

        std::string verifier = PKCE::generateVerifier();
        std::string challange = PKCE::generateChallenge(verifier);
               
        //std::cout << "verifier" << verifier<<'\n';
        //std::cout << "challanger" << challange<<'\n';
        
        std::string state("dwadaw");
        
        std::string authurl = AuthorizationUrlBuilder::build(challange,state);
        std::cout << authurl<<"\n";
        
        LocalServer::start();
        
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
