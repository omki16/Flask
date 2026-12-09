#include <iostream>
#include <winsock2.h>

using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with Peer 1's IP for 2 machines

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    int choice;
    double angle, res;
    cout << "1. Sin  2. Cos  3. Tan\nEnter choice and angle (degrees): ";
    cin >> choice >> angle;

    send(sock, (char*)&choice, sizeof(choice), 0);
    send(sock, (char*)&angle, sizeof(angle), 0);

    recv(sock, (char*)&res, sizeof(res), 0);
    cout << "Result: " << res << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}