#include <iostream>
#include <cmath>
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
    cout << "Trigonometry Server waiting..." << endl;

    SOCKET client_fd = accept(server_fd, nullptr, nullptr);

    int choice;
    double angle, res = 0;
    recv(client_fd, (char*)&choice, sizeof(choice), 0);
    recv(client_fd, (char*)&angle, sizeof(angle), 0);

    const double PI = 3.141592653589793;
    double rad = angle * PI / 180.0; // Convert degrees to radians

    if (choice == 1) res = sin(rad);
    else if (choice == 2) res = cos(rad);
    else if (choice == 3) res = tan(rad);

    send(client_fd, (char*)&res, sizeof(res), 0);
    cout << "Sent result: " << res << endl;

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}