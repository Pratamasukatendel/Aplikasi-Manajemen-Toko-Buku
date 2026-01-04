@echo off
REM compile_run.bat
REM Script batch untuk compile dan run program di Windows
REM Cara pakai: Klik double file ini atau jalankan di Command Prompt

echo ==========================================
echo   KOMPILASI SISTEM MANAJEMEN TOKO BUKU
echo ==========================================

echo.
echo 1. Membuat folder jika belum ada...
if not exist "data" mkdir data
if not exist "include" mkdir include
if not exist "src" mkdir src

echo.
echo 2. Mengecek file sumber...
if not exist "src\main.cpp" (
    echo ERROR: File src\main.cpp tidak ditemukan!
    pause
    exit /b 1
)

echo.
echo 3. Kompilasi program...
echo Mengkompilasi: src\main.cpp src\buku.cpp src\transaksi.cpp src\menu.cpp

REM Kompilasi semua file .cpp menjadi executable
g++ -std=c++11 -I include src\main.cpp src\buku.cpp src\transaksi.cpp src\menu.cpp -o toko_buku.exe

REM Cek apakah kompilasi berhasil
if %errorlevel% equ 0 (
    echo.
    echo KOMPILASI BERHASIL!
    echo.
    echo 4. Menjalankan program...
    echo ==========================================
    echo.
    toko_buku.exe
) else (
    echo.
    echo KOMPILASI GAGAL!
    echo Periksa error di atas.
)

echo.
pause