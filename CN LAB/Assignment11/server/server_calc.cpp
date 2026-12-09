#include <iostream>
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
    cout << "Arithmetic Server waiting..." << endl;

    SOCKET client_fd = accept(server_fd, nullptr, nullptr);

    double a, b, res = 0;
    char op;
    recv(client_fd, (char*)&a, sizeof(a), 0);
    recv(client_fd, (char*)&b, sizeof(b), 0);
    recv(client_fd, &op, sizeof(op), 0);

    if (op == '+') res = a + b;
    else if (op == '-') res = a - b;
    else if (op == '*') res = a * b;
    else if (op == '/' && b != 0) res = a / b;

    send(client_fd, (char*)&res, sizeof(res), 0);
    cout << "Sent result: " << res << endl;

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}