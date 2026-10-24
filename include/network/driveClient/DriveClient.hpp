#pragma once
#include <string>
#include "network/HttpClient.hpp"

class DriveClient
{
public:
    DriveClient(const std::string accessToken);
    ~DriveClient() = default;

    std::string createFolder(const std::string &folderName,
                             const std::string &parentID);

    std::string uploadFile(const std::string &folderName,
                           const std::string &parentID);

    std::string pwdUsingID(const std::string &DirectoryID);
    std::string findItems(const std::string &ItemName,const std::string &MimeType);
    std::string getDirectoryItems(const std::string &query);
    std::string getItemsFromName(const std::string &query);
    std::string getItemInstanceFromID(const std::string &ID, const std::string &Flags);

private:
    HttpClient m_client;
    std::string m_accessToken;
    
    std::string getItemName(const std::string &ItemID);
    
    int resumable_Request(
                                            const std::string &RESUMABLEURL,
                                            const std::uintmax_t &CHUNKSIZE,
                                            const std::uintmax_t &chunkStart,
                                            const std::uintmax_t &fileSize,
                                            const std::vector<char> &buffer);

    std::string resumable_URI(const std::string &name,const std::string &type);

    std::string sendRequest(const std::string &method,
                            const std::string &path,
                            const std::string &requestBody,
                            const std::string &requestType);
};