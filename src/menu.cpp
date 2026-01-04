// menu.cpp
// Implementasi fungsi-fungsi menu

#include "../include/menu.h"
#include "../include/buku.h"
#include "../include/transaksi.h"
#include <iomanip>  // Tambahkan ini

// ==================== FUNGSI MENU MANAJEMEN BUKU ====================

void menuManajemenBuku() {
    // Menu untuk mengelola data buku
    
    int pilihan;
    
    do {
        // Tampilkan header dan pilihan menu
        tampilkanHeader("MANAJEMEN BUKU");
        
        cout << "MENU BUKU - TOKO BUKU C++" << endl;
        cout << "1. Tambah Buku Baru" << endl;
        cout << "2. Lihat Semua Buku" << endl;
        cout << "3. Cari Buku" << endl;
        cout << "4. Update Stok Buku" << endl;
        cout << "5. Hapus Buku" << endl;
        cout << "6. Simpan Data Buku ke File" << endl;
        cout << "7. Muat Data Buku dari File" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "==========================================" << endl;
        cout << "Pilihan Anda: ";
        
        // Input pilihan dengan validasi
        if (!(cin >> pilihan)) {
            // Jika input bukan angka
            cin.clear();  // Reset state error
            cin.ignore(1000, '\n');  // Buang input yang salah
            pilihan = -1;  // Set pilihan tidak valid
        }
        
        // Proses pilihan user
        switch (pilihan) {
            case 1:
                tambahBuku();  // Panggil fungsi tambah buku
                break;
                
            case 2:
                tampilkanSemuaBuku();  // Panggil fungsi tampilkan buku
                break;
                
            case 3:
                cariBuku();  // Panggil fungsi cari buku
                break;
                
            case 4:
                updateStokBuku();  // Panggil fungsi update stok
                break;
                
            case 5:
                hapusBuku();  // Panggil fungsi hapus buku
                break;
                
            case 6:
                // Simpan data buku ke file
                tampilkanHeader("SIMPAN DATA BUKU");
                simpanBukuKeFile();
                tekanEnterUntukLanjut();
                break;
                
            case 7:
                // Muat data buku dari file
                tampilkanHeader("MUAT DATA BUKU");
                muatBukuDariFile();
                tekanEnterUntukLanjut();
                break;
                
            case 0:
                // Kembali ke menu utama
                cout << "Kembali ke menu utama..." << endl;
                break;
                
            default:
                // Pilihan tidak valid
                cout << "Pilihan tidak valid! Silakan coba lagi." << endl;
                tekanEnterUntukLanjut();
        }
        
    } while (pilihan != 0);  // Ulangi sampai user memilih 0 (kembali)
}

// ==================== FUNGSI MENU TRANSAKSI ====================

void menuTransaksi() {
    // Menu untuk transaksi penjualan
    
    int pilihan;
    
    do {
        tampilkanHeader("MANAJEMEN TRANSAKSI");
        
        cout << "MENU TRANSAKSI - TOKO BUKU C++" << endl;
        cout << "1. Transaksi Penjualan Baru" << endl;
        cout << "2. Lihat Semua Transaksi" << endl;
        cout << "3. Cari Transaksi" << endl;
        cout << "4. Laporan Harian" << endl;
        cout << "5. Simpan Data Transaksi ke File" << endl;
        cout << "6. Muat Data Transaksi dari File" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "==========================================" << endl;
        cout << "Pilihan Anda: ";
        
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = -1;
        }
        
        switch (pilihan) {
            case 1:
                buatTransaksi();  // Buat transaksi baru
                break;
                
            case 2:
                tampilkanSemuaTransaksi();  // Lihat semua transaksi
                break;
                
            case 3:
                cariTransaksi();  // Cari transaksi
                break;
                
            case 4:
                laporanHarian();  // Lihat laporan harian
                break;
                
            case 5:
                // Simpan data transaksi
                tampilkanHeader("SIMPAN DATA TRANSAKSI");
                simpanTransaksiKeFile();
                tekanEnterUntukLanjut();
                break;
                
            case 6:
                // Muat data transaksi
                tampilkanHeader("MUAT DATA TRANSAKSI");
                muatTransaksiDariFile();
                tekanEnterUntukLanjut();
                break;
                
            case 0:
                cout << "Kembali ke menu utama..." << endl;
                break;
                
            default:
                cout << "Pilihan tidak valid! Silakan coba lagi." << endl;
                tekanEnterUntukLanjut();
        }
        
    } while (pilihan != 0);
}

// ==================== FUNGSI MENU LAPORAN ====================

