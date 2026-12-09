#include <iostream>
#include <fstream>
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
    cout << "Waiting for audio file..." << endl;

    SOCKET client_fd = accept(server_fd, nullptr, nullptr);

    ofstream outfile("received_audio.mp3", ios::binary);
    char buffer[4096];
    int bytes;
    while ((bytes = recv(client_fd, buffer, sizeof(buffer), 0)) > 0) {
        outfile.write(buffer, bytes);
    }
    cout << "Audio file received." << endl;

    outfile.close();
    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}