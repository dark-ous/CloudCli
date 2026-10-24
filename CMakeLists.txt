cmake_minimum_required(VERSION 3.20)

project(CloudCtl VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)


add_executable(cloudctl
    src/main.cpp
    src/auth/authManager.cpp
    
    src/commands/HelpCommand.cpp
    src/commands/PwdCommand.cpp
    src/commands/FindCommand.cpp
    src/commands/UploadFolderCommand.cpp
    src/commands/LoginCommand.cpp
    src/commands/VersionCommand.cpp
    src/commands/ListCommand.cpp
    src/commands/UploadCommand.cpp
    src/commands/WhoAmICommand.cpp
    src/commands/CreateFolderCommand.cpp
    src/commands/DownloadCommand.cpp
    src/commands/RemoveItemCommand.cpp
    src/commands/ShareItemCommand.cpp
    src/commands/GivePermCommand.cpp

    src/cli/commandRouter.cpp
    src/core/Logger.cpp
    src/localserver/localserver.cpp
    
    src/network/HttpClient.cpp
    src/network/driveClient/DriveClient.cpp
    src/auth/PKCE.cpp
    src/auth/OAuthClient.cpp
    
    src/auth/AuthorizationUrlBuilder.cpp
    src/auth/OAuthClient.cpp
    src/auth/TokenFetch.cpp
    src/utils/utils.cpp
)

target_include_directories(cloudctl PRIVATE src)
target_include_directories(cloudctl PRIVATE include)

target_link_libraries(cloudctl PRIVATE Threads::Threads)
target_link_libraries(
    cloudctl
    PRIVATE
    OpenSSL::SSL
    OpenSSL::Crypto
)