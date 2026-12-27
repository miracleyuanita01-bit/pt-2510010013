// klinik.cpp: antrean pasien, dipanggil sesuai urutan datang.
#include <cstdlib>
#include <fstream>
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
                cout << (simpanAntrean(antre, total, BERKAS) ? "Tersimpan .\n" : "Gagal menyimpan.\n");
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

// Fitur tambahan dan berkas (Pertemuan 16)
void cariPasien(const Pasien antre[], int total) {
    string kata = bacaTeks("Nama yang dicari");
    bool ada = false;
    for (int i = 0; i < total; i++) {
        if (antre[i].nama.find(kata) != string::npos) {
            cout << antre[i].nomor << ". " << antre[i].nama
                 << (antre[i].dilayani ? " (sudah dilayani)" : " (menunggu)") << "\n";
            ada = true;
        }
    }
    if (!ada) {
        cout << "Tidak ditemukan.\n";
    }
}

// Format baris: nomor;dilayani;nama;keluhan
int muatAntrean(Pasien antre[], string nama_berkas) {
    ifstream masuk(nama_berkas);
    if (!masuk.is_open()) {
        return 0;
    }
    int total = 0;
    string baris;
    while (total < MAKS && getline(masuk, baris)) {
        istringstream pecah(baris);
        Pasien ps;
        char pemisah = ' ';
        char pemisah2 = ' ';
        if (pecah >> ps.nomor >> pemisah >> ps.dilayani >> pemisah2 && pemisah == ';' && pemisah2 == ';'
            && getline(pecah, ps.nama, ';') && getline(pecah, ps.keluhan) && ps.nomor > 0) {
            antre[total] = ps;
            total++;
        } else {
            cout << "Baris rusak dilewati: " << baris << "\n";
        }
    }
    return total;
}

bool simpanAntrean(const Pasien antre[], int total, string nama_berkas) {
    ofstream keluar(nama_berkas);
    if (!keluar.is_open()) {
        return false;
    }
    for (int i = 0; i < total; i++) {
        keluar << antre[i].nomor << ';' << antre[i].dilayani << ';' << antre[i].nama << ';'
               << antre[i].keluhan << '\n';
    }
    return true;
}
