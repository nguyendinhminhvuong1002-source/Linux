#ifndef PEERCONNECTION_HPP
#define PEERCONNECTION_HPP

#include "Nodeinfor.hpp"
#include <string>
#include <iostream>

/**
 * @brief clss you to show socket info inculde id, port, sent and received messed
 * 
 */
class Peerconnection
{
    private:
    int sockfd;
    Nodeinfo info;
    public:
    Peerconnection(const Nodeinfo &info, int sockfd);

    int getfd() const;

    bool sent_messeged(const std :: string& msg);

    std :: string receivedmessed();

    void closeConnectionsocket();
};


#endif
