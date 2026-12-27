# Rancangan Top-Down: Stok Toko Kelontong

## 1. Masalah dan pengguna
Penjaga toko kelontong perlu tahu sisa stok, mencatat barang masuk dan keluar, melihat barang yang menipis, dan menghitung nilai seluruh stok. Pengguna: satu penjaga, satu komputer, lewat terminal. Selesai berarti: stok berubah sesuai catatan, stok tidak pernah negatif, dan masukan salah ditolak.

## 2. Data (larik sejajar, indeks yang sama = satu barang)

| Larik | Tipe | Isi | Berubah? |
|---|---|---|---|
| `nama[MAKS_BARANG]` | `string` | nama barang | tidak |
| `harga[MAKS_BARANG]` | `int` | harga satuan (rupiah) | tidak |
| `stok[MAKS_BARANG]` | `int` | sisa barang | ya |
| `jumlah_barang` | `int` | terpakai 5 dari 10 | tidak |

## 3. Bagan hierarki

```
main
 |- bacaBulat
 |- tampilkanStok
 |- barangMasuk
 |    |- pilihBarang
 |    |    |- tampilkanStok
 |    |    |- bacaBulat
 |    |- bacaBulat
 |- barangKeluar
 |    |- pilihBarang
 |    |    |- tampilkanStok
 |    |    |- bacaBulat
 |    |- bacaBulat
 |- cetakMenipis
 |- cetakNilaiStok
      |- hitungNilaiStok
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menjalankan menu berulang | - | 0 | 1 |
| `bacaBulat` | Membaca bilangan bulat dalam rentang sampai sah | label, bawah, atas | `int` | 2 |
| `tampilkanStok` | Mencetak daftar barang | `const` nama, harga, stok; jumlah | `void` | 2 |
| `pilihBarang` | Meminta nomor barang | `const` nama, harga, stok; jumlah | `int` indeks, -1 jika batal | 3 |
| `barangMasuk` | Menambah stok satu barang | `const` nama, harga; stok diubah; jumlah | `void` | 3 |
| `barangKeluar` | Mengurangi stok satu barang | `const` nama, harga; stok diubah; jumlah | `void` | 3 |
| `cetakMenipis` | Mencetak barang berstok 5 atau kurang | `const` nama, stok; jumlah | `void` | 2 |
| `hitungNilaiStok` | Menjumlahkan harga kali stok | `const` harga, stok; jumlah | `long long` | 2 |
| `cetakNilaiStok` | Mencetak nilai seluruh stok | `const` harga, stok; jumlah | `void` | 2 |

## 5. Rencana tahap
1. Kerangka: `main` lengkap, fungsi lain masih stub.
2. `bacaBulat`, `tampilkanStok`, `cetakMenipis`, `hitungNilaiStok`, `cetakNilaiStok`.
3. `pilihBarang`, `barangMasuk`, `barangKeluar`.

## 6. Empat uji

| Uji | Masukan | Hasil yang diharapkan |
|---|---|---|
| Normal | menu 2, barang 1, masuk 10 | stok Beras menjadi 20 |
| Batas | menu 3, barang 3, keluar 20, lalu 4 | 20 ditolak; stok Gula 0; muncul di menu 4 |
| Salah tipe | ketik `abc` pada pilihan menu dan nomor barang | ditolak dan ditanya ulang |
| Nilai stok | menu 5 pada data awal | 1348000 |

