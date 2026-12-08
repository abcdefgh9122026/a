
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {
    WSADATA wsa;
    SOCKET serverSocket, clientSocket;
    sockaddr_in server{};

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed.\n";
        return 1;
    }

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == INVALID_SOCKET) {
        cout << "Socket creation failed.\n";
        WSACleanup();
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = htonl(INADDR_ANY);
    server.sin_port = htons(5001);

    if (bind(serverSocket, (sockaddr*)&server, sizeof(server))
        == SOCKET_ERROR) {
        cout << "Bind failed. Port 5001 may already be in use.\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        cout << "Listen failed.\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "TCP Receiver listening on port 5001...\n";
    cout << "Press Ctrl+C to stop.\n\n";

    char buffer[4096];

    while (true) {
        sockaddr_in client{};
        int clientLen = sizeof(client);

        clientSocket = accept(
            serverSocket,
            (sockaddr*)&client,
            &clientLen
        );

        if (clientSocket == INVALID_SOCKET) {
            cout << "Accept failed: " << WSAGetLastError() << '\n';
            break;
        }

        cout << "Client connected: "
             << inet_ntoa(client.sin_addr) << ':'
             << ntohs(client.sin_port) << '\n';

        int bytes;

        while ((bytes = recv(
            clientSocket, buffer, sizeof(buffer), 0
        )) > 0) {
            string message(buffer, bytes);

            cout << "----- TCP Data Received -----\n";
            cout << "Message      : " << message << '\n';
            cout << "Bytes Received: " << bytes << "\n\n";
        }

        if (bytes == SOCKET_ERROR) {
            cout << "Receive error: " << WSAGetLastError() << '\n';
        }

        cout << "Client disconnected.\n\n";
        closesocket(clientSocket);
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}
