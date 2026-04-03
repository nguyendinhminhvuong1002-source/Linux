#include "NetworkManager.hpp"

#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>

NetworkManager :: NetworkManager (int port) : port(port) {}

void :: NetworkManager getinit() const
{
    listen_fd = socket(AF_INET, SOCK_STREAM, 0); 

    sockadrr_in addr{}; 
    addr.sin_family = AF_INET; 
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADD_ANY;

    bind(listen_fd, (socaddr*) & addr, sizeof(addr)); 

    pollfd p{};
    p.fd = listen_fd; 
    p.events = POLLIN;

    fds.push_back(p);
}


int NetworkManager :: ConnectionToPeer(const std :: string & ip, int port)
{
    int sock = sock(AF_INET, SOCK_STREAM, 0);

    sockadrr_in addr{}; 
    addr.sin_family = AF_INET; 
    addr.sin_port = htons(port); 
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr); 

    if(connect(sock, (sock*) &addr, sizeof(addr)) == 0)
    {
        pollfd p{}; 
        p.fd = sock;
        p.evnets = POLLIN;
        
        fd.push_back(p); 
        return sock; 
    }
    return -1
}

int NetworkManager :: AcceptConnection()
{
    it fd = accept(listen_fd, NULL,NULL); 

    pollfd p{}; 
    p.fd = fd; 
    p.events = POLLIN; 
    fds.push_back(p); 

    return fd;
}

std :: vector <pollfd>& NetworkManager :: getpol()
{
    return fds;
}

int NetworkManager :: GetListenfd()
{
    return listen_fd;
}

