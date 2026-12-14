#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string>
#include "gpio_control.h" 

int main() {
    // create a socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        std::cerr << "Socket creation failed\n";
        return -1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // bind socket to ip address and port
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        std::cerr << "Bind failed\n";
        return -1;
    }
    if (listen(server_fd, 3) < 0) {
        std::cerr << "Listen failed\n";
        return -1;
    }

    std::cout << "Server (Orange Pi) is listening on port 8080...\n";

    // accept incoming connection from qt(laptop)
    int new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
    if (new_socket < 0) {
        std::cerr << "Accept failed\n";
        return -1;
    }

    std::cout << "Qt Client connected! You can start chatting.\n";

    // led's pin path
    LedControl myLed("/dev/gpiochip4", 12); 

    char buffer[1024] = {0};

    // send and recieve loop (to keep open)
    while (true) {
        memset(buffer, 0, sizeof(buffer)); 
        
        // recieve message
        ssize_t valread = read(new_socket, buffer, 1024);
        
        // if exited qt
        if (valread <= 0) {
            std::cout << "Client disconnected.\n";
            break;
        }

        std::cout << "\nQt says: " << buffer << std::endl;

        // notification when recieve message (led blink)
        myLed.blink(3); 

        // reply when message sent
        std::string reply;
        std::cout << "Enter reply for Qt: ";
        std::getline(std::cin, reply);

        // send the reply
        send(new_socket, reply.c_str(), reply.length(), 0);
    }

    // close program
    close(new_socket);
    close(server_fd);
    return 0;
}
