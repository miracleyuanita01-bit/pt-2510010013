# Rancangan Top-Down: Antrean Pasien Klinik

Nama / NPM: (isi) / (isi)

## 1. Masalah dan pengguna

Di klinik kecil, antrean sering ditulis di kertas sehingga urutan panggil bisa tertukar. Program ini dipakai petugas pendaftaran untuk mendaftarkan pasien, memanggil sesuai urutan datang, dan melihat rekap. Dianggap selesai jika urutan panggil benar dan data tetap ada setelah program ditutup.

## 2. Data yang disimpan

Satu struct `Pasien` per catatan, disimpan dalam larik berdaya tampung `MAKS` dengan variabel jumlah terpakai.

| Ruang struct | Tipe | Isi | Berubah? |
|---|---|---|---|
| `nomor` | `int` | nomor antrean | tidak |
| `dilayani` | `bool` | sudah dipanggil atau belum | ya |
| `nama` | `string` | nama pasien | tidak |
| `keluhan` | `string` | keluhan singkat | tidak |

Format satu baris berkas (`antrean.txt`): `nomor;dilayani;nama;keluhan`

## 3. Bagan hierarki

```
main
|- muatAntrean   (tahap 3)
|- bacaBulat
|- daftarPasien
    |- bacaTeks
|- panggilPasien
    |- cariBerikutnya
|- daftarMenunggu
    |- cariBerikutnya
|- rekapHarian
|- cariPasien   (tahap 3)
    |- bacaTeks
|- simpanAntrean   (tahap 3)
```

## 4. Tabel fungsi

| Fungsi | Tugas | Parameter | Kembalian | Tahap |
|---|---|---|---|---|
| `main` | Menjalankan menu berulang sampai pilihan 0. | - | `int` | 1 |
| `bacaBulat` | Membaca bilangan bulat dalam rentang sampai sah. | `string label, int bawah, int atas` | `int` | 1 |
| `bacaTeks` | Membaca teks tidak kosong tanpa titik koma. | `string label` | `string` | 2 |
| `cariBerikutnya` | Mencari pasien pertama yang belum dilayani. | `const Pasien antre[], int total` | `int` | 2 |
| `daftarPasien` | Menambah pasien ke akhir antrean. | `Pasien antre[], int& total` | `void` | 2 |
| `panggilPasien` | Memanggil pasien berikutnya. | `Pasien antre[], int total` | `void` | 2 |
| `daftarMenunggu` | Menampilkan pasien yang menunggu. | `const Pasien antre[], int total` | `void` | 2 |
| `rekapHarian` | Menampilkan jumlah terdaftar, dilayani, dan menunggu. | `const Pasien antre[], int total` | `void` | 2 |
| `cariPasien` | Mencari pasien berdasarkan nama. | `const Pasien antre[], int total` | `void` | 3 (Pertemuan 16) |
| `muatAntrean` | Memuat data dari berkas teks. | `Pasien antre[], string nama_berkas` | `int` | 3 (Pertemuan 16) |
| `simpanAntrean` | Menyimpan data ke berkas teks. | `const Pasien antre[], int total, string nama_berkas` | `bool` | 3 (Pertemuan 16) |

## 5. Rencana tahap

1. `main` dan `bacaBulat`, fungsi lain stub. Menu bisa dipilih.
2. bacaTeks, cariBerikutnya, daftarPasien, panggilPasien, daftarMenunggu, rekapHarian. Fitur inti bisa dicoba.
3. cariPasien, muatAntrean, simpanAntrean. Data tersimpan dan fitur tambahan jalan.

## 6. Uji yang direncanakan

- Normal: daftar pasien, panggil berikutnya, daftar menunggu, rekap harian.
- Salah tipe: `abc`, `3abc`, `2.5` pada masukan angka ditolak.
- Batas: `MAKS` diubah menjadi 3 lalu diisi sampai penuh.
- Berkas: pilih 0, buka lagi, data masih ada.
