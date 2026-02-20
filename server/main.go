package main

import (
	"bufio"
	"fmt"
	"net"
	"os"
)

// Fungsi ini akan berjalan terpisah untuk setiap pemain yang terhubung
func handleConnection(conn net.Conn) {
	// Pastikan koneksi ditutup kalau fungsi ini selesai/error
	defer conn.Close()

	fmt.Printf("✅ Klien terhubung dari: %s\n", conn.RemoteAddr().String())
	conn.Write([]byte("Selamat datang di Server RailsMP!\n"))

	// Loop untuk terus mendengarkan pesan dari klien ini
	scanner := bufio.NewScanner(conn)
	for scanner.Scan() {
		text := scanner.Text()
		fmt.Printf("[Pesan dari %s]: %s\n", conn.RemoteAddr().String(), text)
	}

	if err := scanner.Err(); err != nil {
		fmt.Println("Error membaca dari klien:", err)
	}
	fmt.Printf("❌ Klien %s terputus.\n", conn.RemoteAddr().String())
}

func main() {
	port := ":1234"
	listener, err := net.Listen("tcp", port)
	if err != nil {
		fmt.Println("Gagal membuka server:", err.Error())
		os.Exit(1)
	}
	defer listener.Close()

	fmt.Println("🚂 Server RailsMP hidup dan mendengarkan di port", port)

	// Looping utama server untuk menerima siapapun yang ngetuk pintu
	for {
		conn, err := listener.Accept()
		if err != nil {
			fmt.Println("Error menerima koneksi:", err.Error())
			continue
		}

		// Gunakan 'go' (Goroutine) untuk melempar klien ke proses background
		go handleConnection(conn)
	}
}
