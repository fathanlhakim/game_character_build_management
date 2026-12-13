# 🎮 Game Character Build Management

![C++](https://img.shields.io/badge/C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![Struktur Data](https://img.shields.io/badge/Struktur%20Data-Multi%20Linked%20List-2ea44f)

Program konsol C++ untuk mengelola karakter game beserta build-nya, memakai **Multi Linked List model List to List**. Karakter menjadi *parent*, build menjadi *child*.

Proyek ini adalah Tugas Besar mata kuliah Struktur Data, S1 Teknologi Informasi, Telkom University.

## ✨ Fitur

- Tambah karakter di awal, akhir, atau setelah ID tertentu
- ID karakter dibuat otomatis, mulai dari 101
- Cari dan hapus karakter berdasarkan ID (seluruh build-nya ikut terhapus)
- Tambah build di awal, akhir, atau setelah build tertentu
- Cari dan hapus build berdasarkan nama
- Rekap statistik: jumlah build, total damage, dan build dengan damage tertinggi
- Validasi input, jadi salah tipe data tidak membuat program error
- Data uji otomatis untuk langsung mencoba

## 🧩 Struktur Data

```text
first                                                  last
  |                                                      |
[101 Arthur] <-> [102 Lyra] <-> [103 Kael] <-> [104 Freya]
  |                |              |              |
[Bertahan]       [Burst]        [Crit]        nullptr
  |                |
[Serang]         [Support]
```

Parent dan child sama-sama doubly linked list. Setiap karakter menyimpan pointer `firstBuild` ke daftar build miliknya.

## 🚀 Cara Menjalankan

**Clone repository**

```bash
git clone https://github.com/fathanlhakim/game_character_build_management.git
cd game_character_build_management
```

**Pakai Code::Blocks:** buka `Tubes.cbp`, lalu tekan **F9** (Build and run).

**Pakai terminal:**

```bash
g++ main.cpp Tubes.cpp -o tubes
./tubes
```

## 📋 Menu

| No | Menu |
| --- | --- |
| 1 | Muat Data Uji Otomatis |
| 2 | Tambah Karakter |
| 3 | Tampilkan Semua Karakter |
| 4 | Cari Karakter berdasarkan ID |
| 5 | Hapus Karakter berdasarkan ID |
| 6 | Tambah Build ke Karakter |
| 7 | Cari & Tampilkan Build Karakter |
| 8 | Hapus Build berdasarkan Nama |
| 9 | Tampilkan Seluruh Karakter & Build |
| 10 | Rekap Statistik Build Karakter |
| 0 | Keluar |

> Nama, role, dan nama build ditulis tanpa spasi. Untuk equipment, gunakan `-` sebagai pengganti spasi.

## 🖥️ Contoh Keluaran

```text
Karakter [101]: Arthur (Role: Tank, Level: 40)
  -> Build: Bertahan | Equipment: Perisai-Baja | Total Damage: 1200
  -> Build: Serang | Equipment: Pedang-Api | Total Damage: 3400
--------------------------------------------------

Statistik Build Arthur:
- Jumlah Build       : 2
- Akumulasi Damage   : 4600
- Build DMG Tertinggi: Serang (3400)
```

## 📁 Struktur File

```text
├── Tubes.h      # definisi ADT dan deklarasi fungsi
├── Tubes.cpp    # implementasi primitive dan fitur tambahan
├── main.cpp     # menu dan validasi input
└── Tubes.cbp    # project Code::Blocks
```

## 👥 Tim Pengembang

Kelas IT-49-01

| Nama | Kontribusi |
| --- | --- |
| Fathan Luthfiansyah Hakim | Perancangan ADT, primitive parent, `findKarakter`, `printAll` |
| Zhafran Andhana Fandra | Primitive child, main program dan menu, pengujian |
