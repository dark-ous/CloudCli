#pragma once
#include<iostream>
#include<string>
#include<fstream>
#include<nlohmann/json.hpp>
#include"network/HttpClient.hpp"
#include"ICommand.hpp"

class UploadFolderCommand: public ICommand
{
    public:
        void execute(const int argc,const std::vector<std::string> &args);

        
};