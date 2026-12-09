#include <iostream>
#include <fstream>
#include <winsock2.h>

using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    bind(sock, (sockaddr*)&addr, sizeof(addr));

    char fname[100] = {0};
    recvfrom(sock, fname, sizeof(fname), 0, nullptr, nullptr);

    string out_name = "recv_" + string(fname);
    ofstream outfile(out_name, ios::binary);

    char buffer[1024];
    int bytes;
    while ((bytes = recvfrom(sock, buffer, sizeof(buffer), 0, nullptr, nullptr)) > 0) {
        outfile.write(buffer, bytes);
    }
    cout << "Saved: " << out_name << endl;

    outfile.close();
    closesocket(sock);
    WSACleanup();
    return 0;
}