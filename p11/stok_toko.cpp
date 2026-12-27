// Stok Toko Kelontong. Pertemuan 11 Pemrograman Terstruktur.
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS_BARANG = 10;
const int MAKS_STOK = 1000;
const int BATAS_MENIPIS = 5;

int bacaBulat(string label, int bawah, int atas);
void tampilkanStok(const string nama[], const int harga[], const int stok[], int jumlah);
int pilihBarang(const string nama[], const int harga[], const int stok[], int jumlah);
void barangMasuk(const string nama[], const int harga[], int stok[], int jumlah);
void barangKeluar(const string nama[], const int harga[], int stok[], int jumlah);
void cetakMenipis(const string nama[], const int stok[], int jumlah);
long long hitungNilaiStok(const int harga[], const int stok[], int jumlah);
void cetakNilaiStok(const int harga[], const int stok[], int jumlah);

int main() {
    string nama[MAKS_BARANG] = {"Beras 5 kg", "Minyak 1 L", "Gula 1 kg", "Telur 1 kg", "Mi Instan"};
    int harga[MAKS_BARANG] = {70000, 18000, 17000, 28000, 3500};
    int stok[MAKS_BARANG] = {10, 12, 4, 8, 40};
    int jumlah_barang = 5;

    int pilihan = 0;
    do {
        cout << "\n=== Stok Toko Kelontong ===\n";
        cout << "1. Lihat stok\n";
        cout << "2. Barang masuk\n";
        cout << "3. Barang keluar\n";
        cout << "4. Barang menipis\n";
        cout << "5. Nilai stok\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 5);

        switch (pilihan) {
            case 1:
                tampilkanStok(nama, harga, stok, jumlah_barang);
                break;
            case 2:
                barangMasuk(nama, harga, stok, jumlah_barang);
                break;
            case 3:
                barangKeluar(nama, harga, stok, jumlah_barang);
                break;
            case 4:
                cetakMenipis(nama, stok, jumlah_barang);
                break;
            case 5:
                cetakNilaiStok(harga, stok, jumlah_barang);
                break;
            default:
                cout << "Program selesai.\n";
        }
    } while (pilihan != 0);
    return 0;
}

int bacaBulat(string label, int bawah, int atas) {
    int nilai = 0;
    cout << "[belum dirinci] bacaBulat, " << label << " (" << bawah << "-" << atas << "): ";
    cin >> nilai;
    return nilai;
}

void tampilkanStok(const string nama[], const int harga[], const int stok[], int jumlah) {
    cout << "[belum dirinci] tampilkanStok\n";
}

int pilihBarang(const string nama[], const int harga[], const int stok[], int jumlah) {
    cout << "[belum dirinci] pilihBarang\n";
    return -1;
}

void barangMasuk(const string nama[], const int harga[], int stok[], int jumlah) {
    cout << "[belum dirinci] barangMasuk\n";
}

void barangKeluar(const string nama[], const int harga[], int stok[], int jumlah) {
    cout << "[belum dirinci] barangKeluar\n";
}

void cetakMenipis(const string nama[], const int stok[], int jumlah) {
    cout << "[belum dirinci] cetakMenipis\n";
}

long long hitungNilaiStok(const int harga[], const int stok[], int jumlah) {
    cout << "[belum dirinci] hitungNilaiStok\n";
    return 0;
}

void cetakNilaiStok(const int harga[], const int stok[], int jumlah) {
    cout << "[belum dirinci] cetakNilaiStok\n";
}
