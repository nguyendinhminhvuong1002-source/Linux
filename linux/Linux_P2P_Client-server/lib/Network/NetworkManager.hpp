#ifndef NETWORKMANAGER_HPP
#define NETWORKMANAGER_HPP

#include <vector>
#include <poll.h>
#include <string>


class NetworkManager 
{
    private:
    std :: vector <pollfd> fds;
    int listen_fd;
    int port;

    public:
    NetworkManager (int port);
    void getinit() const; 
    
    int ConnectionToPeer(const std :: string & ip, int port);
    int AcceptConnection();

    std:: vector <pollfd>& getpol();
    void GetListenfd();

};









#endif