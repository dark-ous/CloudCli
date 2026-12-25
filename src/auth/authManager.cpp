#include "auth/authManager.hpp"
#include "auth/PKCE.hpp"
#include "auth/AuthorizationUrlBuilder.hpp"
#include "auth/OAuthClient.hpp"
#include <cstdlib>
#include <stdexcept>

namespace
{
    std::string readEnv(const char *name)
    {
        const char *val = std::getenv(name);
        return val ? std::string(val) : std::string();
    }
}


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
        std::string clientId = readEnv("CLOUDCLI_GOOGLE_CLIENT_ID");
        if (clientId.empty())
        {
            throw std::runtime_error(
                "CLOUDCLI_GOOGLE_CLIENT_ID environment variable is not set"
            );
        }

        std::string clientSecret = readEnv("CLOUDCLI_GOOGLE_CLIENT_SECRET");
        std::string redirectUri = readEnv("CLOUDCLI_REDIRECT_URI");
        if (redirectUri.empty())
        {
            redirectUri = "http://localhost:8080/callback";
        }

        std::string verifier = PKCE::generateVerifier();
        std::string challange = PKCE::generateChallenge(verifier);
        
        std::string state(generateState());
        
        std::string authurl = AuthorizationUrlBuilder::build(clientId,redirectUri,challange,state);
 	    std::cout << authurl << "\n";       

        std::string authCode = LocalServer::start();

        OAuthClient client(clientId, redirectUri, clientSecret);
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
    
    


}
