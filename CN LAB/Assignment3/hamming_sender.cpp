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
    addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with Receiver's IP for 2 laptops

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    char ch;
    cout << "Enter an ASCII character: ";
    cin >> ch;

    int h[13] = {0};
    int pos[8] = {3, 5, 6, 7, 9, 10, 11, 12};

    // Place 8 ASCII bits (MSB to LSB) into data positions
    for (int i = 0; i < 8; i++) {
        h[pos[i]] = (ch >> (7 - i)) & 1;
    }

    // Calculate even parity bits at positions 1, 2, 4, 8
    h[1] = h[3] ^ h[5] ^ h[7] ^ h[9] ^ h[11];
    h[2] = h[3] ^ h[6] ^ h[7] ^ h[10] ^ h[11];
    h[4] = h[5] ^ h[6] ^ h[7] ^ h[12];
    h[8] = h[9] ^ h[10] ^ h[11] ^ h[12];

    cout << "Encoded 12-bit Hamming Code: ";
    for (int i = 1; i <= 12; i++) cout << h[i];
    cout << endl;

    int errPos;
    cout << "Enter bit position (1-12) to flip for error test (0 for no error): ";
    cin >> errPos;
    if (errPos >= 1 && errPos <= 12) {
        h[errPos] = 1 - h[errPos];
    }

    char msg[13] = {0};
    for (int i = 1; i <= 12; i++) msg[i - 1] = h[i] + '0';

    send(sock, msg, 12, 0);
    cout << "Sent 12-bit Code           : " << msg << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}

// g++ hamming_receiver.cpp -o receiver.exe -lws2_32
// g++ hamming_sender.cpp -o sender.exe -lws2_32