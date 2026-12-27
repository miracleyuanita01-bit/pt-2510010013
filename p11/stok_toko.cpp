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
    cout << label << ": ";
    cin >> nilai;
    while (cin.fail() || nilai < bawah || nilai > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". " << label << ": ";
        cin >> nilai;
    }
    cin.ignore(1000, '\n');
    return nilai;
}

void tampilkanStok(const string nama[], const int harga[], const int stok[], int jumlah) {
    cout << "\n" << left << setw(4) << "No" << setw(16) << "Barang"
         << right << setw(8) << "Harga" << setw(6) << "Stok" << "\n";
    for (int i = 0; i < jumlah; i++) {
        cout << left << setw(4) << i + 1 << setw(16) << nama[i]
             << right << setw(8) << harga[i] << setw(6) << stok[i] << "\n";
    }
}

int pilihBarang(const string nama[], const int harga[], const int stok[], int jumlah) {
    tampilkanStok(nama, harga, stok, jumlah);
    int nomor = bacaBulat("Nomor barang (0 batal)", 0, jumlah);
    return nomor - 1;
}

void barangMasuk(const string nama[], const int harga[], int stok[], int jumlah) {
    int i = pilihBarang(nama, harga, stok, jumlah);
    if (i < 0) {
        return;
    }
    int ruang = MAKS_STOK - stok[i];
    if (ruang == 0) {
        cout << "Stok " << nama[i] << " sudah penuh.\n";
        return;
    }
    stok[i] += bacaBulat("Banyak masuk", 1, ruang);
    cout << "Stok " << nama[i] << " sekarang " << stok[i] << ".\n";
}

void barangKeluar(const string nama[], const int harga[], int stok[], int jumlah) {
    int i = pilihBarang(nama, harga, stok, jumlah);
    if (i < 0) {
        return;
    }
    if (stok[i] == 0) {
        cout << "Stok " << nama[i] << " habis.\n";
        return;
    }
    stok[i] -= bacaBulat("Banyak keluar", 1, stok[i]);
    cout << "Stok " << nama[i] << " sekarang " << stok[i] << ".\n";
}

void cetakMenipis(const string nama[], const int stok[], int jumlah) {
    bool ada = false;
    cout << "\n--- Barang menipis (stok " << BATAS_MENIPIS << " atau kurang) ---\n";
    for (int i = 0; i < jumlah; i++) {
        if (stok[i] <= BATAS_MENIPIS) {
            cout << nama[i] << ": " << stok[i] << "\n";
            ada = true;
        }
    }
    if (!ada) {
        cout << "Tidak ada.\n";
    }
}

long long hitungNilaiStok(const int harga[], const int stok[], int jumlah) {
    long long total = 0;
    for (int i = 0; i < jumlah; i++) {
        total += static_cast<long long>(harga[i]) * stok[i];
    }
    return total;
}

void cetakNilaiStok(const int harga[], const int stok[], int jumlah) {
    cout << "Nilai seluruh stok: " << hitungNilaiStok(harga, stok, jumlah) << "\n";
}
