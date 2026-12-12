#ifndef KONSER_H
#define KONSER_H

#include <iostream>
#include <string>
using namespace std;

// ===== LIST PARENT: KONSER (Double Linked List) =====
struct Konser {
    string id;
    string nama;
    string lokasi;
    string tanggal;
    int harga;    // harga tiket (Rp)
    int kuota;    // kapasitas maksimal
    int terjual;  // jumlah tiket terjual
};

typedef Konser infotypeKonser;
typedef struct elmKonser *adrKonser;

struct elmKonser {
    infotypeKonser info;
    adrKonser next;
    adrKonser prev;
};

struct ListKonser {
    adrKonser first;
    adrKonser last;
};

void createListKonser(ListKonser &L);
adrKonser createElmKonser(infotypeKonser x);
void insertLastKonser(ListKonser &L, adrKonser P);   // spek (a)
// spek (d): melepas P dari list (first/last/tengah/satu elemen) lalu dealokasi.
// Relasi yang menunjuk ke P harus sudah dihapus lebih dulu (lihat relasi.h).
void deleteKonser(ListKonser &L, adrKonser P);
adrKonser findKonser(ListKonser L, string id);       // spek (g)
void showAllKonser(ListKonser L);                    // spek (j)

#endif
