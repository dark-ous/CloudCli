#include "auth/AuthorizationUrlBuilder.hpp"


std::string AuthorizationUrlBuilder::build(
                    const std::string &clientId,
					const std::string &redirectUri,
					const std::string &challange ,
					const std::string &state
)
{
    std::string url =
        "https://accounts.google.com/o/oauth2/v2/auth"
        "?client_id=" +clientId+
        "&redirect_uri=" + redirectUri+
        "&response_type=code"
        "&scope=https://www.googleapis.com/auth/drive"
        "&code_challenge=" + challange +
        "&code_challenge_method=S256"
        "&state=" + state +
        "&access_type=offline"
        "&prompt=consent";

    return url;
}