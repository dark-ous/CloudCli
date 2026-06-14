
#pragma once 
#include<iostream>
#include<string>

namespace AuthorizationUrlBuilder 
{

	std::string build(const std::string &challange ,
					const std::string &state);



};
