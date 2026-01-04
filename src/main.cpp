// main.cpp
// Program utama Sistem Manajemen Toko Buku
// File ini menghubungkan semua modul dan menjadi titik mulai program

#include "../include/menu.h"  // Include header menu
#include "../include/buku.h"  // Include header buku
#include "../include/transaksi.h"  // Include header transaksi

#include <iostream>
#include <ctime>
#include <iomanip>

using namespace std;

// ==================== FUNGSI TAMPILKAN INFORMASI PROGRAM ====================

void tampilkanInformasiProgram() {
    // Menampilkan informasi tentang program
    
    clearScreen();
    
    cout << "==========================================" << endl;
    cout << "   SISTEM MANAJEMEN TOKO BUKU       " << endl;
    cout << "==========================================" << endl;
    cout << "Versi     : 1.0" << endl;
    cout << "Dibuat oleh: Tim 8 Projek Algoritma & Pemrograman" << endl;
    cout << "Anggota   : 7 Orang" << endl;
    cout << "Mata Kuliah: Algoritma dan Pemrograman" << endl;
    
    // Tampilkan tanggal dan waktu saat ini
    time_t sekarang = time(0);
    char* waktuString = ctime(&sekarang);
    cout << "Tanggal   : " << waktuString;
    
    cout << "==========================================" << endl;
    cout << "FITUR UTAMA:" << endl;
    cout << "1. Manajemen Buku (CRUD)" << endl;
    cout << "2. Transaksi Penjualan" << endl;
    cout << "3. Laporan dan Statistik" << endl;
    cout << "4. Penyimpanan Data ke File" << endl;
    cout << "==========================================" << endl;
}

// ==================== FUNGSI INISIALISASI DATA CONTOH ====================

void inisialisasiDataContoh() {
    // Fungsi untuk membuat data contoh (dummy data)
    // Berguna untuk testing jika tidak ada data di file
    
    cout << "\nMembuat data contoh untuk testing..." << endl;
    
    // Tambahkan beberapa buku contoh
    Buku buku1;
    buku1.id = 1;
    buku1.judul = "Harry Potter dan Batu Bertuah";
    buku1.penulis = "J.K. Rowling";
    buku1.penerbit = "Gramedia";
    buku1.tahun = 1997;
    buku1.harga = 125000;
    buku1.stok = 10;
    daftarBuku.push_back(buku1);
    
    Buku buku2;
    buku2.id = 2;
    buku2.judul = "Laskar Pelangi";
    buku2.penulis = "Andrea Hirata";
    buku2.penerbit = "Bentang Pustaka";
    buku2.tahun = 2005;
    buku2.harga = 85000;
    buku2.stok = 15;
    daftarBuku.push_back(buku2);
    
    Buku buku3;
    buku3.id = 3;
    buku3.judul = "Bumi Manusia";
    buku3.penulis = "Pramoedya Ananta Toer";
    buku3.penerbit = "Hasta Mitra";
    buku3.tahun = 1980;
    buku3.harga = 95000;
    buku3.stok = 8;
    daftarBuku.push_back(buku3);
    
    Buku buku4;
    buku4.id = 4;
    buku4.judul = "Dilan 1990";
    buku4.penulis = "Pidi Baiq";
    buku4.penerbit = "Pastel Books";
    buku4.tahun = 2014;
    buku4.harga = 75000;
    buku4.stok = 20;
    daftarBuku.push_back(buku4);
    
    Buku buku5;
    buku5.id = 5;
    buku5.judul = "The Hobbit";
    buku5.penulis = "J.R.R. Tolkien";
    buku5.penerbit = "Allen & Unwin";
    buku5.tahun = 1937;
    buku5.harga = 110000;
    buku5.stok = 5;
    daftarBuku.push_back(buku5);
    
    // Update ID berikutnya
    idBerikutnya = 6;
    
    cout << "" << daftarBuku.size() << " buku contoh berhasil ditambahkan." << endl;
    cout << "Buku tersedia untuk testing transaksi." << endl;
}

// ==================== FUNGSI MAIN - TITIK MULAI PROGRAM ====================

int main() {
    // Fungsi main() adalah fungsi utama yang pertama kali dieksekusi
    // ketika program dijalankan
    
    // Tampilkan informasi program
    tampilkanInformasiProgram();
    
    // Muat data dari file (jika ada)
    cout << "\nMemuat data dari file..." << endl;
    muatBukuDariFile();
    muatTransaksiDariFile();
    
    // Jika tidak ada data, buat data contoh
    if (daftarBuku.empty()) {
        inisialisasiDataContoh();
    }
    
    cout << "\nSistem siap digunakan!" << endl;
    cout << "Statistik awal:" << endl;
    cout << "• Buku       : " << daftarBuku.size() << " judul" << endl;
    cout << "• Transaksi  : " << daftarTransaksi.size() << " transaksi" << endl;
    
    cout << "\nTekan Enter untuk masuk ke menu utama...";
    cin.ignore();
    cin.get();
    
    // Jalankan menu utama
    menuUtama();
    
    // ==================== BAGIAN AKHIR PROGRAM ====================
    // Bagian ini dieksekusi ketika user memilih keluar dari menu utama
    
    // Simpan data sebelum keluar
    cout << "\nMenyimpan data ke file..." << endl;
    simpanBukuKeFile();
    simpanTransaksiKeFile();
    
    // Tampilkan pesan penutup
    cout << "\n==========================================" << endl;
    cout << "         PROGRAM TELAH BERAKHIR" << endl;
    cout << "==========================================" << endl;
    cout << "Data telah disimpan dengan aman." << endl;
    cout << "Terima kasih telah menggunakan sistem kami!" << endl;
    cout << "==========================================" << endl;
    
    // Tunggu sebentar sebelum program benar-benar berakhir
    cout << "\nTekan Enter untuk menutup program...";
    cin.ignore();
    cin.get();
    
    return 0;  // Program berakhir dengan sukses
}