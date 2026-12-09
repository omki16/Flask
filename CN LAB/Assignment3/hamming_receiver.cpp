#include <iostream>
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
    cout << "Waiting for Hamming packet..." << endl;

    SOCKET client_fd = accept(server_fd, nullptr, nullptr);

    char msg[13] = {0};
    recv(client_fd, msg, 12, 0);
    cout << "Received 12-bit Code : " << msg << endl;

    int h[13];
    for (int i = 1; i <= 12; i++) h[i] = msg[i - 1] - '0';

    // Even parity syndrome check
    int c1 = h[1] ^ h[3] ^ h[5] ^ h[7] ^ h[9] ^ h[11];
    int c2 = h[2] ^ h[3] ^ h[6] ^ h[7] ^ h[10] ^ h[11];
    int c4 = h[4] ^ h[5] ^ h[6] ^ h[7] ^ h[12];
    int c8 = h[8] ^ h[9] ^ h[10] ^ h[11] ^ h[12];

    int err = c8 * 8 + c4 * 4 + c2 * 2 + c1;

    if (err == 0) {
        cout << "Status: No error detected." << endl;
    } else {
        cout << "Status: Error detected at bit position " << err << endl;
        h[err] = 1 - h[err]; // Flip erroneous bit to correct it
        cout << "Corrected 12-bit Code: ";
        for (int i = 1; i <= 12; i++) cout << h[i];
        cout << endl;
    }

    // Extract 8 data bits from positions 3, 5, 6, 7, 9, 10, 11, 12
    int pos[8] = {3, 5, 6, 7, 9, 10, 11, 12};
    int ascii = 0;
    for (int i = 0; i < 8; i++) {
        ascii = (ascii << 1) | h[pos[i]];
    }

    cout << "Decoded Character    : " << (char)ascii << " (ASCII " << ascii << ")" << endl;

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}