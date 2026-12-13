#ifndef PROJECT_H_INCLUDED
#define PROJECT_H_INCLUDED
using namespace std;

typedef struct elemenAnime *adrAnime;
typedef struct elemenEpisode *adrEpisode;

struct Anime{
    string judul;
    string genre;
    int jumlhEpisode;
};

struct Episode{
    int noEpisode;
    string judulEps;
    float rating;
    bool statusTonton;
};

struct elemenEpisode{
    Episode info;
    adrEpisode next;
    adrEpisode prev;
};

struct elemenAnime{
    Anime info;
    adrAnime next;
    adrAnime prev;
    adrEpisode firstChild;
};

struct ListAnime{
    adrAnime first;
    adrAnime last;
};

//OPERASI DASAR
void createList(ListAnime &L);
bool isEmptyParent(ListAnime L);
bool isEmptyChild(adrAnime p);

//PARENT LIST
adrAnime allocateAnime(string judul, string genre);
void insertAnime(ListAnime &L, adrAnime p); //insert last
void deleteAnime(ListAnime &L, adrAnime p);
void deleteAllEpisodes(adrAnime p);
adrAnime findAnime(ListAnime L, string judul);
void printAnime(ListAnime L);

//CHILD LIST
adrEpisode allocateEpisode(int noEpisode, string judulEps, float rating, bool statusTonton);
void insertEpisode(adrAnime p, adrEpisode e);
bool deleteEpisode(adrAnime p, adrEpisode e);
adrEpisode findEpisode(adrAnime p, int noEpisode);
void printEpisode(adrAnime p);

//PRINT ALL
void printAll(ListAnime L);

//FITUR TAMBAHAN
void updateAnimeGenre(ListAnime &L, string judul, string genreBaru);
void updateEpisodeStatusAndRating(ListAnime &L, string judul, int noEps);
void printWatchProgress(ListAnime L, string judul);
void findAnimeByGenre(ListAnime L, string genre);
void showTopEpisode(ListAnime L);

#endif // PROJECT_H_INCLUDED
