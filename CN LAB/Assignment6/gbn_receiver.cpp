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
    int expectedSeq = 0;
    bool simulatedLoss = false;

    while (expectedSeq < TOTAL_FRAMES) {
        char buf[128] = {0};
        int bytes = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&senderAddr, &addrLen);

        if (bytes > 0) {
            string frame(buf);
            int seq = frame[0] - '0';

            // Simulate loss of Frame 2 once to trigger Go-Back-N retransmission
            if (seq == 2 && !simulatedLoss) {
                simulatedLoss = true;
                cout << "[Dropped]   " << frame << " (Simulated packet loss)\n" << endl;
                continue;
            }

            if (seq == expectedSeq) {
                cout << "[Accepted]  " << frame << endl;
                string ack = "ACK " + to_string(expectedSeq);
                sendto(sock, ack.c_str(), ack.length(), 0, (sockaddr*)&senderAddr, addrLen);
                cout << "[Sent]      " << ack << "\n" << endl;
                expectedSeq++;
            } else {
                cout << "[Discarded] " << frame << " (Out of order, expected Frame " << expectedSeq << ")" << endl;
                if (expectedSeq > 0) {
                    string dupAck = "ACK " + to_string(expectedSeq - 1);
                    sendto(sock, dupAck.c_str(), dupAck.length(), 0, (sockaddr*)&senderAddr, addrLen);
                    cout << "[Sent]      Duplicate " << dupAck << "\n" << endl;
                }
            }
        }
    }

    cout << "All " << TOTAL_FRAMES << " frames received in order!" << endl;
    closesocket(sock);
    WSACleanup();
    return 0;
}