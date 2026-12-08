#include "server.hpp"

#include <csignal>
#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    int port = 8080;

    if (argc > 1) {
        try {
            port = std::stoi(argv[1]);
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
        Server server(port);
        server.start();
    } catch (const std::exception& error) {
        std::cerr << "Server error: "
                  << error.what() << std::endl;
        return 1;
    }

    return 0;
}
