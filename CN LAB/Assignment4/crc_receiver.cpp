#include <iostream>
#include <string>
#include <sstream>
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

    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 3);
    cout << "Waiting for CRC packet..." << endl;

    SOCKET client_fd = accept(server_fd, nullptr, nullptr);

    char buf[256] = {0};
    recv(client_fd, buf, sizeof(buf) - 1, 0);

    string codeword, gen;
    stringstream ss(buf);
    ss >> codeword >> gen;

    cout << "Received Codeword : " << codeword << endl;
    cout << "Generator         : " << gen << endl;

    string zeroRem(gen.length() - 1, '0');
    string rem = crcRemainder(codeword, gen);
    cout << "Syndrome/Remainder: " << rem << endl;

    if (rem == zeroRem) {
        cout << "Status: No error detected." << endl;
    } else {
        cout << "Status: Error detected!" << endl;
        // Single-bit error correction by testing each bit flip
        bool fixed = false;
        for (int i = 0; i < (int)codeword.length(); i++) {
            string temp = codeword;
            temp[i] = (temp[i] == '0') ? '1' : '0';
            if (crcRemainder(temp, gen) == zeroRem) {
                codeword = temp;
                cout << "Corrected at bit position " << (i + 1) << ": " << codeword << endl;
                fixed = true;
                break;
            }
        }
        if (!fixed) cout << "Multiple-bit error: cannot auto-correct." << endl;
    }

    string originalData = codeword.substr(0, codeword.length() - (gen.length() - 1));
    cout << "Extracted Data    : " << originalData << endl;

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}