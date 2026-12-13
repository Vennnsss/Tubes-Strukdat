#include <iostream>
#include "Project.h"
using namespace std;


//OPERASI DASAR
void createList(ListAnime &L){
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyParent(ListAnime L){
    return L.first == nullptr && L.last == nullptr;
}

bool isEmptyChild(adrAnime p){
    return p->firstChild == nullptr;
}

// ===================== PARENT LIST =====================
adrAnime allocateAnime(string judul, string genre){
    adrAnime p = new elemenAnime;
    p->info.judul = judul;
    p->info.genre = genre;
    p->info.jumlhEpisode = 0;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstChild = nullptr;
    return p;
}

void insertAnime(ListAnime &L, adrAnime p){
    if (findAnime(L, p->info.judul) != nullptr){
        cout << "Anime dengan judul " << p->info.judul << " sudah ada dalam daftar." << endl;
        return;
    }

    if (isEmptyParent(L)){
        L.first = p;
        L.last = p;
    }else{
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
}

void deleteAnime(ListAnime &L, adrAnime p){
    if (isEmptyParent(L)){
        cout << "List kosong, tidak ada yang dihapus." << endl;
        return;
    }

    if (p == nullptr){
        cout << "Anime tidak ditemukan, tidak ada yang dihapus." << endl;
        return;
    }
    
    if (p == L.first && p == L.last){ //satu-satunya
        L.first = nullptr;
        L.last = nullptr;
    }else if (p == L.first){ //elemen pertama
        L.first = p->next;
        L.first->prev = nullptr;
    }else if (p == L.last){ //elemen terakhir
        L.last = p->prev;
        L.last->next = nullptr;
    }else{ //elemen tengah
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }

    p->next = nullptr;
    p->prev = nullptr;

    deleteAllEpisodes(p); //child ikut dihapus semua karena anime parent dihapus
    delete p;
}    

void deleteAllEpisodes(adrAnime p){
    while (p->firstChild != nullptr){
        adrEpisode q = p->firstChild;
        p->firstChild = q->next;
        delete q;
    }
    p->info.jumlhEpisode = 0; 
}

adrAnime findAnime(ListAnime L, string judul){
    adrAnime p = L.first;
    while (p != nullptr){
        if (p->info.judul == judul){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void printAnime(ListAnime L){
    if (isEmptyParent(L)){
        cout << "Daftar anime kosong." << endl;
    }else {
        adrAnime p = L.first;
        int no = 1;
        while (p != nullptr){
            cout << no << ". " << p->info.judul << endl;
            cout << "Genre: " << p->info.genre << endl;
            cout << "Total Episode: " << p->info.jumlhEpisode << endl;
            p = p->next;
            no++;
        }

    }
}

// ===================== CHILD LIST =====================
adrEpisode allocateEpisode(int noEpisode, string judulEps, float rating, bool statusTonton){
    adrEpisode q = new elemenEpisode;
    q->info.noEpisode = noEpisode;
    q->info.judulEps = judulEps;
    q->info.statusTonton = statusTonton;

    if (statusTonton){
        q->info.rating = rating;
    }else{
        q->info.rating = 0.0;
    }

    q->next = nullptr;
    q->prev = nullptr;
    return q;
}

adrEpisode findEpisode(adrAnime p, int noEpisode){
    if (p == nullptr){
        return nullptr;
    }
    
    adrEpisode q = p->firstChild;
    while (q != nullptr){
        if (q->info.noEpisode == noEpisode){
            return q;
        }
        q = q->next;
    }
    return nullptr;
}

void insertEpisode(adrAnime p, adrEpisode q){
    if (p == nullptr || q == nullptr){
        cout << "Anime atau episode tidak valid." << endl;
        return;
    }
    
    // nomor episode harus lebih dari 0
    if (q->info.noEpisode < 1){
        cout << "Nomor episode harus lebih dari 0." << endl;
        return;
    }

    // cek dulu nomor episodenya ada yang sama atau tidak
    if (findEpisode(p, q->info.noEpisode) != nullptr){
        cout << "Episode dengan nomor " << q->info.noEpisode << " sudah ada dalam daftar." << endl;
        delete q;
        return;
    }

    // validasi rating sesuai ketentuan (1.0 - 5.0)
    if (q->info.statusTonton == false){
        q->info.rating = 0.0;
    }else{
        while (q->info.rating < 1.0 || q->info.rating > 5.0){
            cout << "Masukkan rating episode (1.0 - 5.0): ";
            cin >> q->info.rating;
        }
    }

    if (isEmptyChild(p)){
        p->firstChild = q;
    }else if (q->info.noEpisode < p->firstChild->info.noEpisode){ // sebelum elemen pertama
        q->next = p->firstChild;
        p->firstChild->prev = q;
        p->firstChild = q;
    }else{ // sisip tengah atau belakang
        adrEpisode r = p->firstChild;
        while (r->next != nullptr && r->next->info.noEpisode < q->info.noEpisode){
            r = r->next;
        }
        q->next = r->next;
        q->prev = r;
        if (r->next != nullptr){
            r->next->prev = q;
        }
        r->next = q;
    }

    p->info.jumlhEpisode++;
    cout << "Episode berhasil ditambahkan." << endl;
}

bool deleteEpisode(adrAnime p, adrEpisode q){
    if (p == nullptr){
        return false;
    }
    if (isEmptyChild(p)){
        cout << "List episode kosong, tidak ada yang dihapus." << endl;
        return false;
    }
    
    if (q == nullptr){
        cout << "Episode tidak ditemukan, tidak ada yang dihapus." << endl;
        return false;
    }
    
    if (q == p->firstChild && p->firstChild->next == nullptr){ //satu-satunya
        p->firstChild = nullptr;
    }else if (q == p->firstChild){ //elemen pertama
        p->firstChild = q->next;
        p->firstChild->prev = nullptr;
    }else if (q->next == nullptr){ //elemen terakhir
        q->prev->next = nullptr;
    }else{ //elemen tengah
        q->prev->next = q->next;
        q->next->prev = q->prev;
    }

    q->next = nullptr;
    q->prev = nullptr;

    delete q; //hapus elemen episode
    p->info.jumlhEpisode--;
    return true;
}

void printEpisode(adrAnime p){
    if (isEmptyChild(p)){
        cout << "Daftar episode kosong." << endl;
    }else{
        adrEpisode q = p->firstChild;
        string teksStatus;

        while (q != nullptr){
            if (q->info.statusTonton){
                teksStatus = "Sudah ditonton";
            }else{
                teksStatus = "Belum ditonton";
            }

            cout << "   Eps " << q->info.noEpisode << ": " << q->info.judulEps
                 << " | Rating: " << q->info.rating
                 << " | " << teksStatus << endl;
            q = q->next;
        }
    }
}

//===================== PRINT ALL =====================
void printAll(ListAnime L){
    if (isEmptyParent(L)){
        cout << "Daftar anime kosong." << endl;
    }else{
        adrAnime p = L.first;
        int no = 1;
        while (p != nullptr){
            cout << no << ". " << p->info.judul << endl;
            cout << "Genre: " << p->info.genre << endl;
            cout << "Total Episode: " << p->info.jumlhEpisode << endl;
            printEpisode(p);
            p = p->next;
            no++;
        }
    }
}

//  ===================== FITUR TAMBAHAN =====================

// mengubah genre anime berdasarkan judul anime
void updateAnimeGenre(ListAnime &L, string judul, string genreBaru){
    adrAnime p = findAnime(L, judul);
    if (p != nullptr){
        p->info.genre = genreBaru;
        cout << "Genre anime dengan judul " << judul << " berhasil diubah menjadi " << genreBaru << "." << endl;
    }else{
        cout << "Anime dengan judul " << judul << " tidak ditemukan." << endl;
    }
}

// mengubah status tonton dan rating episode berdasarkan judul anime dan nomor episode
void updateEpisodeStatusAndRating(ListAnime &L, string judul, int noEpisode){
    adrAnime p = findAnime(L, judul);
    if (p == nullptr){
        cout << "Anime dengan judul " << judul << " tidak ditemukan." << endl;
        return;
    }

    adrEpisode q = findEpisode(p, noEpisode);
    if (q == nullptr){
        cout << "Episode dengan nomor " << noEpisode << " tidak ditemukan dalam anime " << judul << "." << endl;
        return;
    }

    if (q->info.statusTonton == false){
        float ratingBaru = 0.0;
        while (ratingBaru < 1.0 || ratingBaru > 5.0){
            cout << "Masukkan rating episode (1.0 - 5.0): ";
            cin >> ratingBaru;
        }
        q->info.rating = ratingBaru;
        q->info.statusTonton = true;
        cout << "Episode " << noEpisode << " berhasil diubah menjadi Sudah ditonton." << endl;
    }else{
        q->info.rating = 0.0;
        q->info.statusTonton = false;
        cout << "Episode " << noEpisode << " berhasil diubah menjadi Belum ditonton (rating menjadi 0)." << endl;
    }
}

// Mengambil progres tonton dari anime tertentu
void printWatchProgress(ListAnime L, string judul){
    adrAnime p = findAnime(L, judul);
    if (p == nullptr){
        cout << "Anime dengan judul " << judul << " tidak ditemukan." << endl;
        return;
    }

    if (p->info.jumlhEpisode == 0){
        cout << "Anime " << judul << " belum memiliki episode tercatat. Progres: 0%" << endl;
        return;
    }

    int sudahDitonton = 0;
    adrEpisode q = p->firstChild;
    while (q != nullptr){
        if (q->info.statusTonton == true){
            sudahDitonton++;
        }
        q = q->next;
    }

    // Menghitung persentase progres tonton
    float persen = (sudahDitonton * 100.0) / p->info.jumlhEpisode;

    cout << "Progres " << judul << ": " << sudahDitonton << " dari " << p->info.jumlhEpisode
         << " episode sudah ditonton (" << persen << "%)" << endl;
}

// menampilkan daftar anime berdasarkan genre
void findAnimeByGenre(ListAnime L, string genre){
    if (isEmptyParent(L)){
        cout << "Daftar anime kosong." << endl;
        return;
    }

    adrAnime p = L.first;
    int jumlah = 0;
    while (p != nullptr){
        if (p->info.genre == genre){
            jumlah++;
            cout << jumlah << ". " << p->info.judul
                 << " (Total Episode: " << p->info.jumlhEpisode << ")" << endl;
        }
        p = p->next;
    }

    if (jumlah == 0){
        cout << "Tidak ada anime dengan genre " << genre << "." << endl;
    }
}

// menampilkan semua episode dengan rating >= 4.0
void showTopEpisode(ListAnime L){
    if (isEmptyParent(L)){
        cout << "Daftar anime kosong." << endl;
        return;
    }

    adrAnime p = L.first;
    int jumlah = 0;

    while (p != nullptr){ // loop luar menelusuri parent (anime)
        adrEpisode q = p->firstChild;
        while (q != nullptr){ // loop dalam menelusuri child (episode)
            if (q->info.statusTonton == true && q->info.rating >= 4.0){
                jumlah++;
                cout << jumlah << ". [" << p->info.judul << "] Eps " << q->info.noEpisode
                     << ": " << q->info.judulEps << " | Rating: " << q->info.rating << endl;
            }
            q = q->next;
        }
        p = p->next;
    }

    if (jumlah == 0){
        cout << "Belum ada episode sudah ditonton dengan rating >= 4.0." << endl;
    }
}