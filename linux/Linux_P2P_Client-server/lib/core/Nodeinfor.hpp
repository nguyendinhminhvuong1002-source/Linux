#ifndef NODEINFOR_HPP
#define NODEINFOR_HPP

#include <string.h>
#include <iostream>
// using namespace std

class Nodeinfo
{
public:
    std :: string ip;
    int port;

    Nodeinfo(const std :: string& ip = "", int port = 0);
};


#endif