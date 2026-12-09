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

    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 3);
    cout << "Waiting for peer..." << endl;

    SOCKET client_fd = accept(server_fd, nullptr, nullptr);
    cout << "Connected! Type 'exit' to quit.\nYou: " << flush;

    thread(receiveMsg, client_fd).detach(); // Background thread for receiving

    string msg;
    while (getline(cin, msg) && msg != "exit") { // Main thread for sending
        send(client_fd, msg.c_str(), msg.length(), 0);
        cout << "You: " << flush;
    }

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}

// check tcp.port == 8080
// g++ chat_client.cpp -o client.exe -lws2_32
// .\client.exe
// g++ chat_server.cpp -o server.exe -lws2_32
// .\server.exe