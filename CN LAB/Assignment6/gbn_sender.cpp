#include <iostream>
#include <string>
#include <winsock2.h>

using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    // Set a 3-second (3000 ms) timeout for receiving ACKs
    DWORD timeout = 3000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));

    sockaddr_in recvAddr = {};
    recvAddr.sin_family = AF_INET;
    recvAddr.sin_port = htons(8080);
    recvAddr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with Receiver's IP for 2 PCs

    const int TOTAL_FRAMES = 6;
    const int WINDOW_SIZE = 3;
    int base = 0;    // Oldest unacknowledged frame
    int nextSeq = 0; // Next frame to transmit

    while (base < TOTAL_FRAMES) {
        // 1. Send all frames allowed within the current window [base, base + WINDOW_SIZE - 1]
        while (nextSeq < base + WINDOW_SIZE && nextSeq < TOTAL_FRAMES) {
            string pkt = to_string(nextSeq) + ":Frame_" + to_string(nextSeq);
            sendto(sock, pkt.c_str(), pkt.length(), 0, (sockaddr*)&recvAddr, sizeof(recvAddr));
            cout << "[Sent]     " << pkt << endl;
            nextSeq++;
        }

        // 2. Wait for cumulative ACK
        char ackBuf[32] = {0};
        int bytes = recvfrom(sock, ackBuf, sizeof(ackBuf) - 1, 0, nullptr, nullptr);

        if (bytes > 0) {
            string ackMsg(ackBuf); // Format: "ACK 0"
            int ackNum = stoi(ackMsg.substr(4));
            cout << "[Received] " << ackMsg << endl;

            if (ackNum >= base) {
                base = ackNum + 1; // Slide window forward
                cout << "           -> Window slides (base = " << base << ")\n" << endl;
            }
        } else {
            // Timeout: Go Back N and retransmit the entire window starting from 'base'
            cout << "\n[Timeout]  No ACK for Frame " << base
                 << ". Going back to retransmit from Frame " << base << "...\n" << endl;
            nextSeq = base;
        }
    }

    cout << "All frames sent and acknowledged!" << endl;
    closesocket(sock);
    WSACleanup();
    return 0;
}

// g++ gbn_receiver.cpp -o receiver.exe -lws2_32
// g++ gbn_sender.cpp -o sender.exe -lws2_32
// udp.port == 8080