void menuLaporan() {
    // Menu untuk melihat berbagai laporan
    
    int pilihan;
    
    do {
        tampilkanHeader("MENU LAPORAN");
        
        cout << "LAPORAN - TOKO BUKU C++" << endl;
        cout << "1. Laporan Buku" << endl;
        cout << "2. Laporan Transaksi" << endl;
        cout << "3. Laporan Harian" << endl;
        cout << "4. Statistik Toko" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "==========================================" << endl;
        cout << "Pilihan Anda: ";
        
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = -1;
        }
        
        switch (pilihan) {
            case 1:
                // Tampilkan laporan buku
                tampilkanSemuaBuku();
                break;
                
            case 2:
                // Tampilkan laporan transaksi
                tampilkanSemuaTransaksi();
                break;
                
            case 3:
                // Tampilkan laporan harian
                laporanHarian();
                break;
                
            case 4: {
                // PERBAIKAN: Gunakan scope {} untuk case 4
                // Tampilkan statistik toko
                tampilkanHeader("STATISTIK TOKO");
                
                cout << "STATISTIK TOKO BUKU C++" << endl;
                cout << "==========================================" << endl;
                cout << "DATA BUKU:" << endl;
                cout << "• Jumlah judul buku  : " << daftarBuku.size() << endl;
                
                // Hitung total stok semua buku
                int totalStok = 0;
                double totalNilaiStok = 0;
                for (const Buku& buku : daftarBuku) {
                    totalStok += buku.stok;
                    totalNilaiStok += buku.harga * buku.stok;
                }
                
                cout << "• Total stok buku    : " << totalStok << " buku" << endl;
                cout << "• Total nilai stok   : Rp " << fixed << setprecision(2) << totalNilaiStok << endl;
                
                cout << "\nDATA TRANSAKSI:" << endl;
                cout << "• Jumlah transaksi   : " << daftarTransaksi.size() << endl;
                
                // Hitung total pendapatan
                double totalPendapatan = 0;
                int totalBukuTerjual = 0;
                for (const Transaksi& trans : daftarTransaksi) {
                    totalPendapatan += trans.total;
                    for (const ItemTransaksi& item : trans.items) {
                        totalBukuTerjual += item.jumlah;
                    }
                }
                
                cout << "• Total buku terjual : " << totalBukuTerjual << " buku" << endl;
                cout << "• Total pendapatan   : Rp " << fixed << setprecision(2) << totalPendapatan << endl;
                
                // Hitung rata-rata transaksi
                if (daftarTransaksi.size() > 0) {
                    cout << "• Rata-rata transaksi: Rp " << fixed << setprecision(2) 
                         << (totalPendapatan / daftarTransaksi.size()) << endl;
                }
                
                cout << "\nPERINGATAN:" << endl;
                // Cek buku dengan stok rendah
                int bukuStokRendah = 0;
                for (const Buku& buku : daftarBuku) {
                    if (buku.stok < 5) {
                        bukuStokRendah++;
                    }
                }
                
                if (bukuStokRendah > 0) {
                    cout << "• Ada " << bukuStokRendah << " buku dengan stok kurang dari 5" << endl;
                } else {
                    cout << "• Semua stok buku aman" << endl;
                }
                
                tekanEnterUntukLanjut();
                break;
            }  // Akhir dari case 4 (dengan scope {})
                
            case 0:
                cout << "Kembali ke menu utama..." << endl;
                break;
                
            default:
                cout << "Pilihan tidak valid! Silakan coba lagi." << endl;
                tekanEnterUntukLanjut();
        }
        
    } while (pilihan != 0);
}

// ==================== FUNGSI MENU UTAMA ====================

void menuUtama() {
    // Menu utama program - titik awal aplikasi
    
    int pilihan;
    
    do {
        // Tampilkan header dan menu utama
        tampilkanHeader("SISTEM MANAJEMEN TOKO BUKU - C++");
        
        cout << "SELAMAT DATANG DI TOKO BUKU C++" << endl;
        cout << "==========================================" << endl;
        cout << "1. Manajemen Buku" << endl;
        cout << "2. Transaksi Penjualan" << endl;
        cout << "3. Laporan" << endl;
        cout << "4. Simpan Semua Data ke File" << endl;
        cout << "5. Muat Semua Data dari File" << endl;
        cout << "0. Keluar dari Program" << endl;
        cout << "==========================================" << endl;
        cout << "Pilihan Anda: ";
        
        // Input pilihan dengan validasi
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = -1;
        }
        
        // Proses pilihan user
        switch (pilihan) {
            case 1:
                // Buka menu manajemen buku
                menuManajemenBuku();
                break;
                
            case 2:
                // Buka menu transaksi
                menuTransaksi();
                break;
                
            case 3:
                // Buka menu laporan
                menuLaporan();
                break;
                
            case 4:
                // Simpan semua data ke file
                tampilkanHeader("SIMPAN SEMUA DATA");
                simpanBukuKeFile();
                simpanTransaksiKeFile();
                cout << "Semua data berhasil disimpan!" << endl;
                cout << "Data buku     : data/buku.txt" << endl;
                cout << "Data transaksi: data/transaksi.txt" << endl;
                tekanEnterUntukLanjut();
                break;
                
            case 5:
                // Muat semua data dari file
                tampilkanHeader("MUAT SEMUA DATA");
                muatBukuDariFile();
                muatTransaksiDariFile();
                cout << "Semua data berhasil dimuat!" << endl;
                tekanEnterUntukLanjut();
                break;
                
            case 0:
                // Keluar dari program
                cout << "\n==========================================" << endl;
                cout << "     TERIMA KASIH TELAH MENGGUNAKAN" << endl;
                cout << "      SISTEM MANAJEMEN TOKO BUKU" << endl;
                cout << "==========================================" << endl;
                break;
                
            default:
                // Pilihan tidak valid
                cout << "Pilihan tidak valid! Silakan coba lagi." << endl;
                cout << "Pilihan harus antara 0 sampai 5." << endl;
                tekanEnterUntukLanjut();
        }
        
    } while (pilihan != 0);  // Ulangi sampai user memilih 0 (keluar)
}