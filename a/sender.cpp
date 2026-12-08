#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define SIZE 1000

struct Packet {
    int seq;
    int size;
    char data[SIZE];
};

bool sendPacket(SOCKET s, sockaddr_in &server, Packet &p) {
    int ack;
    int len = sizeof(server);

    for (int i = 0; i < 10; i++) {
        sendto(s, (char*)&p, 8 + p.size, 0,
               (sockaddr*)&server, sizeof(server));

        if (recvfrom(s, (char*)&ack, sizeof(ack), 0,
                     (sockaddr*)&server, &len) > 0 &&
            ack == p.seq)
            return true;
    }

    return false;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    // Wait 1 second for ACK
    int timeout = 1000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    // Receiver PC IP
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    char filename[100];

    cout << "Enter file name: ";
    cin >> filename;

    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "File not found!\n";
        return 1;
    }

    // Send filename
    Packet p{};
    p.seq = -1;
    p.size = strlen(filename) + 1;
    memcpy(p.data, filename, p.size);

    if (!sendPacket(s, server, p)) {
        cout << "Connection failed!\n";
        return 1;
    }

    // Send file
    int seq = 0;
    int n;

    while ((n = file.read(p.data, SIZE).gcount()) > 0) {
        p.seq = seq++;
        p.size = n;

        if (!sendPacket(s, server, p)) {
            cout << "Transfer failed!\n";
            return 1;
        }

        cout << "\rPackets sent: " << seq << flush;
    }

    // Send END
    p.seq = -2;
    p.size = 0;

    sendPacket(s, server, p);

    cout << "\nFile sent successfully!\n";

    file.close();
    closesocket(s);
    WSACleanup();
}