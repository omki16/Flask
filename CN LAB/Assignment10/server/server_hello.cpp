#include <iostream>
#include <string>
#include <winsock2.h>

using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 3);
    cout << "Waiting for peer..." << endl;

    SOCKET client_fd = accept(server_fd, nullptr, nullptr);

    char buffer[1024] = {0};
    recv(client_fd, buffer, sizeof(buffer) - 1, 0);
    cout << "Peer: " << buffer << endl;

    string msg = "Hello from Peer 1";
    send(client_fd, msg.c_str(), msg.length(), 0);

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}