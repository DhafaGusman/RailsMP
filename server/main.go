package main

import (
	"fmt"
	"net"
	"os"
)

func main() {
	// Tentukan port untuk server
	port := ":1234"

	// Membuka listener di protokol TCP
	listener, err := net.Listen("tcp", port)
	if err != nil {
		fmt.Println("Gagal membuka server:", err.Error())
		os.Exit(1)
	}
	// Menutup listener saat program berhenti
	defer listener.Close()

	fmt.Println("Server Trainz Multiplayer hidup dan mendengarkan di port", port)

	// Looping terus-menerus untuk menunggu klien yang datang
	for {
		conn, err := listener.Accept()
		if err != nil {
			fmt.Println("Error menerima koneksi:", err.Error())
			continue
		}

		// Jika ada yang terhubung, cetak pesan ini
		fmt.Printf("Klien baru terhubung dari alamat: %s\n", conn.RemoteAddr().String())

		// Kirim pesan balasan (handshake) ke klien
		conn.Write([]byte("Selamat datang di Server Trainz!\n"))

		// Putus koneksi untuk tes awal ini (nanti kita buat agar terus terhubung)
		conn.Close()
	}
}
