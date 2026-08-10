#include "network/driveClient/DriveClient.hpp"
#include "network/driveClient/DriveClient.hpp"
#include <fstream>
#include <nlohmann/json.hpp>
#include <network/HttpResponse.hpp>
#include "utils/utils.hpp"
#include <filesystem>

namespace fs = std::filesystem;

DriveClient::DriveClient(const std::string accessToken)
    : m_accessToken(accessToken)
{

    m_client.connect(
        "www.googleapis.com",
        "443");
}

std::string DriveClient::sendRequest(const std::string &method,
                                     const std::string &path,
                                     const std::string &requestBody,
                                     const std::string &requestType)
{

    std::string request;

    request += method + " " + path + " " + "HTTP/1.1\r\n";
    request += "Host: www.googleapis.com\r\n";
    request += "Authorization: Bearer " + m_accessToken + "\r\n";
    request += "Connection: keep-alive \r\n";

    // add switch statement later on here for requestType
    if (!requestBody.empty() && requestType == "json")
    {
        request += "Content-Type: application/json\r\n";
        request += "Content-Length:" + std::to_string(requestBody.size()) + "\r\n";
    }

    if (requestType == "file")
    {
        request += "Content-Type: multipart/related; boundary=BOUNDARY\r\n";
        request += "Content-Length:" + std::to_string(requestBody.size()) + "\r\n";
    }

    request += "\r\n";

    if (!requestBody.empty())
    {
        request += requestBody;
    }

    m_client.send(request);

    HttpResponse response = m_client.receive();

    return response.body;
}

std::string DriveClient::getItemName(const std::string &ItemID)
{
    std::string requestBody;
    std::string temp = "/drive/v3/files/" + ItemID + "?fields=name";
    std::string response = sendRequest("GET",
                                       temp,
                                       requestBody,
                                       "json");

    nlohmann::json responseJson = nlohmann::json::parse(response);

    std::string ItemName = responseJson["name"];
    if (ItemName == "My Drive")
    {
        return "root";
    }
    return ItemName;
}

std::string pwdPath;
std::string DriveClient::pwdUsingID(const std::string &DirectoryID)
{
    std::string requestBody;

    std::string temp = "/drive/v3/files/" + DirectoryID + "?fields=parents";
    std::string response = sendRequest("GET",
                                       temp,
                                       requestBody,
                                       "json");

    nlohmann::json responseJson = nlohmann::json::parse(response);

    std::string parentID = responseJson["parents"][0];

    std::string nametemp = getItemName(responseJson["parents"][0]);

    if (nametemp != "root")
    {
        pwdUsingID(parentID);
    };
    pwdPath += nametemp + '/';

    std::cout << '\r' << pwdPath;
    return parentID;
};

std::string DriveClient::getDirectoryItems(const std::string &query)
{
    std::string requestBody;

    std::string requestPath = "/drive/v3/files?q=" + query + "&fields=files(id,name,mimeType,size)";
    std::string response = sendRequest("GET",
                                       requestPath,
                                       requestBody,
                                       "json");

    return response;
};

std::string DriveClient::getItemInstanceFromID(const std::string &ID, const std::string &Flags)
{
    std::string requestBody;

    std::string requestPath = "/drive/v3/files/" + ID;
    std::string response = sendRequest("GET",
                                       requestPath,
                                       requestBody,
                                       "json");

    return response;
};

std::string DriveClient::getItemsFromName(const std::string &Name)
{
    std::string requestBody;

    std::string query = "name='" + Name + "'";
    query = Util::urlEncoder(query);

    std::string requestPath = "/drive/v3/files?q=" + query + "&fields=files(id,name,mimeType,createdTime)";
    std::string response = sendRequest("GET",
                                       requestPath,
                                       requestBody,
                                       "json");

    return response;
};

std::string DriveClient::createFolder(const std::string &folderName, const std::string &parentID = "root")
{

    nlohmann::json requestBody = {
        {"name", folderName},
        {"mimeType", "application/vnd.google-apps.folder"},
        {"parents", {parentID}}};

    std::string response = sendRequest("POST",
                                       "/drive/v3/files",
                                       requestBody.dump(),
                                       "json");

    nlohmann::json responseJson = nlohmann::json::parse(response);

    return responseJson["id"];
};

std::string DriveClient::uploadFile(const std::string &filePath, const std::string &parentID = "root")
{

    std::ifstream file(filePath);

    std::string fileName = fs::path(filePath).filename();

    if (!file.is_open())
    {
        std::cerr << "Error opening file!" << std::endl;
        return "";
    }
    std::cout << "file opened" << fileName << "\n";
    std::cout << "check1"
                 "\n";

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::cout << "check2"
                 "\n";
    std::string fileContent = buffer.str();
    std::cout << "check3"
                 "\n";
    std::string requestBody;

    requestBody += "--BOUNDARY\r\n";
    requestBody += "Content-Type: application/json; charset=UTF-8\r\n\r\n";

    requestBody += "{\"name\":\"" + fileName + "\",";
    requestBody += "\"parents\":[\"" + parentID + "\"]}";

    requestBody += "\r\n";
    requestBody += "--BOUNDARY\r\n";
    requestBody += "Content-Type: text/plain\r\n";
    requestBody += "\r\n";

    requestBody += fileContent;

    requestBody += "\r\n";
    requestBody += "--BOUNDARY--\r\n";

    std::cout << "check4"
                 "\n";

    std::string responseBody = sendRequest("POST",
                                           "/upload/drive/v3/files?uploadType=multipart",
                                           requestBody,
                                           "file");

    std::cout << "check5"
                 "\n";

    std::cout << responseBody << "\n";

    return "";
}
