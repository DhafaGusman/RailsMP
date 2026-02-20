#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <windows.h>

#pragma comment(lib, "ws2_32.lib")

// PENTING: Ganti nilai ini dengan pointer/address tuas gas yang udah kamu dapet kemarin!
const uintptr_t THROTTLE_ADDRESS = 0x509DEDE8; 

void receiveMessages(SOCKET clientSocket) {
    char buffer[1024];
    while (true) {
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            std::cout << "📡 [Broadcast Server]: " << buffer;
        } else {
            std::cout << "\n❌ Terputus dari server." << std::endl;
            break;
        }
    }
}

int main() {
    // 1. SETUP WINSOCK (Sama seperti sebelumnya)
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(1234);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    // 2. HOOK KE MEMORY GAME TRAINZ
    std::cout << "Mencari proses game Trainz..." << std::endl;
    // Pastikan nama window di bawah ini sama persis dengan judul game saat dibuka
    HWND hwnd = FindWindowA(NULL, "Trainz Railroad Simulator 22"); 
    
    if (hwnd == NULL) {
        std::cerr << "Game tidak ditemukan! Buka gamenya dulu ya." << std::endl;
        WSACleanup();
        return 1;
    }

    DWORD processID;
    GetWindowThreadProcessId(hwnd, &processID);
    HANDLE hProcess = OpenProcess(PROCESS_VM_READ | PROCESS_VM_OPERATION, FALSE, processID);
    
    if (hProcess == NULL) {
        std::cerr << "Gagal membuka memori game. Coba run VSCode/Terminal as Administrator." << std::endl;
        WSACleanup();
        return 1;
    }
    std::cout << "✅ Berhasil hook ke memory Trainz!" << std::endl;

    // 3. CONNECT KE SERVER GOLANG
    if (connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Gagal terhubung ke server." << std::endl;
        CloseHandle(hProcess);
        WSACleanup();
        return 1;
    }
    std::cout << "✅ Terhubung ke server RailsMP!" << std::endl;

    std::thread receiverThread(receiveMessages, clientSocket);
    receiverThread.detach(); 

    // 4. GAME LOOP OTOMATIS
    std::cout << "Memulai sinkronisasi data otomatis..." << std::endl;
    
    while (true) {
        float throttleValue = 0.0f;
        
        // Membaca nilai tuas gas dari dalam game
        ReadProcessMemory(hProcess, (LPCVOID)THROTTLE_ADDRESS, &throttleValue, sizeof(throttleValue), nullptr);

        // Merakit JSON secara otomatis berdasarkan data in-game
        std::string jsonStr = R"({"jenis": "throttle", "nilai": )" + std::to_string(throttleValue) + R"(, "id_pemain": "Dhafa_Masinis", "pesan": ""})" + "\n";
        
        // Tembak datanya ke server Golang
        send(clientSocket, jsonStr.c_str(), jsonStr.length(), 0);

        // Jeda 100ms (10 kali per detik) agar CPU dan jaringan tidak nge-lag
        Sleep(100); 
    }

    // Bersih-bersih (meskipun loop di atas infinite, ini best practice)
    CloseHandle(hProcess);
    closesocket(clientSocket);
    WSACleanup();
    return 0;
}