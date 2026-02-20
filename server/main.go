package main

import (
	"bufio"
	"encoding/json"
	"fmt"
	"net"
	"os"
	"sync"
)

// PlayerData adalah struktur JSON yang kita harapkan dari C++
type PlayerData struct {
	Jenis    string  `json:"jenis"`
	Nilai    float64 `json:"nilai"`
	IDPemain string  `json:"id_pemain"`
	Pesan    string  `json:"pesan"`
}

var (
	// Daftar klien yang sedang aktif
	clients   = make(map[net.Conn]string)
	clientsMu sync.Mutex // Pengaman agar tidak tabrakan saat ada yang masuk/keluar barengan
)

// Fungsi untuk mengirim data ke SEMUA orang, kecuali si pengirim
func broadcast(sender net.Conn, message []byte) {
	clientsMu.Lock()
	defer clientsMu.Unlock()

	for conn := range clients {
		if conn != sender {
			conn.Write(message)
			conn.Write([]byte("\n"))
		}
	}
}

func handleConnection(conn net.Conn) {
	defer conn.Close()

	// 1. Daftarkan pemain baru ke dalam map
	playerID := conn.RemoteAddr().String()
	clientsMu.Lock()
	clients[conn] = playerID
	clientsMu.Unlock()

	fmt.Printf("✅ Klien bergabung: %s\n", playerID)

	// 2. Baca pesan yang masuk
	scanner := bufio.NewScanner(conn)
	for scanner.Scan() {
		text := scanner.Text()

		// 3. Bedah format JSON-nya
		var data PlayerData
		err := json.Unmarshal([]byte(text), &data)

		if err != nil {
			fmt.Println("⚠️ Format bukan JSON yang valid diabaikan:", text)
			continue
		}

		fmt.Printf("[Data Masuk] Pemain: %s | Tipe: %s | Nilai: %.2f | Pesan: %s\n", data.IDPemain, data.Jenis, data.Nilai, data.Pesan)

		// 4. Pancarkan JSON mentahnya ke klien lain
		broadcast(conn, []byte(text))
	}

	// 5. Hapus pemain dari daftar saat dia keluar
	clientsMu.Lock()
	delete(clients, conn)
	clientsMu.Unlock()
	fmt.Printf("❌ Klien %s terputus.\n", playerID)
}

func main() {
	port := ":1234"
	listener, err := net.Listen("tcp", port)
	if err != nil {
		fmt.Println("Gagal membuka server:", err.Error())
		os.Exit(1)
	}
	defer listener.Close()

	fmt.Println("🚂 Server RailsMP mendengarkan di port", port)

	for {
		conn, err := listener.Accept()
		if err != nil {
			continue
		}
		go handleConnection(conn)
	}
}
