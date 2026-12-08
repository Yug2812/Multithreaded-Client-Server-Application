#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>

class Client {
private:
    std::string serverIp;
    int port;

public:
    Client(const std::string& ip, int serverPort);
    void connectToServer();
};

#endif
