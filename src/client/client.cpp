#include "client.hpp"
#include "socket_utils.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include <iostream>
#include <stdexcept>
#include <string>
#include <cstring>

Client::Client(const std::string& ip, int serverPort)
    : serverIp(ip), port(serverPort) {}

void Client::connectToServer() {
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket < 0) {
        throw std::runtime_error("Unable to create client socket");
    }

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);

    if (inet_pton(
        AF_INET,
        serverIp.c_str(),
        &serverAddress.sin_addr
    ) <= 0) {
        closeSocket(clientSocket);
        throw std::runtime_error("Invalid server IP address");
    }

    if (connect(
        clientSocket,
        reinterpret_cast<sockaddr*>(&serverAddress),
        sizeof(serverAddress)
    ) < 0) {
        closeSocket(clientSocket);
        throw std::runtime_error("Unable to connect to server");
    }

    std::cout << "Connected to server "
              << serverIp << ":" << port << std::endl;

    std::cout << "Enter messages. Type /quit to disconnect."
              << std::endl;

    std::string message;

    while (std::getline(std::cin, message)) {
        if (message == "/quit") {
            break;
        }

        message += '\n';

        size_t totalSent = 0;

        while (totalSent < message.size()) {
            ssize_t bytesSent = send(
                clientSocket,
                message.data() + totalSent,
                message.size() - totalSent,
                0
            );

            if (bytesSent <= 0) {
                std::cerr << "Message send failed\n";
                closeSocket(clientSocket);
                return;
            }

            totalSent += static_cast<size_t>(bytesSent);
        }

        std::string response;
        char buffer[1024];

        while (response.find('\n') == std::string::npos) {
            ssize_t bytesReceived = recv(
                clientSocket, buffer, sizeof(buffer), 0
            );

            if (bytesReceived <= 0) {
                std::cerr << "Server disconnected\n";
                closeSocket(clientSocket);
                return;
            }

            response.append(buffer, bytesReceived);
        }

        std::cout << response << std::flush;
    }

    closeSocket(clientSocket);
    std::cout << "Disconnected from server." << std::endl;
}
