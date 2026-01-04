// transaksi.cpp
// Implementasi fungsi-fungsi untuk transaksi

#include "../include/transaksi.h"
#include <sstream>  // Tambahkan ini untuk stringstream
#include <iomanip>   // Tambahkan ini untuk setw, setfill

// ==================== DEFINISI VARIABEL GLOBAL ====================
vector<Transaksi> daftarTransaksi;
int idTransaksiBerikutnya = 1001;  // ID transaksi mulai dari 1001

// ==================== FUNGSI BANTU ====================

string dapatkanTanggalSekarang() {
    // Mendapatkan tanggal saat ini dalam format DD-MM-YYYY
    
    time_t sekarang = time(0);      // Waktu saat ini
    tm* waktuLokal = localtime(&sekarang);  // Konversi ke format lokal
    
    // Format: DD-MM-YYYY
    stringstream ss;
    ss << setw(2) << setfill('0') << waktuLokal->tm_mday << "-"
       << setw(2) << setfill('0') << (waktuLokal->tm_mon + 1) << "-"
       << (waktuLokal->tm_year + 1900);
    
    return ss.str();
}

string dapatkanWaktuSekarang() {
    // Mendapatkan waktu saat ini dalam format HH:MM:SS
    
    time_t sekarang = time(0);
    tm* waktuLokal = localtime(&sekarang);
    
    stringstream ss;
    ss << setw(2) << setfill('0') << waktuLokal->tm_hour << ":"
       << setw(2) << setfill('0') << waktuLokal->tm_min << ":"
       << setw(2) << setfill('0') << waktuLokal->tm_sec;
    
    return ss.str();
}

// ==================== FUNGSI UTAMA TRANSAKSI ====================

