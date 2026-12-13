#include <iostream>
#include "Project.h"

using namespace std;

void tampilMenuUtama(){
    cout << endl;
    cout << "========================================" << endl;
    cout << "        ANIME EPISODE TRACKER" << endl;
    cout << "========================================" << endl;
    cout << " 1.  Menu Anime (Parent)" << endl;
    cout << " 2.  Menu Episode (Child)" << endl;
    cout << " 3.  Tampilkan semua (anime + episode)" << endl;
    cout << " 4.  Menu Fitur Tambahan" << endl;
    cout << " 0.  Keluar" << endl;
    cout << "Pilihan: ";
}

void tampilMenuAnime(){
    cout << endl;
    cout << "========================================" << endl;
    cout << "           MENU ANIME (PARENT)" << endl;
    cout << "========================================" << endl;
    cout << " 1.  Tambah anime" << endl;
    cout << " 2.  Hapus anime" << endl;
    cout << " 3.  Cari anime" << endl;
    cout << " 4.  Tampilkan daftar anime" << endl;
    cout << " 0.  Kembali ke menu utama" << endl;
    cout << "Pilihan: ";
}

void tampilMenuEpisode(){
    cout << endl;
    cout << "========================================" << endl;
    cout << "          MENU EPISODE (CHILD)" << endl;
    cout << "========================================" << endl;
    cout << " 1.  Tambah episode" << endl;
    cout << " 2.  Hapus episode" << endl;
    cout << " 3.  Cari episode" << endl;
    cout << " 4.  Tampilkan episode suatu anime" << endl;
    cout << " 0.  Kembali ke menu utama" << endl;
    cout << "Pilihan: ";
}

void tampilMenuFitur(){
    cout << endl;
    cout << "========================================" << endl;
    cout << "           MENU FITUR TAMBAHAN" << endl;
    cout << "========================================" << endl;
    cout << " --- Mengubah Isi ---" << endl;
    cout << " 1.  Ubah genre anime" << endl;
    cout << " 2.  Ubah status tonton episode" << endl;
    cout << " --- Mengambil Isi ---" << endl;
    cout << " 3.  Lihat progres tontonan" << endl;
    cout << " 4.  Cari anime berdasarkan genre" << endl;
    cout << " 5.  Tampilkan episode terbaik (rating >= 4.0)" << endl;
    cout << " 0.  Kembali ke menu utama" << endl;
    cout << "Pilihan: ";
}

