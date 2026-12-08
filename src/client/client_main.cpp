#include "client.hpp"

#include <csignal>
#include <exception>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::string serverIp = "127.0.0.1";
    int port = 8080;

    if (argc > 1) {
        serverIp = argv[1];
    }

    if (argc > 2) {
        try {
            port = std::stoi(argv[2]);
        } catch (...) {
            std::cerr << "Invalid port number\n";
            return 1;
        }
    }

    if (port < 1 || port > 65535) {
        std::cerr << "Port must be between 1 and 65535\n";
        return 1;
    }

    std::signal(SIGPIPE, SIG_IGN);

    try {
        Client client(serverIp, port);
        client.connectToServer();
    } catch (const std::exception& error) {
        std::cerr << "Client error: "
                  << error.what() << std::endl;
        return 1;
    }

    return 0;
}
