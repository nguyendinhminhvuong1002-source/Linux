#include "Peerconnection.hpp"
#include <unistd.h>
#include <stdlib.h>
#include <sys/socket>

Peerconnection :: Peerconnection(const Nodeinfo &info, int sockfd) : info(info) , sockfd (sockfd){}

int Peerconnection :: getfd() const
{
    return sockfd;
}

 bool Peerconnection :: sent_messeged(const std :: string& msg)
 {
    return send(sockfd, msg.c_str(), msg.size(),0) > 0;
 }



std:: string Peerconnection :: receivedmessed()
{
    char buffer[1024] ={0}; 
    int ret = recv(sockfd, buffer, sizeof(buffer), 0);
    if (ret < 0)
    {
        return "";
    }
    return std::string buffer;
}

void Peerconnection :: closeConnectionsocket()
{
    close(sockfd);
}