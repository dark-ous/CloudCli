#pragma once
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include "commands/ICommand.hpp"


class CommandRouter
{
    private:
        std::unordered_map<
        std::string,
        std::unique_ptr<ICommand>
    > commands;
    
    public:
        CommandRouter();
        void route(const int argc ,const std::vector<std::string> &args);


};