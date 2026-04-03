#include "Peernode.hpp"

#include <unistd.h>
#include <iostream>
#include <cstring>


Peernode :: Peernode(int port) : network(port) {}


void Peernode :: startlistening()
{
    network.getinit(); 

    pollfd stdin_fd{};
    stdin_fd.fd = STDIN_FILENO;
    stdin_fd.events = POLLIN;

    network.getpol().push_back(stdin_fd);
}

void Peernode :: handlestdin()
{
    char buffer[1024] = {0};
    read(STDIN_FILENO, buffer, sizeof(buffer));

    std:: string cmd(buffer);
    cmdProcessor.Processing(cmd,network);
}

void Peernode:: handleNewConnection()
{
    int fd = network.AcceptConnection();
    connection.emplace_back(fd,Nodeinfo());

    std :: cout << "New connection \n";
}

void Peernode :: handlePeerMessage(int fd)
{
    for(auto& conn : connection)
    {
        if(conn.getfd() == fd)
        {
            std :: string msg = conn.receivedmessed();
            if(msg.empty())
            {
                conn.closeConnectionsocket();
            }
            else 
            {
                std :: cout << "Peer: " << msg;
            }
        }
    }
}

void Peernode :: run()
{
    while(true)
    {
        poll(network.getpol().data(),network.getpol().size(), -1);
        
        for(auto& p : network.getpol())
        {
            if(!p.revents & POLLIN) continue;

            if (p.fd == network.GetListenfd())
            {
                handlestdin();
            }
            else if (p.fd == network.GetListenfd())
            {
                handleNewConnection();
            }
            else 
            handlePeerMessage(p.fd);
        }
    }
}


void :: Peernode :: establishConnection(const std :: string& ip, int port)
{
    int fd = network.ConnectionToPeer(ip,port);

    if(fd > 0)
    {
        connection.emplace_back(fd, Nodeinfo(ip,port));
    }
}

void Peernode :: shutdown()
{
    for(auto& conn : connection)
    {
        conn.closeConnectionsocket();
    }

}