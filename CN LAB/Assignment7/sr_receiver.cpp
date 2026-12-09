#include <iostream>
#include <string>
#include <winsock2.h>

using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in myAddr = {};
    myAddr.sin_family = AF_INET;
    myAddr.sin_addr.s_addr = INADDR_ANY;
    myAddr.sin_port = htons(8080);

    bind(sock, (sockaddr*)&myAddr, sizeof(myAddr));
    cout << "Receiver waiting for frames (Window Size = 3)...\n" << endl;

    sockaddr_in senderAddr;
    int addrLen = sizeof(senderAddr);
    const int TOTAL_FRAMES = 6;
    const int WINDOW_SIZE = 3;

    int rcvBase = 0;                     // Oldest frame not yet delivered in order
    bool received[TOTAL_FRAMES] = {false}; // Buffer flags for received frames
    bool simulatedLoss = false;

    while (rcvBase < TOTAL_FRAMES) {
        char buf[128] = {0};
        int bytes = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&senderAddr, &addrLen);

        if (bytes > 0) {
            string frame(buf);
            int seq = frame[0] - '0';

            // Simulate loss of Frame 1 once to demonstrate Selective Repeat
            if (seq == 1 && !simulatedLoss) {
                simulatedLoss = true;
                cout << "[Dropped]   " << frame << " (Simulated packet loss)\n" << endl;
                continue;
            }

            // Accept any frame falling inside receive window [rcvBase, rcvBase + WINDOW_SIZE - 1]
            if (seq >= rcvBase && seq < rcvBase + WINDOW_SIZE) {
                received[seq] = true;

                if (seq == rcvBase) {
                    cout << "[Accepted]  " << frame << " (In order)" << endl;
                } else {
                    cout << "[Buffered]  " << frame << " (Out of order, stored in buffer)" << endl;
                }

                // Send individual ACK for this specific frame
                string ack = "ACK " + to_string(seq);
                sendto(sock, ack.c_str(), ack.length(), 0, (sockaddr*)&senderAddr, addrLen);
                cout << "[Sent]      " << ack << endl;

                // Deliver all consecutive buffered frames and slide rcvBase forward
                while (rcvBase < TOTAL_FRAMES && received[rcvBase]) {
                    cout << "            -> Delivered Frame_" << rcvBase << " to upper layer" << endl;
                    rcvBase++;
                }
                cout << endl;
            }
        }
    }

    cout << "All " << TOTAL_FRAMES << " frames received and delivered in order!" << endl;
    closesocket(sock);
    WSACleanup();
    return 0;
}