#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <string>

namespace {
constexpr int kPort = 8080;
constexpr int kBacklog = 16;
constexpr int kBufferSize = 4096;

std::string build_health_response() {
    const std::string body = R"({"status":"ok"})";

    return "HTTP/1.1 200 OK\r\n"
           "Content-Type: application/json\r\n"
           "Content-Length: " +
           std::to_string(body.size()) +
           "\r\n"
           "Connection: close\r\n"
           "\r\n" +
           body;
}

std::string build_not_found_response() {
    const std::string body = R"({"error":"not found"})";

    return "HTTP/1.1 404 Not Found\r\n"
           "Content-Type: application/json\r\n"
           "Content-Length: " +
           std::to_string(body.size()) +
           "\r\n"
           "Connection: close\r\n"
           "\r\n" +
           body;
}

std::string build_accepted_response() {
    const std::string body = R"({"status":"accepted"})";

    return "HTTP/1.1 202 Accepted\r\n"
           "Content-Type: application/json\r\n"
           "Content-Length: " +
           std::to_string(body.size()) +
           "\r\n"
           "Connection: close\r\n"
           "\r\n" +
           body; 
}
}  // namespace

int main() {
    const int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0) {
        std::cerr << "Failed to create socket\n";
        return 1;
    }

    int reuse = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(kPort);

    if (bind(server_fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0) {
        std::cerr << "Failed to bind to port " << kPort << "\n";
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, kBacklog) < 0) {
        std::cerr << "Failed to listen on socket\n";
        close(server_fd);
        return 1;
    }

    std::cout << "Telemetry Gateway listening on http://localhost:" << kPort << "\n";

    while (true) {
        sockaddr_in client_address{};
        socklen_t client_size = sizeof(client_address);

        const int client_fd =
            accept(server_fd, reinterpret_cast<sockaddr*>(&client_address), &client_size);

        if (client_fd < 0) {
            std::cerr << "Failed to accept client connection\n";
            continue;
        }

        char buffer[kBufferSize]{};
        const ssize_t bytes_read = read(client_fd, buffer, sizeof(buffer) - 1);

        if (bytes_read <= 0) {
            close(client_fd);
            continue;
        }

        const std::string request(buffer, static_cast<size_t>(bytes_read));

        std::string response;

        if (request.starts_with("GET /health ")) {
            response = build_health_response();
        } else if (request.starts_with("POST /telemetry ")) {
            std::cout << "Received telemetry request:\n" << request << "\n";
            response = build_accepted_response();
        } else {
            response = build_not_found_response();
        }

        

        send(client_fd, response.c_str(), response.size(), 0);
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
