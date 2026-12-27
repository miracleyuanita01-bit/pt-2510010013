// klinik.cpp: antrean pasien, dipanggil sesuai urutan datang.
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const int MAKS = 50;
const string BERKAS = "antrean.txt";

struct Pasien {
    int nomor;
    bool dilayani;
    string nama;
    string keluhan;
};

int bacaBulat(string label, int bawah, int atas);
string bacaTeks(string label);
int cariBerikutnya(const Pasien antre[], int total);
void daftarPasien(Pasien antre[], int& total);
void panggilPasien(Pasien antre[], int total);
void daftarMenunggu(const Pasien antre[], int total);
void rekapHarian(const Pasien antre[], int total);
void cariPasien(const Pasien antre[], int total);
int muatAntrean(Pasien antre[], string nama_berkas);
bool simpanAntrean(const Pasien antre[], int total, string nama_berkas);

int main() {
    Pasien antre[MAKS];
    int total = muatAntrean(antre, BERKAS);
    int kode = 0;
    cout << "=== Antrean Klinik ===\nPasien dimuat: " << total << "\n";
    do {
        cout << "\n1. Daftar pasien\n2. Panggil berikutnya\n3. Daftar menunggu\n"
             << "4. Rekap harian\n5. Cari pasien\n0. Simpan dan keluar\n";
        kode = bacaBulat("Menu", 0, 5);
        switch (kode) {
            case 1: daftarPasien(antre, total); break;
            case 2: panggilPasien(antre, total); break;
            case 3: daftarMenunggu(antre, total); break;
            case 4: rekapHarian(antre, total); break;
            case 5: cariPasien(antre, total); break;
            case 0:
                cout << (simpanAntrean(antre, total, BERKAS) ? "Tersimpan.\n" : "Gagal menyimpan.\n");
                break;
        }
    } while (kode != 0);
    return 0;
}

// stoi melempar kesalahan untuk huruf; pos menandai sisa karakter.
int bacaBulat(string label, int bawah, int atas) {
    string teks;
    while (true) {
        cout << label << " (" << bawah << "-" << atas << "): ";
        if (!getline(cin, teks)) {
            exit(1);
        }
        try {
            size_t pos = 0;
            int nilai = stoi(teks, &pos);
            if (pos == teks.length() && nilai >= bawah && nilai <= atas) {
                return nilai;
            }
        } catch (const exception&) {
            // bukan angka, tanya ulang
        }
        cout << "Input tidak valid.\n";
    }
}

string bacaTeks(string label) {
    string teks;
    while (true) {
        cout << label << ": ";
        if (!getline(cin, teks)) {
            exit(1);
        }
        if (teks.find_first_not_of(" \t") != string::npos && teks.find(';') == string::npos) {
            return teks;
        }
        cout << "Tidak boleh kosong atau memakai titik koma.\n";
    }
}

int cariBerikutnya(const Pasien antre[], int total) {
    for (int i = 0; i < total; i++) {
        if (!antre[i].dilayani) {
            return i;
        }
    }
    return -1;
}

void daftarPasien(Pasien antre[], int& total) {
    if (total >= MAKS) {
        cout << "Kuota antrean penuh.\n";
        return;
    }
    antre[total].nomor = total + 1;
    antre[total].dilayani = false;
    antre[total].nama = bacaTeks("Nama");
    antre[total].keluhan = bacaTeks("Keluhan");
    cout << "Nomor antrean Anda: " << antre[total].nomor << "\n";
    total++;
}

void panggilPasien(Pasien antre[], int total) {
    int p = cariBerikutnya(antre, total);
    if (p == -1) {
        cout << "Tidak ada pasien menunggu.\n";
        return;
    }
    antre[p].dilayani = true;
    cout << "Memanggil nomor " << antre[p].nomor << ": " << antre[p].nama
         << " (" << antre[p].keluhan << ")\n";
}

void daftarMenunggu(const Pasien antre[], int total) {
    int p = cariBerikutnya(antre, total);
    if (p == -1) {
        cout << "Antrean kosong.\n";
        return;
    }
    for (int i = p; i < total; i++) {
        if (!antre[i].dilayani) {
            cout << antre[i].nomor << ". " << antre[i].nama << " - " << antre[i].keluhan << "\n";
        }
    }
}

void rekapHarian(const Pasien antre[], int total) {
    int selesai = 0;
    for (int i = 0; i < total; i++) {
        if (antre[i].dilayani) {
            selesai++;
        }
    }
    cout << "Terdaftar " << total << ", dilayani " << selesai
         << ", menunggu " << total - selesai << ", sisa kuota " << MAKS - total << "\n";
}

// Tahap 3: masih stub.
void cariPasien(const Pasien antre[], int total) {
    (void)antre;
    (void)total;
    cout << "[belum dirinci] cariPasien\n";
}

// Tahap 3: masih stub.
int muatAntrean(Pasien antre[], string nama_berkas) {
    (void)antre;
    (void)nama_berkas;
    return 0;
}

// Tahap 3: masih stub.
bool simpanAntrean(const Pasien antre[], int total, string nama_berkas) {
    (void)antre;
    (void)total;
    (void)nama_berkas;
    cout << "[belum dirinci] simpanAntrean\n";
    return false;
}
