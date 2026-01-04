==========================================
   SISTEM MANAJEMEN TOKO BUKU - C++
==========================================

DESKRIPSI:
Sistem ini dibuat untuk memenuhi tugas akhir mata kuliah
Algoritma dan Pemrograman. Sistem memiliki fitur lengkap
untuk mengelola toko buku.

FITUR UTAMA:
1. Manajemen Buku (CRUD: Create, Read, Update, Delete)
2. Transaksi Penjualan
3. Laporan dan Statistik
4. Penyimpanan Data ke File

STRUKTUR FOLDER:
BookStore_Project/
├── data/                    # Data disimpan di sini
├── include/                 # File header (.h)
├── src/                     # File sumber (.cpp)
├── compile_run.bat          # Untuk Windows
└── compile_run.sh           # Untuk Linux/Mac

FILE UTAMA:
1. include/buku.h           - Struktur dan deklarasi buku
2. include/transaksi.h      - Struktur dan deklarasi transaksi
3. include/menu.h           - Deklarasi menu
4. src/buku.cpp            - Implementasi fungsi buku
5. src/transaksi.cpp       - Implementasi fungsi transaksi
6. src/menu.cpp            - Implementasi menu
7. src/main.cpp            - Program utama

CARA KOMPILASI:
1. Untuk Windows: Klik double compile_run.bat
2. Untuk Linux/Mac: 
   - Buka terminal di folder proyek
   - chmod +x compile_run.sh
   - ./compile_run.sh

ATAU manual compile:
g++ -std=c++11 -I include src/main.cpp src/buku.cpp src/transaksi.cpp src/menu.cpp -o toko_buku

CARA MENJALANKAN:
1. Setelah kompilasi, jalankan: toko_buku.exe (Windows) atau ./toko_buku (Linux/Mac)
2. Ikuti menu yang muncul di console

DATA CONTOH:
- Program akan membuat 5 buku contoh jika tidak ada data
- Bisa dihapus atau ditambah sesuai kebutuhan

PEMBAGIAN TUGAS TIM:
1. Modul Buku: 3 orang
2. Modul Transaksi: 3 orang  
3. Integrasi & Testing: 1 orang (ketua)

CATATAN:
- Semua kode diberi komentar untuk memudahkan pemahaman
- Cocok untuk pemula yang belajar C++
- Data disimpan di folder "data" dalam format teks

==========================================
          SELAMAT MENGGUNAKAN!
==========================================