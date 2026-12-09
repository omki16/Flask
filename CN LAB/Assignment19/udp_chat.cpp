#include <iostream>
#include <string>
#include <thread>
#include <winsock2.h>

using namespace std;

void receiveMsg(SOCKET sock) {
    char buf[1024];
    int bytes;
    while ((bytes = recvfrom(sock, buf, sizeof(buf) - 1, 0, nullptr, nullptr)) > 0) {
        buf[bytes] = '\0';
        cout << "\nPeer: " << buf << "\nYou: " << flush;
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int myPort, peerPort;
    string peerIP;
    cout << "Enter your port: ";
    cin >> myPort;
    cout << "Enter peer IP: ";
    cin >> peerIP;
    cout << "Enter peer port: ";
    cin >> peerPort;
    cin.ignore(); // Clear leftover newline before using getline()

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    // 1. Bind to your own port so you can receive messages
    sockaddr_in myAddr = {};
    myAddr.sin_family = AF_INET;
    myAddr.sin_addr.s_addr = INADDR_ANY;
    myAddr.sin_port = htons(myPort);
    bind(sock, (sockaddr*)&myAddr, sizeof(myAddr));

    // 2. Store the other peer's IP and port so you can send messages
    sockaddr_in peerAddr = {};
    peerAddr.sin_family = AF_INET;
    peerAddr.sin_port = htons(peerPort);
    peerAddr.sin_addr.s_addr = inet_addr(peerIP.c_str());

    cout << "Chat ready! Type 'exit' to quit.\nYou: " << flush;

    thread(receiveMsg, sock).detach(); // Background thread for receiving

    string msg;
    while (getline(cin, msg) && msg != "exit") { // Main thread for sending
        sendto(sock, msg.c_str(), msg.length(), 0, (sockaddr*)&peerAddr, sizeof(peerAddr));
        cout << "You: " << flush;
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

// g++ udp_chat.cpp -o chat.exe -lws2_32
// run on 2 terminals differnt port 
// Terminal 1: Your port = 8080, Peer IP = 127.0.0.1, Peer port = 8081
// Terminal 2: Your port = 8081, Peer IP = 127.0.0.1, Peer port = 8080
// udp.port == 8080