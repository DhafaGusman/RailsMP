#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

// Beri tahu linker untuk menyertakan library ws2_32
#pragma comment(lib, "ws2_32.lib")

int main() {
    // 1. Inisialisasi Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "Gagal inisialisasi Winsock." << std::endl;
        return 1;
    }

    // 2. Membuat Socket TCP
    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Gagal membuat socket." << std::endl;
        WSACleanup();
        return 1;
    }

    // 3. Setup Alamat Server (Localhost, Port 1234)
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(1234); // Port server Go kamu
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    // 4. Mencoba Connect ke Server
    std::cout << "Mencoba terhubung ke server Go..." << std::endl;
    if (connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Gagal terhubung ke server. Pastikan server Go sudah menyala!" << std::endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "Berhasil terhubung ke server!" << std::endl;

    // 5. Menerima Pesan "Handshake" dari Server Go
    char buffer[1024] = {0};
    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if (bytesReceived > 0) {
        std::cout << "Pesan dari server: " << buffer << std::endl;
    }

    // 6. Bersih-bersih dan Tutup
    closesocket(clientSocket);
    WSACleanup();

    std::cout << "Koneksi ditutup. Tekan Enter untuk keluar..." << std::endl;
    std::cin.get();

    return 0;
}