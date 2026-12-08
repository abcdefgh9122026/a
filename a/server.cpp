#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <cmath>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);

    cout << "Server waiting for connection...\n";

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);
    cout << "Client connected!\n";

    char buffer[1024];

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        recv(clientSocket, buffer, sizeof(buffer), 0);

        int choice = atoi(buffer);

        if (choice == 1) {
            send(clientSocket, "Hello from Server!", 19, 0);
        }

        else if (choice == 2) {
    long long fileSize;

    recv(clientSocket, (char*)&fileSize, sizeof(fileSize), 0);

    ofstream file("received.txt", ios::binary);

    long long received = 0;

    while (received < fileSize) {
        int bytes = recv(clientSocket, buffer, sizeof(buffer), 0);

        if (bytes <= 0)
            break;

        file.write(buffer, bytes);
        received += bytes;
    }

    file.close();

    send(clientSocket, "File received!", 15, 0);
}

        else if (choice == 3) {
            recv(clientSocket, buffer, sizeof(buffer), 0);

            double a, b, result;
            char op;

            sscanf(buffer, "%lf %c %lf", &a, &op, &b);

            if (op == '+') result = a + b;
            else if (op == '-') result = a - b;
            else if (op == '*') result = a * b;
            else result = a / b;

            sprintf(buffer, "Result = %.2f", result);
            send(clientSocket, buffer, strlen(buffer), 0);
        }

        else if (choice == 4) {
            recv(clientSocket, buffer, sizeof(buffer), 0);

            int type;
            double angle, result;

            sscanf(buffer, "%d %lf", &type, &angle);

            angle = angle * 3.14159265 / 180;

            if (type == 1)
                result = sin(angle);
            else if (type == 2)
                result = cos(angle);
            else
                result = tan(angle);

            sprintf(buffer, "Result = %.4f", result);
            send(clientSocket, buffer, strlen(buffer), 0);
        }

        else if (choice == 5) {
            break;
        }
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}