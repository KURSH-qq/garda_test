#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sstream>
#include <regex>

#include "../include/parser.h"
#include "simple_calculator.h"

std::string last_response = "No requests yet";
std::string last_request = "No requests yet";

std::string extractJSONValue(const std::string& json, const std::string& key) {
    std::regex pattern("\"" + key + "\"\\s*:\\s*\"([^\"]*)\"");
    std::smatch match;
    
    if (std::regex_search(json, match, pattern) && match.size() > 1) {
        return match[1];
    }
    
    std::regex pattern2("\"" + key + "\"\\s*:\\s*([^,\\}]+)");
    if (std::regex_search(json, match, pattern2) && match.size() > 1) {
        std::string value = match[1];
        value.erase(std::remove(value.begin(), value.end(), ' '), value.end());
        value.erase(std::remove(value.begin(), value.end(), '\"'), value.end());
        return value;
    }
    
    return "";
}

std::string createJSONResponse(bool success, const std::string& result, const std::string& error = "") {
    if (success) {
        return "{\"status\":\"success\",\"res\":" + result + "}";
    } else {
        return "{\"status\":\"error\",\"error\":\"" + error + "\"}";
    }
}

int main() {
    int port = 8080;
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    if (server_fd < 0) {
        std::cerr << "Socket creation failed" << std::endl;
        return 1;
    }
    
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        std::cerr << "Setsockopt failed" << std::endl;
        return 1;
    }
    
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);
    
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "Bind failed" << std::endl;
        return 1;
    }
    
    if (listen(server_fd, 3) < 0) {
        std::cerr << "Listen failed" << std::endl;
        return 1;
    }
    
    std::cout << "Calculator Server on port " << port << std::endl;
    std::cout << "Last response will be shown in browser at http://localhost:" << port << std::endl;
    
    while (true) {
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0) {
            std::cerr << "Accept failed" << std::endl;
            continue;
        }
        
        char buffer[4096] = {0};
        int bytes = read(client_fd, buffer, sizeof(buffer));
        
        if (bytes > 0) {
            std::string request(buffer, bytes);
            
            std::cout << "\n=== Received request ===" << std::endl;
            std::cout << request << std::endl;
            

            bool is_get = (request.find("GET /") == 0);
            bool is_post = (request.find("POST /") == 0);
            
            if (is_get) {
                std::string response = 
                    "HTTP/1.1 200 OK\r\n"
                    "Content-Type: text/plain\r\n"
                    "Connection: close\r\n"
                    "\r\n"
                    "=== Calculator Server ===\n\n"
                    "Last request: " + last_request + "\n\n"
                    "Last response: " + last_response + "\n\n"
                    "Use POST with JSON to send commands:\n"
                    "{\"cmd\":\"echo\"} or {\"exp\":\"2+2\"}\n"
                    "Example: curl -X POST http://localhost:8080 -d '{\"exp\":\"2+2\"}'";
                
                send(client_fd, response.c_str(), response.length(), 0);
            }
            else if (is_post) {

                std::string response_body;
                

                size_t body_pos = request.find("\r\n\r\n");
                std::string body;
                
                if (body_pos != std::string::npos) {
                    body = request.substr(body_pos + 4);
                }

                last_request = body.empty() ? "Empty body" : body;
                
                std::string cmd = extractJSONValue(body, "cmd");
                std::string exp = extractJSONValue(body, "exp");
                
                if (!cmd.empty() && cmd == "echo") {
                    response_body = createJSONResponse(true, "\"echo\"");
                }
                else if (!exp.empty()) {
                    try {
                        Parser parse(exp);
                        auto tokens = parse.parse();
                        auto rpnTokens = RPNCalculator::toRPN(tokens);
                        std::string result = RPNCalculator::evaluateRPN(rpnTokens);
                        
                        response_body = createJSONResponse(true, result);
                    }
                    catch (const std::exception& e) {
                        response_body = createJSONResponse(false, "", e.what());
                    }
                }
                else {
                    response_body = createJSONResponse(false, "", "Invalid request");
                }
                
                last_response = response_body;
                
                std::string response = 
                    "HTTP/1.1 200 OK\r\n"
                    "Content-Type: application/json\r\n"
                    "Content-Length: " + std::to_string(response_body.length()) + "\r\n"
                    "\r\n" + response_body;
                
                send(client_fd, response.c_str(), response.length(), 0);
            }
            else {
                std::string response = 
                    "HTTP/1.1 400 Bad Request\r\n"
                    "Content-Type: text/plain\r\n"
                    "Connection: close\r\n"
                    "\r\n"
                    "400 Bad Request: Use GET or POST method";
                
                send(client_fd, response.c_str(), response.length(), 0);
            }
            
            std::cout << "=======================\n" << std::endl;
        }
        
        close(client_fd);
    }
    
    return 0;
}
