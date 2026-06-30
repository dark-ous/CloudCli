
#pragma once 
#include<iostream>
#include<string>

namespace AuthorizationUrlBuilder 
{

	std::string build(
					const std::string &clientId,
					const std::string &redirectUri,
					const std::string &challange ,
					const std::string &state);



};
