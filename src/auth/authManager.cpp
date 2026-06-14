#include "auth/authManager.hpp"
#include "auth/PKCE.hpp"
#include "auth/AuthorizationUrlBuilder.hpp"


std::string generateState()
{
    std::array<unsigned char, 16> bytes;

    if (RAND_bytes(
            bytes.data(),
            static_cast<int>(bytes.size())
        ) != 1)
    {
        throw std::runtime_error(
            "Failed to generate state"
        );
    }

    return PKCE::base64UrlEncode(
        bytes.data(),
        bytes.size()
    );
}

namespace authManager
{
    void login()
    {

        std::string verifier = PKCE::generateVerifier();
        std::string challange = PKCE::generateChallenge(verifier);
        
        std::string state(generateState());
        
        std::string authurl = AuthorizationUrlBuilder::build(challange,state);
 	    std::cout << authurl << "\n";       
        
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
