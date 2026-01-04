// transaksi.h
// Header file untuk modul transaksi

#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "buku.h"  // Include header buku karena butuh data buku

#include <iostream>
#include <string>
#include <vector>
#include <ctime>    // Untuk tanggal dan waktu
#include <iomanip>  // Untuk format output
#include <sstream>  // Untuk stringstream (tambahan)

using namespace std;

// ==================== STRUKTUR DATA TRANSAKSI ====================
// Item dalam satu transaksi (bisa lebih dari satu buku)
struct ItemTransaksi {
    int idBuku;         // ID buku yang dibeli
    string judulBuku;   // Judul buku (untuk tampilan)
    int jumlah;         // Jumlah yang dibeli
    double harga;       // Harga satuan
    double subtotal;    // Harga * jumlah
};

// Struktur untuk satu transaksi
struct Transaksi {
    int id;                  // Nomor transaksi
    string tanggal;         // Tanggal transaksi
    string waktu;           // Waktu transaksi
    string namaPelanggan;   // Nama pembeli
    vector<ItemTransaksi> items;  // List barang yang dibeli
    double total;           // Total harga
    string metodeBayar;     // Cash / Transfer
};

// ==================== VARIABEL GLOBAL ====================
extern vector<Transaksi> daftarTransaksi;  // List semua transaksi
extern int idTransaksiBerikutnya;          // Untuk auto-increment ID transaksi

// ==================== DEKLARASI FUNGSI ====================
void buatTransaksi();           // Membuat transaksi baru
void tampilkanSemuaTransaksi(); // Menampilkan semua transaksi
void cariTransaksi();           // Mencari transaksi
void laporanHarian();           // Menampilkan laporan harian
void simpanTransaksiKeFile();   // Menyimpan transaksi ke file
void muatTransaksiDariFile();   // Membaca transaksi dari file

// Fungsi bantu
string dapatkanTanggalSekarang();  // Mendapatkan tanggal saat ini
string dapatkanWaktuSekarang();    // Mendapatkan waktu saat ini
void tampilkanStruk(Transaksi t);  // Menampilkan struk pembelian

#endif // Akhir dari TRANSAKSI_H