#include <iostream>
#include <fstream>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(
        AF_INET,
        SOCK_STREAM,
        0
    );

    sockaddr_in serverAddr{};

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);

    // Server IP
    serverAddr.sin_addr.s_addr =
        inet_addr("127.0.0.1");

    connect(
        sock,
        (sockaddr*)&serverAddr,
        sizeof(serverAddr)
    );

    cout << "Connected to server!\n";

    char buffer[1024];

    while (true) {

        cout << "\n1. Say Hello";
        cout << "\n2. File Transfer";
        cout << "\n3. Arithmetic Calculator";
        cout << "\n4. Trigonometry Calculator";
        cout << "\n5. Exit";

        cout << "\nEnter choice: ";

        int choice;
        cin >> choice;

        // Send choice
        sprintf(buffer, "%d", choice);

        send(
            sock,
            buffer,
            strlen(buffer),
            0
        );

        // 1. Hello
        if (choice == 1) {

            recv(
                sock,
                buffer,
                sizeof(buffer),
                0
            );

            cout << "Server: "
                 << buffer << endl;
        }

        // 2. File Transfer
        else if (choice == 2) {

            string filename;

            cout << "Enter file name: ";
            cin >> filename;

            ifstream file(
                filename,
                ios::binary | ios::ate
            );

            if (!file) {

                cout << "File not found!\n";
                continue;
            }

            long long fileSize =
                file.tellg();

            file.seekg(0);

            // Send file size
            send(
                sock,
                (char*)&fileSize,
                sizeof(fileSize),
                0
            );

            int bytes;

            while (
                (bytes =
                    file.read(
                        buffer,
                        sizeof(buffer)
                    ).gcount()) > 0
            ) {

                send(
                    sock,
                    buffer,
                    bytes,
                    0
                );
            }

            file.close();

            recv(
                sock,
                buffer,
                sizeof(buffer),
                0
            );

            cout << "Server: "
                 << buffer << endl;
        }

        // 3. Arithmetic
        else if (choice == 3) {

            double a, b;
            char op;

            cout << "Enter expression "
                 << "(e.g. 10 + 5): ";

            cin >> a >> op >> b;

            sprintf(
                buffer,
                "%.2f %c %.2f",
                a, op, b
            );

            send(
                sock,
                buffer,
                strlen(buffer),
                0
            );

            recv(
                sock,
                buffer,
                sizeof(buffer),
                0
            );

            cout << "Server: "
                 << buffer << endl;
        }

        // 4. Trigonometry
        else if (choice == 4) {

            int type;
            double angle;

            cout << "\n1. sin";
            cout << "\n2. cos";
            cout << "\n3. tan";

            cout << "\nEnter choice: ";
            cin >> type;

            cout << "Enter angle: ";
            cin >> angle;

            sprintf(
                buffer,
                "%d %.2f",
                type,
                angle
            );

            send(
                sock,
                buffer,
                strlen(buffer),
                0
            );

            recv(
                sock,
                buffer,
                sizeof(buffer),
                0
            );

            cout << "Server: "
                 << buffer << endl;
        }

        // 5. Exit
        else if (choice == 5) {
            break;
        }
    }

    closesocket(sock);

    WSACleanup();

    return 0;
}