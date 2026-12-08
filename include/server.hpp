#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>

class Server {
private:
    int port;

    void handleClient(int clientSocket, std::string clientAddress);

public:
    explicit Server(int serverPort);
    void start();
};

#endif
