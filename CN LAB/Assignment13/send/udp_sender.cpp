#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <windows.h>

using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Put Receiver's IP here for 2 laptops

    string fname;
    cout << "Enter filename: ";
    cin >> fname;

    sendto(sock, fname.c_str(), fname.length(), 0, (sockaddr*)&addr, sizeof(addr));

    ifstream infile(fname, ios::binary);
    char buffer[1024];
    while (infile.read(buffer, sizeof(buffer)) || infile.gcount() > 0) {
        sendto(sock, buffer, infile.gcount(), 0, (sockaddr*)&addr, sizeof(addr));
        Sleep(1); // 1 ms delay avoids packet loss on large audio/video files
    }

    sendto(sock, "", 0, 0, (sockaddr*)&addr, sizeof(addr)); // 0-byte packet marks end of file
    cout << "File sent." << endl;

    infile.close();
    closesocket(sock);
    WSACleanup();
    return 0;
}

// g++ udp_receiver.cpp -o receiver.exe -lws2_32
// g++ udp_sender.cpp -o sender.exe -lws2_32
// two different terminal and notes.txt in send folder
// udp.port == 8080