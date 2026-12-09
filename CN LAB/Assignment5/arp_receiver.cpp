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
    cout << "Receiver waiting for frames...\n" << endl;

    sockaddr_in senderAddr;
    int addrLen = sizeof(senderAddr);
    int expectedSeq = 0; // 1-bit expected sequence number (0 or 1)
    int accepted = 0;
    bool simulatedLoss = false;

    while (accepted < 4) {
        char buf[128] = {0};
        int bytes = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&senderAddr, &addrLen);

        if (bytes > 0) {
            string frame(buf);
            int seq = frame[0] - '0';
            string data = frame.substr(2);

            // Simulate one lost frame on Data_2 to demonstrate ARQ retransmission
            if (data == "Data_2" && !simulatedLoss) {
                simulatedLoss = true;
                cout << "[Dropped]   Frame Seq: " << seq << " (" << data << ") - No ACK sent\n" << endl;
                continue;
            }

            if (seq == expectedSeq) {
                cout << "[Accepted]  Frame Seq: " << seq << " | Payload: " << data << endl;
                expectedSeq = 1 - expectedSeq; // Flip expected sequence number (0 <-> 1)
                accepted++;
            } else {
                cout << "[Duplicate] Frame Seq: " << seq << " ignored." << endl;
            }

            string ack = "ACK " + to_string(seq);
            sendto(sock, ack.c_str(), ack.length(), 0, (sockaddr*)&senderAddr, addrLen);
            cout << "[Sent]      " << ack << "\n" << endl;
        }
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}