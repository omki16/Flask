#include <iostream>
#include <string>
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

    string msg = "Hello from Peer 2";
    send(sock, msg.c_str(), msg.length(), 0);

    char buffer[1024] = {0};
    recv(sock, buffer, sizeof(buffer) - 1, 0);
    cout << "Peer: " << buffer << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}

// sample.txt in client
// g++ server_hello.cpp -o s_hello.exe -lws2_32
// g++ client_hello.cpp -o c_hello.exe -lws2_32

// g++ server_file.cpp -o s_file.exe -lws2_32
// g++ client_file.cpp -o c_file.exe -lws2_32
// tcp.port == 8080