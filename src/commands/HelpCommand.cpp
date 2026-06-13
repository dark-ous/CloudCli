#include "commands/HelpCommand.hpp"
#include <iostream>

void HelpCommand::execute(const int argc,const std::vector<std::string> &args)
{
    
    std::cout << R"(
    CloudCli - Cloud Storage Automation CLI

    Usage:
        cloudctl <command> [options]

    Commands:
        help                    Show this help message
        login                   Authenticate with cloud provider
        logout                  Remove saved credentials

        upload <file>           Upload a file
        download <file>         Download a file

        list                    List files in current directory
        mkdir <name>            Create remote directory
        remove <path>           Delete file or directory

        share <file>            Generate share link

    Examples:
        cloudctl login
        cloudctl upload notes.pdf
        cloudctl download report.pdf
        cloudctl list
        cloudctl share photo.png

    Use:
        cloudctl help

    for more information.

    )" << '\n';
}