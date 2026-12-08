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

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{}, client{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    cout << "Receiver waiting...\n";

    Packet p;
    int len = sizeof(client);
    int expected = -1;
    int ack;

    ofstream file;
    string filename;

    while (true) {

        recvfrom(s, (char*)&p, sizeof(p), 0,
                 (sockaddr*)&client, &len);

        // Filename
        if (p.seq == -1) {
            filename = p.data;
            file.open("received_" + filename, ios::binary);

            ack = -1;
            sendto(s, (char*)&ack, sizeof(ack), 0,
                   (sockaddr*)&client, len);

            expected = 0;

            cout << "Receiving: " << filename << endl;
        }

        // File data
        else if (p.seq == expected) {
            file.write(p.data, p.size);

            ack = p.seq;
            sendto(s, (char*)&ack, sizeof(ack), 0,
                   (sockaddr*)&client, len);

            expected++;

            cout << "\rPackets received: " << expected << flush;
        }

        // Duplicate packet
        else if (p.seq < expected) {
            ack = p.seq;
            sendto(s, (char*)&ack, sizeof(ack), 0,
                   (sockaddr*)&client, len);
        }

        // End
        if (p.seq == -2) {
            ack = -2;

            sendto(s, (char*)&ack, sizeof(ack), 0,
                   (sockaddr*)&client, len);

            file.close();

            cout << "\nFile received successfully!\n";
            cout << "Saved as: received_" << filename << endl;

            break;
        }
    }

    closesocket(s);
    WSACleanup();
}