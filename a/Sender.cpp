#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {

    WSADATA wsa;
    SOCKET sender = INVALID_SOCKET;
    sockaddr_in server{};

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed.\n";
        return 1;
    }

    int choice;
    string ip;
    string message;
    int port;

    cout << "=====================================\n";
    cout << "      CUSTOM PACKET GENERATOR\n";
    cout << "=====================================\n";
    cout << "1. UDP\n";
    cout << "2. TCP\n";
    cout << "Select protocol: ";
    cin >> choice;

    if (choice != 1 && choice != 2) {
        cout << "Invalid choice.\n";
        WSACleanup();
        return 1;
    }

    cout << "Enter destination IP: ";
    cin >> ip;

    cout << "Enter destination port: ";
    cin >> port;

    if (port < 1 || port > 65535) {
        cout << "Invalid port number.\n";
        WSACleanup();
        return 1;
    }

    cin.ignore();

    server.sin_family = AF_INET;
    server.sin_port = htons(static_cast<u_short>(port));

    server.sin_addr.s_addr = inet_addr(ip.c_str());

    if (server.sin_addr.s_addr == INADDR_NONE &&
        ip != "255.255.255.255") {

        cout << "Invalid IP address.\n";
        WSACleanup();
        return 1;
    }

    int socketType;

    if (choice == 1)
        socketType = SOCK_DGRAM;      // UDP
    else
        socketType = SOCK_STREAM;     // TCP

    sender = socket(AF_INET, socketType, 0);

    if (sender == INVALID_SOCKET) {
        cout << "Socket creation failed.\n";
        cout << "Error code: " << WSAGetLastError() << "\n";

        WSACleanup();
        return 1;
    }

    if (choice == 2) {

        cout << "\nConnecting to server...\n";

        if (connect(
                sender,
                reinterpret_cast<sockaddr*>(&server),
                sizeof(server)
            ) == SOCKET_ERROR) {

            cout << "TCP connection failed.\n";
            cout << "Make sure the TCP receiver is running on port "
                 << port << ".\n";
            cout << "Error code: " << WSAGetLastError() << "\n";

            closesocket(sender);
            WSACleanup();
            return 1;
        }

        cout << "TCP connection established successfully!\n";
    }

    cout << "\n=====================================\n";
    cout << "Protocol       : "
         << (choice == 1 ? "UDP" : "TCP") << "\n";
    cout << "Destination IP : " << ip << "\n";
    cout << "Destination Port: " << port << "\n";
    cout << "=====================================\n";

    cout << "\nEnter messages to send.\n";
    cout << "Type 'exit' to stop.\n";

    while (true) {

        cout << "\nMessage: ";
        getline(cin, message);

        if (message == "exit")
            break;

        if (message.empty()) {
            cout << "Message cannot be empty.\n";
            continue;
        }

        int sent;


        if (choice == 1) {

            sent = sendto(
                sender,
                message.c_str(),
                static_cast<int>(message.length()),
                0,
                reinterpret_cast<sockaddr*>(&server),
                sizeof(server)
            );
        }

        else {

            sent = send(
                sender,
                message.c_str(),
                static_cast<int>(message.length()),
                0
            );
        }

        if (sent == SOCKET_ERROR) {

            cout << "\nSending failed.\n";
            cout << "Error code: " << WSAGetLastError() << "\n";

            break;
        }

        cout << "\n---------- PACKET SENT ----------\n";
        cout << "Protocol        : "
             << (choice == 1 ? "UDP" : "TCP") << "\n";
        cout << "Destination IP  : " << ip << "\n";
        cout << "Destination Port: " << port << "\n";
        cout << "Payload         : " << message << "\n";
        cout << "Payload Size    : " << sent << " bytes\n";
        cout << "---------------------------------\n";
    }

    if (choice == 2) {
        shutdown(sender, SD_SEND);
    }

    closesocket(sender);
    WSACleanup();

    cout << "\nConnection closed.\n";

    return 0;
}