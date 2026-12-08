
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {
    WSADATA wsa;
    SOCKET receiver;
    sockaddr_in server{}, client{};

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed.\n";
        return 1;
    }

    receiver = socket(AF_INET, SOCK_DGRAM, 0);

    if (receiver == INVALID_SOCKET) {
        cout << "Socket creation failed.\n";
        WSACleanup();
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = htonl(INADDR_ANY);
    server.sin_port = htons(5000);

    if (bind(receiver, (sockaddr*)&server, sizeof(server))
        == SOCKET_ERROR) {
        cout << "Bind failed. Port 5000 may already be in use.\n";
        closesocket(receiver);
        WSACleanup();
        return 1;
    }

    cout << "UDP Receiver listening on port 5000...\n";
    cout << "Press Ctrl+C to stop.\n\n";

    char buffer[4096];

    while (true) {
        int clientLen = sizeof(client);

        int bytes = recvfrom(
            receiver,
            buffer,
            sizeof(buffer),
            0,
            (sockaddr*)&client,
            &clientLen
        );

        if (bytes == SOCKET_ERROR) {
            cout << "Receive failed: " << WSAGetLastError() << '\n';
            break;
        }

        string message(buffer, bytes);

        cout << "----- UDP Packet Received -----\n";
        cout << "Sender IP   : "
             << inet_ntoa(client.sin_addr) << '\n';
        cout << "Sender Port : "
             << ntohs(client.sin_port) << '\n';
        cout << "Message     : " << message << '\n';
        cout << "Payload Size: " << bytes << " bytes\n\n";
    }

    closesocket(receiver);
    WSACleanup();
    return 0;
}
