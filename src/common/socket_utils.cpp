#include "socket_utils.hpp"
#include <unistd.h>

void closeSocket(int socketFd) {
    if (socketFd >= 0) {
        close(socketFd);
    }
}
