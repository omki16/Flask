#include <iostream>
#include <string>
#include <thread>
#include <winsock2.h>

using namespace std;

void receiveMsg(SOCKET s) {
    char buf[1024];
    int bytes;
    while ((bytes = recv(s, buf, sizeof(buf) - 1, 0)) > 0) {
        buf[bytes] = '\0';
        cout << "\nPeer: " << buf << "\nYou: " << flush;
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with Peer 1's IP for 2 laptops

    connect(sock, (sockaddr*)&addr, sizeof(addr));
    cout << "Connected! Type 'exit' to quit.\nYou: " << flush;

    thread(receiveMsg, sock).detach(); // Background thread for receiving

    string msg;
    while (getline(cin, msg) && msg != "exit") { // Main thread for sending
        send(sock, msg.c_str(), msg.length(), 0);
        cout << "You: " << flush;
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}