// buku.h
// Header file untuk modul manajemen buku
// Berisi deklarasi struktur dan fungsi

#ifndef BUKU_H  // Mencegah include berkali-kali
#define BUKU_H

#include <iostream>   // Untuk input/output
#include <string>     // Untuk tipe data string
#include <vector>     // Untuk array dinamis
#include <fstream>    // Untuk operasi file
#include <iomanip>    // Untuk format output (tambahan)


using namespace std;  // Agar tidak perlu mengetik std::

// ==================== STRUKTUR DATA BUKU ====================
// Struktur untuk menyimpan data satu buku
struct Buku {
    int id;            // Nomor ID buku (unik)
    string judul;      // Judul buku
    string penulis;    // Nama pengarang
    string penerbit;   // Nama penerbit
    int tahun;         // Tahun terbit
    double harga;      // Harga buku
    int stok;          // Jumlah stok tersedia
};

// ==================== VARIABEL GLOBAL ====================
// Deklarasi variabel yang digunakan di seluruh program
extern vector<Buku> daftarBuku;  // List semua buku (di-definisi di buku.cpp)
extern int idBerikutnya;         // Untuk auto-increment ID buku

// ==================== DEKLARASI FUNGSI ====================
// Fungsi untuk manajemen buku
void tambahBuku();                // Menambah buku baru
void tampilkanSemuaBuku();        // Menampilkan semua buku
void cariBuku();                  // Mencari buku
void updateStokBuku();            // Mengupdate stok buku
void hapusBuku();                 // Menghapus buku
void simpanBukuKeFile();          // Menyimpan data ke file
void muatBukuDariFile();          // Membaca data dari file

// Fungsi bantu (helper functions)
void tampilkanHeader(string judul);   // Menampilkan header
void tekanEnterUntukLanjut();         // Pause program
void clearScreen();                   // Membersihkan layar

#endif // Akhir dari BUKU_H