void buatTransaksi() {
    tampilkanHeader("TRANSAKSI PENJUALAN BARU");
    
    // Cek apakah ada buku tersedia
    if (daftarBuku.empty()) {
        cout << "Tidak ada buku tersedia untuk dijual." << endl;
        tekanEnterUntukLanjut();
        return;
    }
    
    // Buat transaksi baru
    Transaksi transaksiBaru;
    transaksiBaru.id = idTransaksiBerikutnya++;
    transaksiBaru.tanggal = dapatkanTanggalSekarang();
    transaksiBaru.waktu = dapatkanWaktuSekarang();
    
    cout << "No. Transaksi: TRX-" << transaksiBaru.id << endl;
    cout << "Tanggal     : " << transaksiBaru.tanggal << endl;
    cout << "Waktu       : " << transaksiBaru.waktu << endl;
    cout << "==========================================" << endl;
    
    // Input nama pelanggan
    cout << "Nama Pelanggan: ";
    cin.ignore();
    getline(cin, transaksiBaru.namaPelanggan);
    
    if (transaksiBaru.namaPelanggan.empty()) {
        transaksiBaru.namaPelanggan = "Pelanggan";
    }
    
    // Proses pembelian buku
    char beliLagi = 'Y';
    vector<ItemTransaksi> keranjang;
    
    while (toupper(beliLagi) == 'Y') {
        // Tampilkan buku yang tersedia
        cout << "\nBUKU YANG TERSEDIA:" << endl;
        cout << "========================================" << endl;
        
        bool adaBukuTersedia = false;
        for (const Buku& buku : daftarBuku) {
            if (buku.stok > 0) {
                cout << "ID: " << buku.id << " | " 
                     << buku.judul << " | Rp " << buku.harga 
                     << " | Stok: " << buku.stok << endl;
                adaBukuTersedia = true;
            }
        }
        
        if (!adaBukuTersedia) {
            cout << "Semua stok buku habis!" << endl;
            break;
        }
        
        // Pilih buku
        int idBuku;
        cout << "\nMasukkan ID Buku yang ingin dibeli: ";
        cin >> idBuku;
        
        // Cari buku berdasarkan ID
        Buku* bukuDipilih = nullptr;
        for (Buku& buku : daftarBuku) {
            if (buku.id == idBuku) {
                bukuDipilih = &buku;
                break;
            }
        }
        
        if (bukuDipilih == nullptr) {
            cout << "Buku tidak ditemukan!" << endl;
            cout << "\nBeli buku lain? (Y/N): ";
            cin >> beliLagi;
            continue;
        }
        
        if (bukuDipilih->stok <= 0) {
            cout << "Stok buku '" << bukuDipilih->judul << "' habis!" << endl;
            cout << "\nBeli buku lain? (Y/N): ";
            cin >> beliLagi;
            continue;
        }
        
        // Input jumlah
        int jumlah;
        cout << "Jumlah yang dibeli (Stok tersedia: " << bukuDipilih->stok << "): ";
        cin >> jumlah;
        
        if (jumlah <= 0) {
            cout << "Jumlah harus lebih dari 0!" << endl;
            continue;
        }
        
        if (jumlah > bukuDipilih->stok) {
            cout << "Stok tidak mencukupi!" << endl;
            continue;
        }
        
        // Buat item transaksi
        ItemTransaksi item;
        item.idBuku = bukuDipilih->id;
        item.judulBuku = bukuDipilih->judul;
        item.harga = bukuDipilih->harga;
        item.jumlah = jumlah;
        item.subtotal = item.harga * item.jumlah;
        
        // Tambah ke keranjang
        keranjang.push_back(item);
        
        // Kurangi stok buku
        bukuDipilih->stok -= jumlah;
        
        cout << "\n'" << item.judulBuku << "' ditambahkan ke keranjang." << endl;
        cout << "Subtotal: Rp " << item.subtotal << endl;
        
        // Tanya apakah mau beli lagi
        cout << "\nBeli buku lain? (Y/N): ";
        cin >> beliLagi;
    }
    
    // Cek apakah ada barang di keranjang
    if (keranjang.empty()) {
        cout << "\nTransaksi dibatalkan. Tidak ada item dalam keranjang." << endl;
        tekanEnterUntukLanjut();
        return;
    }
    
    // Hitung total
    transaksiBaru.items = keranjang;
    transaksiBaru.total = 0;
    for (const ItemTransaksi& item : keranjang) {
        transaksiBaru.total += item.subtotal;
    }
    
    // Pilih metode pembayaran
    cout << "\nMETODE PEMBAYARAN:" << endl;
    cout << "1. Cash (Tunai)" << endl;
    cout << "2. Transfer Bank" << endl;
    cout << "Pilihan: ";
    int pilihanBayar;
    cin >> pilihanBayar;
    
    transaksiBaru.metodeBayar = (pilihanBayar == 1) ? "Cash" : "Transfer";
    
    // Proses pembayaran jika cash
    if (transaksiBaru.metodeBayar == "Cash") {
        double uangDibayar;
        cout << "Uang yang dibayarkan: Rp ";
        cin >> uangDibayar;
        
        if (uangDibayar < transaksiBaru.total) {
            cout << "Uang tidak cukup! Transaksi dibatalkan." << endl;
            
            // Kembalikan stok yang sudah dikurangi
            for (const ItemTransaksi& item : keranjang) {
                for (Buku& buku : daftarBuku) {
                    if (buku.id == item.idBuku) {
                        buku.stok += item.jumlah;
                        break;
                    }
                }
            }
            
            tekanEnterUntukLanjut();
            return;
        }
        
        double kembalian = uangDibayar - transaksiBaru.total;
        cout << "Kembalian: Rp " << kembalian << endl;
    }
    
    // Simpan transaksi
    daftarTransaksi.push_back(transaksiBaru);
    
    // Tampilkan struk
    tampilkanStruk(transaksiBaru);
    
    cout << "\nTRANSAKSI BERHASIL DIPROSES!" << endl;
    cout << "Total transaksi hari ini: " << daftarTransaksi.size() << endl;
    
    tekanEnterUntukLanjut();
}

