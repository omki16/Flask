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
    addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with Peer 1's IP for 2 machines

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    double a, b, res;
    char op;
    cout << "Enter num1, operator (+, -, *, /), num2: ";
    cin >> a >> op >> b;

    send(sock, (char*)&a, sizeof(a), 0);
    send(sock, (char*)&b, sizeof(b), 0);
    send(sock, &op, sizeof(op), 0);

    recv(sock, (char*)&res, sizeof(res), 0);
    cout << "Result: " << res << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}

// g++ server_calc.cpp -o s_calc.exe -lws2_32
// g++ client_calc.cpp -o c_calc.exe -lws2_32

// g++ server_trig.cpp -o s_trig.exe -lws2_32
// g++ client_trig.cpp -o c_trig.exe -lws2_32
// tcp.port == 8080