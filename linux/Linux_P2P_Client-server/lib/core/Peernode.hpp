#ifndef PEERNODE_HPP
#define PEERNODE_HPP

#include "CommandProcessor.hpp"
#include "NetworkManager.hpp"
#include "Peerconnection.hpp"
#include "Nodeinfor.hpp"
#include <vector>
#include <unistd.h>
class Peernode 
{
    private:
        NetworkManager network;
        CommandProcessor cmdProcessor;
        std :: vector <Peerconnection> connection;

    void handlestdin();
    void handleNewConnection();
    void handlePeerMessage(int fd);

    public:
        Peernode(int port);

        void startlistening(); 
        void run(); 

        void establishConnection(const std :: string & ip, int port);
        void shutdown();

};

#endif