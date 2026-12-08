#include "server.hpp"
#include "socket_utils.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <cerrno>

Server::Server(int serverPort) : port(serverPort) {}

void Server::handleClient(
    int clientSocket,
    std::string clientAddress
) {
    std::cout << "[CONNECTED] " << clientAddress << std::endl;

    char buffer[1024];

    while (true) {
        ssize_t bytesReceived = recv(
            clientSocket, buffer, sizeof(buffer), 0
        );

        if (bytesReceived <= 0) {
            break;
        }

        std::string message(buffer, bytesReceived);

        std::cout << "[" << clientAddress << "] "
                  << message << std::flush;

        std::string response = "Server received: " + message;

        size_t totalSent = 0;

        while (totalSent < response.size()) {
            ssize_t bytesSent = send(
                clientSocket,
                response.data() + totalSent,
                response.size() - totalSent,
                0
            );

            if (bytesSent <= 0) {
                closeSocket(clientSocket);
                std::cout << "[DISCONNECTED] "
                          << clientAddress << std::endl;
                return;
            }

            totalSent += static_cast<size_t>(bytesSent);
        }
    }

    closeSocket(clientSocket);

    std::cout << "[DISCONNECTED] "
              << clientAddress << std::endl;
}

void Server::start() {
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0) {
        throw std::runtime_error("Unable to create server socket");
    }

    int reuse = 1;

    setsockopt(
        serverSocket,
        SOL_SOCKET,
        SO_REUSEADDR,
        &reuse,
        sizeof(reuse)
    );

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(port);

    if (bind(
        serverSocket,
        reinterpret_cast<sockaddr*>(&serverAddress),
        sizeof(serverAddress)
    ) < 0) {
        closeSocket(serverSocket);
        throw std::runtime_error("Unable to bind server socket");
    }

    if (listen(serverSocket, 10) < 0) {
        closeSocket(serverSocket);
        throw std::runtime_error("Unable to listen on server socket");
    }

    std::cout << "Server listening on port "
              << port << std::endl;

    while (true) {
        sockaddr_in clientAddress{};
        socklen_t addressLength = sizeof(clientAddress);

        int clientSocket = accept(
            serverSocket,
            reinterpret_cast<sockaddr*>(&clientAddress),
            &addressLength
        );

        if (clientSocket < 0) {
            if (errno == EINTR) {
                continue;
            }

            std::cerr << "Client connection failed\n";
            continue;
        }

        char addressBuffer[INET_ADDRSTRLEN] = {};

        inet_ntop(
            AF_INET,
            &clientAddress.sin_addr,
            addressBuffer,
            sizeof(addressBuffer)
        );

        std::string address =
            std::string(addressBuffer) + ":" +
            std::to_string(ntohs(clientAddress.sin_port));

        std::thread(
            &Server::handleClient,
            this,
            clientSocket,
            address
        ).detach();
    }
}
