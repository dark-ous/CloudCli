#include "auth/authManager.hpp"
#include "auth/PKCE.hpp"
#include "auth/AuthorizationUrlBuilder.hpp"
#include "auth/OAuthClient.hpp"

std::string clientId="REDACTED_GOOGLE_CLIENT_ID";
std::string redirectUri="http://localhost:8080/callback";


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
        
        std::string authurl = AuthorizationUrlBuilder::build(clientId,redirectUri,challange,state);
 	    std::cout << authurl << "\n";       

        std::string authCode = LocalServer::start();

        OAuthClient client(clientId,redirectUri);
        client.exchangeCodeForToken(verifier,authCode);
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


}
