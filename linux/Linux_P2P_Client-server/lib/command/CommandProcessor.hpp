#ifndef COMMANDPROCESSOR_HPP
#define COMMANDPROCESSOR_HPP

#include "NetworkManager.hpp"

struct CommandProcessor
{
    void Processing(const std :: string& command, NetworkManager &net );
};

#endif