void tampilkanStruk(Transaksi transaksi) {
    // Menampilkan struk pembelian
    
    cout << "\n";
    cout << "==========================================" << endl;
    cout << "           STRUK PEMBELIAN" << endl;
    cout << "==========================================" << endl;
    cout << "No. Transaksi : TRX-" << transaksi.id << endl;
    cout << "Tanggal       : " << transaksi.tanggal << endl;
    cout << "Waktu         : " << transaksi.waktu << endl;
    cout << "Pelanggan     : " << transaksi.namaPelanggan << endl;
    cout << "Pembayaran    : " << transaksi.metodeBayar << endl;
    cout << "------------------------------------------" << endl;
    
    // Tampilkan item
    cout << "No.  Nama Buku                  Jml  Harga     Subtotal" << endl;
    cout << "----------------------------------------------------------" << endl;
    
    int nomor = 1;
    for (const ItemTransaksi& item : transaksi.items) {
        cout << left << setw(4) << nomor++
             << setw(28) << (item.judulBuku.length() > 26 ? item.judulBuku.substr(0, 26) + ".." : item.judulBuku)
             << right << setw(4) << item.jumlah
             << setw(10) << fixed << setprecision(2) << item.harga
             << setw(12) << item.subtotal << endl;
    }
    
    cout << "----------------------------------------------------------" << endl;
    cout << "TOTAL: Rp " << right << setw(41) << fixed << setprecision(2) << transaksi.total << endl;
    cout << "==========================================" << endl;
    cout << "     TERIMA KASIH TELAH BERBELANJA" << endl;
    cout << "==========================================" << endl;
}

void tampilkanSemuaTransaksi() {
    tampilkanHeader("DAFTAR SEMUA TRANSAKSI");
    
    if (daftarTransaksi.empty()) {
        cout << "Tidak ada data transaksi." << endl;
        tekanEnterUntukLanjut();
        return;
    }
    
    cout << "Jumlah Transaksi: " << daftarTransaksi.size() << endl << endl;
    
    // Header tabel
    cout << "========================================================================" << endl;
    cout << left << setw(10) << "ID Trans"
         << setw(12) << "Tanggal"
         << setw(20) << "Pelanggan"
         << setw(8) << "Items"
         << right << setw(15) << "Total (Rp)"
         << setw(10) << "Bayar" << endl;
    cout << "========================================================================" << endl;
    
    // Tampilkan semua transaksi
    double totalPendapatan = 0;
    for (const Transaksi& trans : daftarTransaksi) {
        cout << left << setw(10) << trans.id
             << setw(12) << trans.tanggal
             << setw(20) << (trans.namaPelanggan.length() > 18 ? trans.namaPelanggan.substr(0, 18) + ".." : trans.namaPelanggan)
             << setw(8) << trans.items.size()
             << right << fixed << setprecision(2)
             << setw(15) << trans.total
             << setw(10) << trans.metodeBayar << endl;
        
        totalPendapatan += trans.total;
    }
    
    cout << "\nTOTAL PENDAPATAN: Rp " << fixed << setprecision(2) << totalPendapatan << endl;
    
    tekanEnterUntukLanjut();
}

