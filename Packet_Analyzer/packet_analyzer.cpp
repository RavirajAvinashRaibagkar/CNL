#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdint>
using namespace std;

void printMac(const unsigned char* m) {
    for (int i = 0; i < 6; i++) {
        cout << hex << setw(2) << setfill('0') << (int)m[i];
        if (i < 5) cout << ":";
    }
    cout << dec;
}

void analyzePacket(const unsigned char* pkt, int pktNum) {
    cout << "\n=== Packet #" << pktNum << " ===\n";

    // 1. Ethernet Header (14 bytes)
    cout << "[1. Ethernet Header]\n";
    cout << "  Dst MAC  : "; printMac(pkt); cout << endl;
    cout << "  Src MAC  : "; printMac(pkt + 6); cout << endl;
    uint16_t etherType = (pkt[12] << 8) | pkt[13];
    cout << "  EtherType: 0x" << hex << setw(4) << setfill('0') << etherType << dec << endl;

    if (etherType != 0x0800) {
        cout << "  (Not an IPv4 packet)\n";
        return;
    }

    // 2. IPv4 Header (starts at offset 14)
    const unsigned char* ip = pkt + 14;
    int version = ip[0] >> 4;
    int ihl = (ip[0] & 0x0F) * 4;
    uint16_t totalLen = (ip[2] << 8) | ip[3];
    int ttl = ip[8];
    int proto = ip[9];

    cout << "[2. IPv4 Header]\n";
    cout << "  Version  : " << version << " | Header Len: " << ihl << " bytes\n";
    cout << "  Total Len: " << totalLen << " | TTL: " << ttl << " | Protocol: " << proto << endl;
    cout << "  Src IP   : " << (int)ip[12] << "." << (int)ip[13] << "." << (int)ip[14] << "." << (int)ip[15] << endl;
    cout << "  Dst IP   : " << (int)ip[16] << "." << (int)ip[17] << "." << (int)ip[18] << "." << (int)ip[19] << endl;

    const unsigned char* trans = ip + ihl;
    if (proto == 6) {
        // 3. TCP Header
        uint16_t srcPort = (trans[0] << 8) | trans[1];
        uint16_t dstPort = (trans[2] << 8) | trans[3];
        uint32_t seq = (trans[4] << 24) | (trans[5] << 16) | (trans[6] << 8) | trans[7];
        uint32_t ack = (trans[8] << 24) | (trans[9] << 16) | (trans[10] << 8) | trans[11];
        cout << "[3. TCP Header]\n";
        cout << "  Src Port : " << srcPort << " | Dst Port: " << dstPort << endl;
        cout << "  Seq Num  : " << seq << " | Ack Num: " << ack << endl;
        cout << "  Flags    : 0x" << hex << (int)trans[13] << dec << endl;
    } else if (proto == 17) {
        // 4. UDP Header
        uint16_t srcPort = (trans[0] << 8) | trans[1];
        uint16_t dstPort = (trans[2] << 8) | trans[3];
        uint16_t udpLen = (trans[4] << 8) | trans[5];
        cout << "[4. UDP Header]\n";
        cout << "  Src Port : " << srcPort << " | Dst Port: " << dstPort << endl;
        cout << "  Length   : " << udpLen << " bytes\n";
    }
}

int main() {
    string fname;
    cout << "Enter Wireshark .pcap file path (or 'demo' for sample packet): ";
    cin >> fname;

    if (fname == "demo") {
        // Sample Ethernet + IPv4 + TCP packet (54 bytes)
        unsigned char sampleTcp[54] = {
            0xaa,0xbb,0xcc,0xdd,0xee,0xff, 0x11,0x22,0x33,0x44,0x55,0x66, 0x08,0x00,
            0x45,0x00,0x00,0x28, 0x00,0x01,0x00,0x00, 0x40,0x06,0x00,0x00,
            192,168,1,10, 192,168,1,20,
            0x1f,0x90, 0x00,0x50, 0x00,0x00,0x00,0x01, 0x00,0x00,0x00,0x00, 0x50,0x02,0x20,0x00, 0x00,0x00,0x00,0x00
        };
        analyzePacket(sampleTcp, 1);
        return 0;
    }

    ifstream in(fname, ios::binary);
    in.ignore(24); // skip 24-byte PCAP global header

    unsigned char pktHdr[16];
    int count = 0;
    while (in.read((char*)pktHdr, 16) && count < 10) {
        uint32_t inclLen = pktHdr[8] | (pktHdr[9] << 8) | (pktHdr[10] << 16) | (pktHdr[11] << 24);
        unsigned char pkt[65536];
        in.read((char*)pkt, inclLen);
        analyzePacket(pkt, ++count);
    }

    return 0;
}

/*
THEORY:
Network packets captured by Wireshark (.pcap format) follow layered encapsulation:
1. Ethernet Header (14 bytes): Contains 6-byte Destination MAC, 6-byte Source MAC,
   and 2-byte EtherType (0x0800 for IPv4).
2. IPv4 Header (20+ bytes): Contains Version, Header Length, TTL, Protocol (6=TCP,
   17=UDP), Source IP, and Destination IP.
3. TCP Header (20+ bytes): Contains Source/Destination Ports, Sequence/Ack numbers, and Flags.
4. UDP Header (8 bytes): Contains Source/Destination Ports, Length, and Checksum.
*/
