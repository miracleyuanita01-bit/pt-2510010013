# Catatan Tugas Besar: Antrean Pasien Klinik

Nama / NPM: (isi) / (isi)
Berkas: `klinik.cpp`, `antrean.txt`
Tautan GitHub (folder tugas_besar): (isi)
Tautan video demo (YouTube, tidak publik): (isi)
Nomor kartu tantangan: (isi)

## 1. Apa yang dikerjakan program

Fitur inti: daftar pasien, panggil berikutnya, daftar menunggu, rekap harian. Fitur tambahan: cari pasien berdasarkan nama.

## 2. Cara kerja singkat

Data berupa larik struct `Pasien`. Saat dibuka, program memuat `antrean.txt` (jika belum ada, mulai kosong),
menjalankan menu berulang, lalu menyimpan saat pilihan 0.

## 3. Yang berubah dari Pertemuan 15 ke 16

Menambah cariPasien, muatAntrean, simpanAntrean. Rancangan tidak diganti.

## 4. Uji yang dilakukan

| Uji | Masukan | Hasil |
|---|---|---|
| Normal | daftar pasien, panggil berikutnya, daftar menunggu, rekap harian | sesuai hitungan |
| Salah tipe | `abc`, `3abc`, `2.5` pada angka | ditolak, ditanya ulang |
| Batas | MAKS = 3, tambah data ke-4 | muncul "Kuota antrean penuh" |
| Berkas | simpan lalu buka lagi | data masih ada |

## 5. Yang belum selesai atau masih lemah

- Antrean tidak otomatis direset saat ganti hari; berkas harus dihapus manual.
- Belum ada antrean prioritas.
- Baris berkas yang rusak dilewati saat dimuat dan hilang ketika disimpan ulang.

## 6. Deklarasi penggunaan AI

(isi)
