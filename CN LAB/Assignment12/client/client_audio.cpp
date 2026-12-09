#include <iostream>
#include <fstream>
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

    ifstream infile("sample.mp3", ios::binary);
    char buffer[4096];
    while (infile.read(buffer, sizeof(buffer)) || infile.gcount() > 0) {
        send(sock, buffer, infile.gcount(), 0);
    }
    cout << "Audio file sent." << endl;

    infile.close();
    closesocket(sock);
    WSACleanup();
    return 0;
}

// g++ server_audio.cpp -o s_audio.exe -lws2_32
// g++ client_audio.cpp -o c_audio.exe -lws2_32

// g++ server_video.cpp -o s_video.exe -lws2_32
// g++ client_video.cpp -o c_video.exe -lws2_32

// keep sample.mp3 and sample.mp4
// tcp.port == 8080