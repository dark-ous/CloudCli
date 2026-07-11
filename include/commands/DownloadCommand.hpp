//#include<iostream>
//#include<network/HttpClient.hpp>
#include<commands/ICommand.hpp>


class DownloadCommand:public ICommand

{
    public:
        void execute(const int argc,const std::vector<std::string> &args);


};