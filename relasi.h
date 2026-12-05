#ifndef RELASI_H
#define RELASI_H

#include "konser.h"
#include "pengunjung.h"

// ===== LIST RELASI: TIKET (Single Linked List) =====
struct InfoRelasi {
    string nomorKursi;     // contoh: A12
    string kategoriTiket;  // VIP / Festival / Regular
    string statusBayar;    // Lunas / Belum
};

typedef struct elmRelasi *adrRelasi;

struct elmRelasi {
    InfoRelasi info;
    adrKonser parent;
    adrPengunjung child;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

void createListRelasi(ListRelasi &L);
adrRelasi createElmRelasi(InfoRelasi x, adrKonser parent, adrPengunjung child);
adrRelasi findRelasi(ListRelasi L, adrKonser parent, adrPengunjung child);  // spek (i)
adrRelasi findKursi(ListRelasi L, adrKonser parent, string kursi);
// spek (c): mengembalikan true jika berhasil, pesan gagal dicetak di dalam fungsi
bool insertRelasi(ListRelasi &L, adrKonser parent, adrPengunjung child, InfoRelasi x);
void showRelasi(adrRelasi R);

#endif