void menuAnime(ListAnime &L){
    int pilihan = -1;
    string judul, genre;

    while (pilihan != 0){
        tampilMenuAnime();
        cin >> pilihan;
        cout << endl;

        if (pilihan == 1){
            cout << "Judul anime (pakai _ sebagai spasi): ";
            cin >> judul;

            if (findAnime(L, judul) != nullptr){
                cout << "Anime dengan judul " << judul << " sudah ada dalam daftar." << endl;
            }else{
                cout << "Genre (pakai _ sebagai spasi): ";
                cin >> genre;

                adrAnime p = allocateAnime(judul, genre);
                insertAnime(L, p);
                cout << "Anime " << judul << " berhasil ditambahkan." << endl;
            }
        }else if (pilihan == 2){
            if (isEmptyParent(L)){
                cout << "Daftar anime kosong, tidak ada yang dihapus." << endl;
            }else{
                cout << "Judul anime yang dihapus: ";
                cin >> judul;

                adrAnime p = findAnime(L, judul);
                if (p != nullptr){
                    deleteAnime(L, p);
                    cout << "Anime " << judul << " berhasil dihapus." << endl;
                }else{
                    cout << "Anime dengan judul " << judul << " tidak ditemukan." << endl;
                }
            }
        }else if (pilihan == 3){
            cout << "Judul anime yang dicari: ";
            cin >> judul;

            adrAnime p = findAnime(L, judul);
            if (p == nullptr){
                cout << "Anime dengan judul " << judul << " tidak ditemukan." << endl;
            }else{
                cout << "Anime ditemukan!" << endl;
                cout << "Judul         : " << p->info.judul << endl;
                cout << "Genre         : " << p->info.genre << endl;
                cout << "Total Episode : " << p->info.jumlhEpisode << endl;
                printEpisode(p);
            }
        }else if (pilihan == 4){
            printAnime(L);
        }else if (pilihan == 0){
            cout << "Kembali ke menu utama." << endl;
        }else{
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuEpisode(ListAnime &L){
    int pilihan = -1;
    string judul, judulEps;
    int noEpisode, inputStatus;
    bool statusTonton;

    while (pilihan != 0){
        tampilMenuEpisode();
        cin >> pilihan;
        cout << endl;

        if (pilihan == 1){
            cout << "Judul anime: ";
            cin >> judul;

            adrAnime p = findAnime(L, judul);
            if (p == nullptr){
                cout << "Anime dengan judul " << judul << " tidak ditemukan." << endl;
            }else{
                cout << "Nomor episode: ";
                cin >> noEpisode;

                if (noEpisode < 1){
                    cout << "Nomor episode harus lebih dari 0. Penambahan episode dibatalkan." << endl;
                }else if (findEpisode(p, noEpisode) != nullptr){
                    cout << "Episode dengan nomor " << noEpisode << " sudah ada dalam daftar." << endl;
                }else{
                    cout << "Judul episode (pakai _ sebagai spasi): ";
                    cin >> judulEps;
                    cout << "Status tonton (1 = sudah, 0 = belum): ";
                    cin >> inputStatus;

                    while (inputStatus != 0 && inputStatus != 1){
                        cout << "Input tidak valid! Status hanya boleh 1 atau 0." << endl;
                        cout << "Status tonton (1 = sudah, 0 = belum): ";
                        cin >> inputStatus;
                    }

                    if (inputStatus == 1){
                        statusTonton = true;
                    }else{
                        statusTonton = false;
                    }

                    // rating diisi 0.0 dulu; jika statusTonton true, insertEpisode akan meminta rating 1.0 - 5.0
                    adrEpisode q = allocateEpisode(noEpisode, judulEps, 0.0, statusTonton);
                    insertEpisode(p, q);
                }
            }
        }else if (pilihan == 2){
            cout << "Judul anime: ";
            cin >> judul;

            adrAnime p = findAnime(L, judul);
            if (p == nullptr){
                cout << "Anime dengan judul " << judul << " tidak ditemukan." << endl;
            }else if (isEmptyChild(p)){
                cout << "Daftar episode kosong, tidak ada yang dihapus." << endl;
            }else{
                cout << "Nomor episode yang dihapus: ";
                cin >> noEpisode;

                adrEpisode q = findEpisode(p, noEpisode);
                if (deleteEpisode(p, q)){
                    cout << "Episode berhasil dihapus." << endl;
                }
            }
        }else if (pilihan == 3){
            cout << "Judul anime: ";
            cin >> judul;

            adrAnime p = findAnime(L, judul);
            if (p == nullptr){
                cout << "Anime dengan judul " << judul << " tidak ditemukan." << endl;
            }else{
                cout << "Nomor episode yang dicari: ";
                cin >> noEpisode;

                adrEpisode q = findEpisode(p, noEpisode);
                if (q == nullptr){
                    cout << "Episode tidak ditemukan." << endl;
                }else{
                    cout << "Episode ditemukan!" << endl;
                    cout << "Nomor  : " << q->info.noEpisode << endl;
                    cout << "Judul  : " << q->info.judulEps << endl;
                    cout << "Rating : " << q->info.rating << endl;
                    if (q->info.statusTonton == true){
                        cout << "Status : Sudah ditonton" << endl;
                    }else{
                        cout << "Status : Belum ditonton" << endl;
                    }
                }
            }
        }else if (pilihan == 4){
            cout << "Judul anime: ";
            cin >> judul;

            adrAnime p = findAnime(L, judul);
            if (p == nullptr){
                cout << "Anime dengan judul " << judul << " tidak ditemukan." << endl;
            }else{
                printEpisode(p);
            }
        }else if (pilihan == 0){
            cout << "Kembali ke menu utama." << endl;
        }else{
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuFitur(ListAnime &L){
    int pilihan = -1;
    string judul, genre, genreBaru;
    int noEpisode;

    while (pilihan != 0){
        tampilMenuFitur();
        cin >> pilihan;
        cout << endl;

        if (pilihan == 1){
            cout << "Judul anime: ";
            cin >> judul;

            if (findAnime(L, judul) == nullptr){
                cout << "Anime dengan judul " << judul << " tidak ditemukan." << endl;
            }else{
                cout << "Genre baru: ";
                cin >> genreBaru;
                updateAnimeGenre(L, judul, genreBaru);
            }
        }else if (pilihan == 2){
            cout << "Judul anime: ";
            cin >> judul;

            if (findAnime(L, judul) == nullptr){
                cout << "Anime dengan judul " << judul << " tidak ditemukan." << endl;
            }else{
                cout << "Nomor episode: ";
                cin >> noEpisode;
                updateEpisodeStatusAndRating(L, judul, noEpisode);
            }
        }else if (pilihan == 3){
            cout << "Judul anime: ";
            cin >> judul;

            printWatchProgress(L, judul);
        }else if (pilihan == 4){
            cout << "Genre yang dicari: ";
            cin >> genre;

            findAnimeByGenre(L, genre);
        }else if (pilihan == 5){
            showTopEpisode(L);
        }else if (pilihan == 0){
            cout << "Kembali ke menu utama." << endl;
        }else{
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

int main(){
    ListAnime L;
    createList(L);

    int pilihan = -1;

    while (pilihan != 0){
        tampilMenuUtama();
        cin >> pilihan;
        cout << endl;

        if (pilihan == 1){
            menuAnime(L);
        }else if (pilihan == 2){
            menuEpisode(L);
        }else if (pilihan == 3){
            printAll(L);
        }else if (pilihan == 4){
            menuFitur(L);
        }else if (pilihan == 0){
            cout << "Program selesai. Terima kasih!" << endl;
        }else{
            cout << "Pilihan tidak valid." << endl;
        }
    }

    return 0;
}