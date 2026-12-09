#include <iostream>
#include <fstream>
#include <cstdint>

using namespace std;

int main() {
    ifstream file("capture.pcap", ios::binary);
    if (!file) {
        cout << "capture.pcap not found!" << endl;
        return 1;
    }

    int eth_count = 0, ip_count = 0, tcp_count = 0, udp_count = 0;

    file.ignore(24); // Skip the 24-byte global PCAP file header

    uint32_t pkt_header[4]; // Each packet has a 16-byte header (4 integers)
    uint8_t data[65535];    // Array to hold raw packet bytes

    while (file.read((char*)pkt_header, 16)) {
        uint32_t pkt_len = pkt_header[2]; // 3rd integer is the packet size in bytes
        file.read((char*)data, pkt_len);

        eth_count++; // Every captured wired frame is an Ethernet packet

        // Bytes 12 & 13 hold EtherType: 0x0800 (2048) means IPv4
        if (data[12] == 0x08 && data[13] == 0x00) {
            ip_count++;

            // Byte 23 inside the packet holds the Protocol number
            if (data[23] == 6) {
                tcp_count++;  // Protocol 6 = TCP
            } 
            else if (data[23] == 17) {
                udp_count++;  // Protocol 17 = UDP
            }
        }
    }

    cout << "Ethernet Packets : " << eth_count << endl;
    cout << "IPv4 Packets     : " << ip_count << endl;
    cout << "TCP Packets      : " << tcp_count << endl;
    cout << "UDP Packets      : " << udp_count << endl;

    file.close();
    return 0;
}

// simple running
// g++ packet_counter.cpp -o counter.exe
// .\counter.exe