#include <iostream>
#include <string>
#include <winsock2.h>

using namespace std;

// Modulo-2 XOR division to compute CRC remainder
string crcRemainder(string data, string gen) {
    int gLen = gen.length();
    for (int i = 0; i <= (int)data.length() - gLen; i++) {
        if (data[i] == '1') {
            for (int j = 0; j < gLen; j++) {
                data[i + j] = (data[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }
    return data.substr(data.length() - (gLen - 1));
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with Receiver's IP for 2 laptops

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    string data, gen;
    cout << "Enter 4-bit data (e.g., 1011)      : ";
    cin >> data;
    cout << "Enter generator (e.g., 1101)       : ";
    cin >> gen;

    // Append (generator length - 1) zeros and calculate CRC
    string padded = data + string(gen.length() - 1, '0');
    string crc = crcRemainder(padded, gen);
    string codeword = data + crc;

    cout << "Calculated CRC                     : " << crc << endl;
    cout << "Transmitted Codeword (Data + CRC)  : " << codeword << endl;

    int errPos;
    cout << "Enter bit position (1-" << codeword.length() << ") to flip (0 for no error): ";
    cin >> errPos;
    if (errPos >= 1 && errPos <= (int)codeword.length()) {
        codeword[errPos - 1] = (codeword[errPos - 1] == '0') ? '1' : '0';
    }

    string payload = codeword + " " + gen;
    send(sock, payload.c_str(), payload.length(), 0);
    cout << "Sent Payload                       : " << payload << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}

// g++ crc_receiver.cpp -o receiver.exe -lws2_32
// g++ crc_sender.cpp -o sender.exe -lws2_32