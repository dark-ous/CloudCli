#include "commands/PwdCommand.hpp"
#include "auth/TokenFetch.hpp"
#include "network/driveClient/DriveClient.hpp"
#include <nlohmann/json.hpp>

void PwdCommand::execute(const int argc, const std::vector<std::string> &args)
{
    std::string accessToken = TokenFetch::fetchAccessToken();

    DriveClient drive(accessToken);

    drive.pwdUsingID(args[1]);

}