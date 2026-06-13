#pragma once

class OAuthClient
{
public:
    void exchangeCodeForToken();
    void refreshToken();
};