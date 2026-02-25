#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) return 1;

    std::string input;
    std::cout << "Target (IP or URL): ";
    std::cin >> input;

    // DNS: Turn name into IP
    addrinfo hints = { 0 }, * res;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(input.c_str(), NULL, &hints, &res) != 0) {
        std::cout << "Invalid address." << std::endl;
        return 1;
    }

    // Get the IP string
    char ip[INET_ADDRSTRLEN];
    sockaddr_in* addr = (sockaddr_in*)res->ai_addr;
    inet_ntop(AF_INET, &(addr->sin_addr), ip, INET_ADDRSTRLEN);

    std::cout << "Scanning: " << ip << std::endl;

    for (int p = 20; p <= 100; p++) {
        // Create socket
        SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

        // Set to non-blocking
        unsigned long m = 1;
        ioctlsocket(s, FIONBIO, &m);

        // Set target
        sockaddr_in t;
        t.sin_family = AF_INET;
        t.sin_port = htons(p);
        t.sin_addr = addr->sin_addr;

        // Try connect
        connect(s, (struct sockaddr*)&t, sizeof(t));

        // Wait 0.2 seconds
        fd_set f;
        FD_ZERO(&f);
        FD_SET(s, &f);
        timeval tv = { 0, 200000 };

        // Check if open
        if (select(0, NULL, &f, NULL, &tv) > 0) {
            std::cout << "Port " << p << " is OPEN" << std::endl;
        }

        closesocket(s);
    }

    freeaddrinfo(res);
    WSACleanup();
    std::cout << "Done." << std::endl;
    system("pause");
    return 0;
}