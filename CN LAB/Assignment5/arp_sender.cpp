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

    int seq = 0; // 1-bit sequence number (0 or 1)

    for (int i = 1; i <= 4; i++) {
        string pkt = to_string(seq) + ":Data_" + to_string(i);
        bool acked = false;

        while (!acked) {
            sendto(sock, pkt.c_str(), pkt.length(), 0, (sockaddr*)&recvAddr, sizeof(recvAddr));
            cout << "[Sent]     Frame Seq: " << seq << " | Payload: Data_" << i << endl;

            char ackBuf[32] = {0};
            int bytes = recvfrom(sock, ackBuf, sizeof(ackBuf) - 1, 0, nullptr, nullptr);

            if (bytes > 0) {
                string ackMsg(ackBuf);
                if (ackMsg == "ACK " + to_string(seq)) {
                    cout << "[Received] " << ackMsg << " -> Sliding window\n" << endl;
                    acked = true;
                    seq = 1 - seq; // Flip 1-bit sequence number (0 <-> 1)
                }
            } else {
                cout << "[Timeout]  No ACK for Seq " << seq << ". Retransmitting...\n" << endl;
            }
        }
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

// g++ arq_receiver.cpp -o receiver.exe -lws2_32
// g++ arq_sender.cpp -o sender.exe -lws2_32
// udp.port == 8080