void cariTransaksi() {
    tampilkanHeader("CARI TRANSAKSI");
    
    if (daftarTransaksi.empty()) {
        cout << "Tidak ada data transaksi." << endl;
        tekanEnterUntukLanjut();
        return;
    }
    
    int pilihan;
    cout << "Cari berdasarkan:" << endl;
    cout << "1. Tanggal" << endl;
    cout << "2. Nama Pelanggan" << endl;
    cout << "3. ID Transaksi" << endl;
    cout << "Pilihan: ";
    cin >> pilihan;
    cin.ignore();
    
    if (pilihan == 1) {
        // Cari berdasarkan tanggal
        string tanggalCari;
        cout << "Masukkan tanggal (DD-MM-YYYY): ";
        getline(cin, tanggalCari);
        
        cout << "\nTransaksi pada tanggal " << tanggalCari << ":" << endl;
        cout << "========================================" << endl;
        
        bool ditemukan = false;
        double totalHarian = 0;
        
        for (const Transaksi& trans : daftarTransaksi) {
            if (trans.tanggal == tanggalCari) {
                cout << "TRX-" << trans.id << " | " 
                     << trans.namaPelanggan << " | "
                     << trans.items.size() << " item | Rp " 
                     << trans.total << endl;
                ditemukan = true;
                totalHarian += trans.total;
            }
        }
        
        if (ditemukan) {
            cout << "\nTotal penjualan hari ini: Rp " << totalHarian << endl;
        } else {
            cout << "Tidak ada transaksi pada tanggal tersebut." << endl;
        }
        
    } else if (pilihan == 2) {
        // Cari berdasarkan nama pelanggan
        string namaCari;
        cout << "Masukkan nama pelanggan: ";
        getline(cin, namaCari);
        
        cout << "\nTransaksi untuk pelanggan \"" << namaCari << "\":" << endl;
        cout << "========================================" << endl;
        
        bool ditemukan = false;
        double totalPelanggan = 0;
        
        for (const Transaksi& trans : daftarTransaksi) {
            if (trans.namaPelanggan.find(namaCari) != string::npos) {
                cout << "TRX-" << trans.id << " | " 
                     << trans.tanggal << " | "
                     << trans.items.size() << " item | Rp " 
                     << trans.total << endl;
                ditemukan = true;
                totalPelanggan += trans.total;
            }
        }
        
        if (ditemukan) {
            cout << "\nTotal belanja pelanggan: Rp " << totalPelanggan << endl;
        } else {
            cout << "Tidak ada transaksi untuk pelanggan tersebut." << endl;
        }
        
    } else if (pilihan == 3) {
        // Cari berdasarkan ID transaksi
        int idCari;
        cout << "Masukkan ID Transaksi: ";
        cin >> idCari;
        
        bool ditemukan = false;
        for (const Transaksi& trans : daftarTransaksi) {
            if (trans.id == idCari) {
                cout << "\nTransaksi ditemukan:" << endl;
                tampilkanStruk(trans);
                ditemukan = true;
                break;
            }
        }
        
        if (!ditemukan) {
            cout << "Transaksi dengan ID " << idCari << " tidak ditemukan." << endl;
        }
    } else {
        cout << "Pilihan tidak valid!" << endl;
    }
    
    tekanEnterUntukLanjut();
}

void laporanHarian() {
    tampilkanHeader("LAPORAN HARIAN");
    
    if (daftarTransaksi.empty()) {
        cout << "Tidak ada data transaksi." << endl;
        tekanEnterUntukLanjut();
        return;
    }
    
    string tanggalHariIni = dapatkanTanggalSekarang();
    cout << "LAPORAN TANGGAL: " << tanggalHariIni << endl;
    cout << "==========================================" << endl;
    
    // Hitung statistik hari ini
    int jumlahTransaksiHariIni = 0;
    double totalPendapatanHariIni = 0;
    int totalBukuTerjual = 0;
    
    for (const Transaksi& trans : daftarTransaksi) {
        if (trans.tanggal == tanggalHariIni) {
            jumlahTransaksiHariIni++;
            totalPendapatanHariIni += trans.total;
            
            for (const ItemTransaksi& item : trans.items) {
                totalBukuTerjual += item.jumlah;
            }
        }
    }
    
    // Tampilkan statistik
    cout << "STATISTIK HARIAN:" << endl;
    cout << "• Jumlah Transaksi  : " << jumlahTransaksiHariIni << endl;
    cout << "• Total Pendapatan  : Rp " << fixed << setprecision(2) << totalPendapatanHariIni << endl;
    cout << "• Total Buku Terjual: " << totalBukuTerjual << " buku" << endl;
    
    if (jumlahTransaksiHariIni > 0) {
        cout << "• Rata-rata per Transaksi: Rp " 
             << fixed << setprecision(2) << (totalPendapatanHariIni / jumlahTransaksiHariIni) << endl;
    }
    
    // Tampilkan 5 transaksi terakhir hari ini
    cout << "\n5 TRANSAKSI TERAKHIR HARI INI:" << endl;
    if (jumlahTransaksiHariIni > 0) {
        int count = 0;
        for (auto it = daftarTransaksi.rbegin(); it != daftarTransaksi.rend() && count < 5; ++it) {
            if (it->tanggal == tanggalHariIni) {
                cout << "TRX-" << it->id << " | " 
                     << it->namaPelanggan << " | Rp " 
                     << it->total << endl;
                count++;
            }
        }
    } else {
        cout << "Belum ada transaksi hari ini." << endl;
    }
    
    tekanEnterUntukLanjut();
}

