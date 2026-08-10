#include "commands/PwdCommand.hpp"
#include "auth/TokenFetch.hpp"
#include "network/driveClient/DriveClient.hpp"
#include "utils/utils.hpp"

#include <nlohmann/json.hpp>

void PwdCommand::execute(const int argc, const std::vector<std::string> &args)
{
    std::string accessToken = TokenFetch::fetchAccessToken();

    DriveClient drive(accessToken);

    drive.pwdUsingID(args[1]);

    // std::cout << drive.getItemInstanceFromID(args[1], "");

    // std::string response = drive.getItemsFromName(query);
    // std::cout << response;
    // nlohmann::json ItemJson = nlohmann::json::parse(response);
    //
    // for (const auto &Item : ItemJson["files"])
    //{
    //    std::string name = Item["name"];
    //    std::string id = Item["id"];
    //    std::string createdAt = Item["createdTime"];
    //
    //    std::string type =
    //        Item["mimeType"] == "application/vnd.google-apps.folder"
    //            ? "DIR"
    //            : "FILE";
    //
    //    std::cout
    //        << std::left
    //        << std::setw(40) << name
    //        << std::setw(10) << id
    //        << std::setw(10) << type
    //        << std::setw(10) << createdAt
    //
    //        << '\n';
    //}
}