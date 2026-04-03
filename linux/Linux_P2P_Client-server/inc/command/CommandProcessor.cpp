#include "CommandProcessor.hpp"

#include <string>


void CommandProcessor :: Processing(const std :: string& command, NetworkManager &net )
{
    std :: stringstream ss; 
    std :: string cmd; 
    ss >> cmd; 

    if(command == "connect")
    {
        std string ip;
        int port; 
        ss >> ip >> port;

        int fd = net.ConnectionToPeer(ip,port); 
        if(fd > 0)
        {
            std:: cout << "Connect to " << ip << ":" << port <<'\n';
        }
        else 
            std :: cout << "Connect failed \n";
    }
}

