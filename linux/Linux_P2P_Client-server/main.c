#include "Peernode.hpp"

int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        std ::cout << "Usage: ./chat <port> \n";
        return 0;
    }
    int port = atoi(argv[1]);

    Peernode node(port);

    node.startlistening();
    node.run();

    return 0;
}
