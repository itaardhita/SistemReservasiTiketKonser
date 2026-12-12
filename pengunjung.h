#ifndef PENGUNJUNG_H
#define PENGUNJUNG_H

#include <iostream>
#include <string>
using namespace std;

// ===== LIST CHILD: PENGUNJUNG (Single Linked List) =====
struct Pengunjung {
    string id;
    string nama;
    int usia;
    string membership;  // Regular / Silver / Gold
};

typedef Pengunjung infotypePengunjung;
typedef struct elmPengunjung *adrPengunjung;

struct elmPengunjung {
    infotypePengunjung info;
    adrPengunjung next;
};

struct ListPengunjung {
    adrPengunjung first;
};

void createListPengunjung(ListPengunjung &L);
adrPengunjung createElmPengunjung(infotypePengunjung x);
void insertLastPengunjung(ListPengunjung &L, adrPengunjung P);  // spek (b)
// spek (e): melepas P dari list lalu dealokasi.
// Relasi yang menunjuk ke P harus sudah dihapus lebih dulu (lihat relasi.h).
void deletePengunjung(ListPengunjung &L, adrPengunjung P);
adrPengunjung findPengunjung(ListPengunjung L, string id);      // spek (h)
void showAllPengunjung(ListPengunjung L);                       // spek (k)

#endif
