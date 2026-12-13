## Anime Episode Tracker (C++ Multi Linked List)

Aplikasi konsol berbasis C++ untuk mengelola daftar anime beserta episode tontonannya menggunakan struktur data **Multi Linked List (MLL)** model *List-to-List* (*Doubly Linked List* untuk parent dan child).

Dibuat sebagai Tugas Besar mata kuliah **Struktur Data** — S1 Teknologi Informasi, Telkom University.

## Anggota Kelompok
* Vincentius Farrel Hermawan (103032530004)
* Berni Venus Mutri Azhara (103032500038)

## Fitur Utama
* **Manajemen Anime (Parent):** Tambah (cegah duplikat), hapus (beserta seluruh episodenya), cari, dan tampilkan daftar anime.
* **Manajemen Episode (Child):** Tambah episode terurut otomatis (*ascending*), hapus, cari, dan tampilkan episode.
* **Validasi Rating:** Episode belum ditonton otomatis memiliki rating `0.0`, sedangkan episode sudah ditonton wajib memiliki rating `1.0 - 5.0`.
* **Fitur Tambahan:** Ubah genre anime, ubah status tonton & rating episode, lihat persentase progres tontonan, filter anime berdasarkan genre, dan tampilkan episode terbaik (rating >= 4.0).

## Cara Menjalankan
Pastikan ketiga file (`main.cpp`, `Project.cpp`, `Project.h`) berada di dalam satu folder yang sama, lalu jalankan perintah berikut di terminal:

```bash
g++ main.cpp Project.cpp -o program.exe
./program.exe
