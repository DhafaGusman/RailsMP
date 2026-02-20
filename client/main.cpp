#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "Gagal inisialisasi Winsock." << std::endl;
        return 1;
    }

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Gagal membuat socket." << std::endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(1234);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    std::cout << "Mencoba terhubung ke server Go..." << std::endl;
    if (connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Gagal terhubung ke server." << std::endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "Berhasil terhubung ke server RailsMP!" << std::endl;

    // Terima pesan sambutan dari server
    char buffer[1024] = {0};
    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if (bytesReceived > 0) {
        std::cout << "Server: " << buffer;
    }

    // Loop untuk mengetik dan mengirim pesan terus-menerus
    std::string userInput;
    while (true) {
        std::cout << "Ketik pesan (atau 'quit' untuk keluar): ";
        std::getline(std::cin, userInput);

        if (userInput == "quit") {
            break;
        }

        // Tambahkan newline (\n) agar scanner Golang tahu batasan pesannya
        userInput += "\n"; 
        
        int sendResult = send(clientSocket, userInput.c_str(), userInput.length(), 0);
        if (sendResult == SOCKET_ERROR) {
            std::cerr << "Gagal mengirim pesan, koneksi mungkin terputus." << std::endl;
            break;
        }
    }

    // Bersih-bersih kalau user ngetik 'quit'
    closesocket(clientSocket);
    WSACleanup();
    std::cout << "Koneksi ditutup." << std::endl;
    return 0;
}