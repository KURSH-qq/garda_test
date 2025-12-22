#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>

int main() {
    int port = 8080;
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);
    
    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 3);
    
    std::cout << "Echo Server on port " << port << std::endl;
    
    while (true) {
        int client_fd = accept(server_fd, nullptr, nullptr);
        char buffer[4096] = {0};
        int bytes = read(client_fd, buffer, sizeof(buffer));
        
        if (bytes > 0) {
            // Показываем что получили
            std::cout << "\n=== Received ===" << std::endl;
            std::cout << buffer << std::endl;
            std::cout << "================\n" << std::endl;
            
            // Возвращаем обратно
            std::string response = 
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: text/plain\r\n"
                "\r\n"
                "You sent:\n"
                "=========\n" +
                std::string(buffer, bytes) +
                "\n=========\n";
            
            send(client_fd, response.c_str(), response.length(), 0);
        }
        
        close(client_fd);
    }
    
    return 0;
}