#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdint>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

#pragma pack(push, 1) // Prevent compiler padding so structs match raw packet bytes
struct PcapHeader {
    uint32_t magic, version_major_minor, thiszone, sigfigs, snaplen, network;
};

struct PacketHeader {
    uint32_t ts_sec, ts_usec, incl_len, orig_len;
};

struct EthHeader {
    uint8_t dest[6];
    uint8_t src[6];
    uint16_t type;
};

struct IpHeader {
    uint8_t ver_ihl;
    uint8_t tos;
    uint16_t total_len;
    uint16_t id;
    uint16_t frag_off;
    uint8_t ttl;
    uint8_t protocol;
    uint16_t checksum;
    uint32_t src_ip;
    uint32_t dest_ip;
};

struct TcpHeader {
    uint16_t src_port;
    uint16_t dest_port;
    uint32_t seq;
    uint32_t ack;
};

struct UdpHeader {
    uint16_t src_port;
    uint16_t dest_port;
    uint16_t len;
    uint16_t checksum;
};
#pragma pack(pop)

void printMac(uint8_t mac[6]) {
    for (int i = 0; i < 6; i++) {
        cout << hex << setw(2) << setfill('0') << (int)mac[i] << (i < 5 ? ":" : "");
    }
    cout << dec;
}

int main() {
    ifstream file("capture.pcap", ios::binary);
    if (!file) {
        cout << "capture.pcap not found!" << endl;
        return 1;
    }

    PcapHeader globalHdr;
    file.read((char*)&globalHdr, sizeof(globalHdr)); // Skip 24-byte global PCAP header

    PacketHeader pktHdr;
    int pktNo = 1;

    while (file.read((char*)&pktHdr, sizeof(pktHdr))) {
        char* data = new char[pktHdr.incl_len];
        file.read(data, pktHdr.incl_len);

        EthHeader* eth = (EthHeader*)data;
        if (ntohs(eth->type) == 0x0800) { // 0x0800 means IPv4
            cout << "\n--- Packet #" << pktNo++ << " ---" << endl;
            cout << "[Ethernet] Src MAC: "; printMac(eth->src);
            cout << " | Dest MAC: "; printMac(eth->dest); cout << endl;

            IpHeader* ip = (IpHeader*)(data + sizeof(EthHeader));
            char srcIp[INET_ADDRSTRLEN], destIp[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &ip->src_ip, srcIp, sizeof(srcIp));
            inet_ntop(AF_INET, &ip->dest_ip, destIp, sizeof(destIp));

            cout << "[IPv4]     Src IP: " << srcIp << " | Dest IP: " << destIp
                 << " | TTL: " << (int)ip->ttl << " | Proto: " << (int)ip->protocol << endl;

            int ipHdrLen = (ip->ver_ihl & 0x0F) * 4;
            char* transportData = data + sizeof(EthHeader) + ipHdrLen;

            if (ip->protocol == 6) { // Protocol 6 = TCP
                TcpHeader* tcp = (TcpHeader*)transportData;
                cout << "[TCP]      Src Port: " << ntohs(tcp->src_port)
                     << " | Dest Port: " << ntohs(tcp->dest_port)
                     << " | Seq: " << ntohl(tcp->seq) << endl;
            } 
            else if (ip->protocol == 17) { // Protocol 17 = UDP
                UdpHeader* udp = (UdpHeader*)transportData;
                cout << "[UDP]      Src Port: " << ntohs(udp->src_port)
                     << " | Dest Port: " << ntohs(udp->dest_port)
                     << " | Length: " << ntohs(udp->len) << endl;
            }
        }
        delete[] data;
        if (pktNo > 10) break; // Print first 10 IPv4 packets so output stays readable
    }

    file.close();
    return 0;
}

// g++ extracode.cpp -o analyzer.exe -lws2_32
// .\analyzer.exe