// ==================== FUNGSI FILE HANDLING TRANSAKSI ====================

void simpanTransaksiKeFile() {
    ofstream file("data/transaksi.txt");
    
    if (!file.is_open()) {
        cout << "Gagal membuka file untuk penyimpanan transaksi!" << endl;
        return;
    }
    
    // Tulis jumlah transaksi
    file << daftarTransaksi.size() << endl;
    
    // Tulis setiap transaksi
    for (const Transaksi& trans : daftarTransaksi) {
        // Tulis data dasar transaksi
        file << trans.id << endl;
        file << trans.tanggal << endl;
        file << trans.waktu << endl;
        file << trans.namaPelanggan << endl;
        file << trans.metodeBayar << endl;
        file << trans.total << endl;
        
        // Tulis jumlah item
        file << trans.items.size() << endl;
        
        // Tulis setiap item
        for (const ItemTransaksi& item : trans.items) {
            file << item.idBuku << endl;
            file << item.judulBuku << endl;
            file << item.jumlah << endl;
            file << item.harga << endl;
            file << item.subtotal << endl;
        }
    }
    
    file.close();
    cout << "Data transaksi berhasil disimpan!" << endl;
    cout << "Lokasi: data/transaksi.txt" << endl;
}

void muatTransaksiDariFile() {
    ifstream file("data/transaksi.txt");
    
    if (!file.is_open()) {
        cout << "File data transaksi tidak ditemukan." << endl;
        return;
    }
    
    // Bersihkan data lama
    daftarTransaksi.clear();
    
    // Baca jumlah transaksi
    int jumlahTransaksi;
    file >> jumlahTransaksi;
    file.ignore();
    
    // Baca setiap transaksi
    for (int i = 0; i < jumlahTransaksi; i++) {
        Transaksi trans;
        
        file >> trans.id;
        file.ignore();
        getline(file, trans.tanggal);
        getline(file, trans.waktu);
        getline(file, trans.namaPelanggan);
        getline(file, trans.metodeBayar);
        file >> trans.total;
        file.ignore();
        
        // Baca jumlah item
        int jumlahItem;
        file >> jumlahItem;
        file.ignore();
        
        // Baca setiap item
        for (int j = 0; j < jumlahItem; j++) {
            ItemTransaksi item;
            
            file >> item.idBuku;
            file.ignore();
            getline(file, item.judulBuku);
            file >> item.jumlah;
            file >> item.harga;
            file >> item.subtotal;
            file.ignore();
            
            trans.items.push_back(item);
        }
        
        daftarTransaksi.push_back(trans);
        
        // Update ID transaksi berikutnya
        if (trans.id >= idTransaksiBerikutnya) {
            idTransaksiBerikutnya = trans.id + 1;
        }
    }
    
    file.close();
    cout << "Data transaksi berhasil dimuat!" << endl;
    cout << "Jumlah transaksi: " << daftarTransaksi.size() << endl;
}