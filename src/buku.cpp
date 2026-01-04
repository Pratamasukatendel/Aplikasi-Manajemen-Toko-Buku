// buku.cpp
// Implementasi fungsi-fungsi untuk manajemen buku

#include "../include/buku.h"  // Include header buku
#include <iomanip>


// ==================== DEFINISI VARIABEL GLOBAL ====================
// Inisialisasi variabel global yang dideklarasikan di buku.h
vector<Buku> daftarBuku;  // Vector kosong untuk menyimpan buku
int idBerikutnya = 1;     // ID mulai dari 1

// ==================== FUNGSI BANTU ====================

void clearScreen() {
    // Membersihkan layar console
    // Untuk Windows gunakan "cls", untuk Linux/Mac gunakan "clear"
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void tampilkanHeader(string judul) {
    clearScreen();  // Bersihkan layar dulu
    cout << "==========================================" << endl;
    cout << "        " << judul << endl;
    cout << "==========================================" << endl;
}

void tekanEnterUntukLanjut() {
    // Menunggu user menekan Enter sebelum lanjut
    cout << "\nTekan Enter untuk melanjutkan...";
    cin.ignore();  // Membersihkan buffer input
    cin.get();     // Menunggu input Enter
}

// ==================== FUNGSI UTAMA MANAJEMEN BUKU ====================

void tambahBuku() {
    tampilkanHeader("TAMBAH BUKU BARU");
    
    Buku bukuBaru;  // Buat objek buku baru
    
    // Set ID otomatis
    bukuBaru.id = idBerikutnya;
    cout << "ID Buku: " << bukuBaru.id << endl;
    idBerikutnya++;  // Tingkatkan ID untuk buku berikutnya
    
    // Input data buku dari user
    cout << "Judul Buku  : ";
    cin.ignore();  // Membersihkan newline dari input sebelumnya
    getline(cin, bukuBaru.judul);  // Baca seluruh barin termasuk spasi
    
    cout << "Penulis     : ";
    getline(cin, bukuBaru.penulis);
    
    cout << "Penerbit    : ";
    getline(cin, bukuBaru.penerbit);
    
    cout << "Tahun Terbit: ";
    cin >> bukuBaru.tahun;
    
    cout << "Harga (Rp)  : ";
    cin >> bukuBaru.harga;
    
    cout << "Stok        : ";
    cin >> bukuBaru.stok;
    
    // Tambahkan buku ke dalam vector
    daftarBuku.push_back(bukuBaru);
    
    cout << "\nBuku berhasil ditambahkan!" << endl;
    cout << "Total buku di database: " << daftarBuku.size() << endl;
    
    tekanEnterUntukLanjut();
}

void tampilkanSemuaBuku() {
    tampilkanHeader("DAFTAR SEMUA BUKU");
    
    // Cek apakah ada buku
    if (daftarBuku.empty()) {
        cout << "Tidak ada data buku." << endl;
        tekanEnterUntukLanjut();
        return;
    }
    
    cout << "Jumlah Buku: " << daftarBuku.size() << endl << endl;
    
    // Header tabel
    cout << "========================================================================" << endl;
    cout << left << setw(5) << "ID" 
         << setw(25) << "Judul" 
         << setw(15) << "Penulis"
         << setw(10) << "Tahun"
         << right << setw(12) << "Harga (Rp)"
         << setw(8) << "Stok" << endl;
    cout << "========================================================================" << endl;
    
    // Tampilkan semua buku
    for (const Buku& buku : daftarBuku) {
        cout << left << setw(5) << buku.id 
             << setw(25) << (buku.judul.length() > 23 ? buku.judul.substr(0, 23) + ".." : buku.judul)
             << setw(15) << (buku.penulis.length() > 13 ? buku.penulis.substr(0, 13) + ".." : buku.penulis)
             << setw(10) << buku.tahun
             << right << fixed << setprecision(2)
             << setw(12) << buku.harga
             << setw(8) << buku.stok << endl;
    }
    
    // Hitung total nilai stok
    double totalNilaiStok = 0;
    for (const Buku& buku : daftarBuku) {
        totalNilaiStok += buku.harga * buku.stok;
    }
    
    cout << "\Total nilai stok: Rp " << fixed << setprecision(2) << totalNilaiStok << endl;
    
    tekanEnterUntukLanjut();
}

void cariBuku() {
    tampilkanHeader("CARI BUKU");
    
    if (daftarBuku.empty()) {
        cout << "Tidak ada data buku." << endl;
        tekanEnterUntukLanjut();
        return;
    }
    
    int pilihan;
    cout << "Cari berdasarkan:" << endl;
    cout << "1. Judul" << endl;
    cout << "2. Penulis" << endl;
    cout << "3. ID Buku" << endl;
    cout << "Pilihan: ";
    cin >> pilihan;
    cin.ignore();  // Membersihkan newline
    
    if (pilihan == 1) {
        // Cari berdasarkan judul
        string kataKunci;
        cout << "Masukkan judul (atau sebagian judul): ";
        getline(cin, kataKunci);
        
        cout << "\nHasil pencarian untuk \"" << kataKunci << "\":" << endl;
        cout << "========================================" << endl;
        
        bool ditemukan = false;
        for (const Buku& buku : daftarBuku) {
            // Cari substring di dalam judul (case-sensitive)
            if (buku.judul.find(kataKunci) != string::npos) {
                cout << "ID: " << buku.id << " | " 
                    << buku.judul << " oleh " << buku.penulis
                    << " | Stok: " << buku.stok 
                    << " | Harga: Rp " << buku.harga << endl;
                ditemukan = true;
            }
        }
        
        if (!ditemukan) {
            cout << "Buku tidak ditemukan." << endl;
        }
        
    } else if (pilihan == 2) {
        // Cari berdasarkan penulis
        string penulis;
        cout << "Masukkan nama penulis: ";
        getline(cin, penulis);
        
        cout << "\nBuku-buku oleh " << penulis << ":" << endl;
        cout << "========================================" << endl;
        
        bool ditemukan = false;
        for (const Buku& buku : daftarBuku) {
            if (buku.penulis.find(penulis) != string::npos) {
                cout << "ID: " << buku.id << " | " 
                    << buku.judul << " | Stok: " << buku.stok 
                    << " | Harga: Rp " << buku.harga << endl;
                ditemukan = true;
            }
        }
        
        if (!ditemukan) {
            cout << "Tidak ada buku dari penulis tersebut." << endl;
        }
        
    } else if (pilihan == 3) {
        // Cari berdasarkan ID
        int idCari;
        cout << "Masukkan ID Buku: ";
        cin >> idCari;
        
        bool ditemukan = false;
        for (const Buku& buku : daftarBuku) {
            if (buku.id == idCari) {
                cout << "\nBuku ditemukan:" << endl;
                cout << "========================================" << endl;
                cout << "ID        : " << buku.id << endl;
                cout << "Judul     : " << buku.judul << endl;
                cout << "Penulis   : " << buku.penulis << endl;
                cout << "Penerbit  : " << buku.penerbit << endl;
                cout << "Tahun     : " << buku.tahun << endl;
                cout << "Harga     : Rp " << buku.harga << endl;
                cout << "Stok      : " << buku.stok << endl;
                ditemukan = true;
                break;
            }
        }
        
        if (!ditemukan) {
            cout << "Buku dengan ID " << idCari << " tidak ditemukan." << endl;
        }
    } else {
        cout << "Pilihan tidak valid!" << endl;
    }
    
    tekanEnterUntukLanjut();
}

void updateStokBuku() {
    tampilkanHeader("UPDATE STOK BUKU");
    
    if (daftarBuku.empty()) {
        cout << "Tidak ada data buku." << endl;
        tekanEnterUntukLanjut();
        return;
    }
    
    // Tampilkan buku dengan stok rendah
    cout << "Buku dengan stok kurang dari 5:" << endl;
    bool adaStokRendah = false;
    
    for (const Buku& buku : daftarBuku) {
        if (buku.stok < 5) {
            cout << "ID: " << buku.id << " | " 
                << buku.judul << " | Stok: " << buku.stok << endl;
            adaStokRendah = true;
        }
    }
    
    if (!adaStokRendah) {
        cout << "Tidak ada buku dengan stok rendah." << endl;
    }
    
    cout << "\nMasukkan ID buku yang akan diupdate: ";
    int id;
    cin >> id;
    
    // Cari buku berdasarkan ID
    bool ditemukan = false;
    for (Buku& buku : daftarBuku) {
        if (buku.id == id) {
            ditemukan = true;
            
            cout << "\nBuku ditemukan: " << buku.judul << endl;
            cout << "Stok saat ini: " << buku.stok << endl;
            cout << "Masukkan perubahan stok (+ untuk tambah, - untuk kurangi): ";
            
            int perubahan;
            cin >> perubahan;
            
            // Cek agar stok tidak negatif
            if (buku.stok + perubahan < 0) {
                cout << "Error: Stok tidak boleh negatif!" << endl;
            } else {
                buku.stok += perubahan;
                cout << "Stok berhasil diupdate!" << endl;
                cout << "Stok baru: " << buku.stok << endl;
                
                // Beri peringatan jika stok masih rendah
                if (buku.stok < 5) {
                    cout << "PERINGATAN: Stok masih rendah!" << endl;
                }
            }
            break;
        }
    }
    
    if (!ditemukan) {
        cout << "Buku dengan ID " << id << " tidak ditemukan." << endl;
    }
    
    tekanEnterUntukLanjut();
}

void hapusBuku() {
    tampilkanHeader("HAPUS BUKU");
    
    if (daftarBuku.empty()) {
        cout << "Tidak ada data buku." << endl;
        tekanEnterUntukLanjut();
        return;
    }
    
    // Tampilkan semua buku dulu
    tampilkanSemuaBuku();
    
    cout << "\nMasukkan ID buku yang akan dihapus (0 untuk batal): ";
    int id;
    cin >> id;
    
    if (id == 0) {
        cout << "Penghapusan dibatalkan." << endl;
        tekanEnterUntukLanjut();
        return;
    }
    
    // Cari buku berdasarkan ID
    bool ditemukan = false;
    string judulBuku;
    
    // Gunakan iterator untuk menghapus dari vector
    for (auto it = daftarBuku.begin(); it != daftarBuku.end(); ++it) {
        if (it->id == id) {
            ditemukan = true;
            judulBuku = it->judul;
            
            // Konfirmasi penghapusan
            char konfirmasi;
            cout << "\nAPAKAH ANDA YAKIN INGIN MENGHAPUS?" << endl;
            cout << "Judul: " << judulBuku << endl;
            cout << "ID: " << id << endl;
            cout << "Masukkan 'Y' untuk konfirmasi: ";
            cin >> konfirmasi;
            
            if (konfirmasi == 'Y' || konfirmasi == 'y') {
                daftarBuku.erase(it);  // Hapus dari vector
                cout << "Buku '" << judulBuku << "' berhasil dihapus!" << endl;
            } else {
                cout << "Penghapusan dibatalkan." << endl;
            }
            break;
        }
    }
    
    if (!ditemukan) {
        cout << "Buku dengan ID " << id << " tidak ditemukan." << endl;
    }
    
    tekanEnterUntukLanjut();
}

// ==================== FUNGSI FILE HANDLING ====================

void simpanBukuKeFile() {
    // Buka file untuk menulis
    ofstream file("data/buku.txt");
    
    if (!file.is_open()) {
        cout << "Gagal membuka file untuk penyimpanan!" << endl;
        return;
    }
    
    // Tulis jumlah buku di baris pertama
    file << daftarBuku.size() << endl;
    
    // Tulis setiap buku ke file
    for (const Buku& buku : daftarBuku) {
        file << buku.id << endl;
        file << buku.judul << endl;
        file << buku.penulis << endl;
        file << buku.penerbit << endl;
        file << buku.tahun << endl;
        file << buku.harga << endl;
        file << buku.stok << endl;
    }
    
    file.close();
    cout << "Data buku berhasil disimpan ke file!" << endl;
    cout << "Lokasi: data/buku.txt" << endl;
}

void muatBukuDariFile() {
    // Buka file untuk membaca
    ifstream file("data/buku.txt");
    
    if (!file.is_open()) {
        cout << "File data buku tidak ditemukan. Membuat database baru." << endl;
        return;
    }
    
    // Bersihkan data lama
    daftarBuku.clear();
    
    // Baca jumlah buku
    int jumlahBuku;
    file >> jumlahBuku;
    file.ignore();  // Abaikan newline setelah angka
    
    // Baca data setiap buku
    for (int i = 0; i < jumlahBuku; i++) {
        Buku buku;
        
        file >> buku.id;
        file.ignore();
        getline(file, buku.judul);
        getline(file, buku.penulis);
        getline(file, buku.penerbit);
        file >> buku.tahun;
        file >> buku.harga;
        file >> buku.stok;
        file.ignore();
        
        daftarBuku.push_back(buku);
        
        // Update ID berikutnya
        if (buku.id >= idBerikutnya) {
            idBerikutnya = buku.id + 1;
        }
    }
    
    file.close();
    cout << "Data buku berhasil dimuat dari file!" << endl;
    cout << "Jumlah buku: " << daftarBuku.size() << endl;
}