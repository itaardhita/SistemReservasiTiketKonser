#ifndef RELASI_H
#define RELASI_H

#include "konser.h"
#include "pengunjung.h"

// ===== LIST RELASI: TIKET (Single Linked List) =====
struct InfoRelasi {
    string nomorKursi;     // contoh: A12 (disimpan huruf besar)
    string kategoriTiket;  // VIP / Festival / CAT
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

// ----- Progress 2 -----
// spek (d): hapus semua relasi milik konser, baru lepas konser dari list.
// Mengembalikan true jika konser ditemukan dan dihapus.
bool deleteKonserDanRelasi(ListKonser &LK, ListRelasi &LR, string idKonser);
// spek (e): hapus semua relasi milik pengunjung (terjual tiap konser -1 per tiket),
// baru lepas pengunjung dari list.
bool deletePengunjungDanRelasi(ListPengunjung &LP, ListRelasi &LR, string idPengunjung);
// spek (f): batalkan tiket; kursi bebas kembali dan terjual konser -1.
bool deleteRelasi(ListRelasi &LR, adrKonser parent, adrPengunjung child);
// spek (l)
void showPengunjungDariKonser(ListRelasi L, adrKonser parent);
// spek (m)
void showKonserDariPengunjung(ListRelasi L, adrPengunjung child);
// spek (n)
void showAllKonserBesertaPengunjung(ListKonser LK, ListRelasi LR);
// spek (p)
int countPengunjungKonser(ListRelasi L, adrKonser parent);
// spek (q)
int countKonserPengunjung(ListRelasi L, adrPengunjung child);


// ----- Progress 3 -----
// spek (o): tiap pengunjung beserta konser yang dibeli dan info tiketnya
void showAllPengunjungBesertaKonser(ListPengunjung LP, ListRelasi LR);
// spek (r): jumlah pengunjung yang belum memiliki tiket sama sekali
int countPengunjungTanpaTiket(ListPengunjung LP, ListRelasi LR);
// spek (s): jumlah konser yang belum memiliki pembeli
int countKonserTanpaPembeli(ListKonser LK, ListRelasi LR);
// spek (t-1): ganti konser pada tiket milik child (konserLama -> konserBaru).
// Nomor kursi harus diisi ulang karena kursi milik konser lama tidak berlaku di konser baru.
// terjual konser lama -1, terjual konser baru +1.
bool editRelasiGantiKonser(ListRelasi &LR, adrKonser konserLama, adrPengunjung child,
                           adrKonser konserBaru, string kursiBaru);
// spek (t-2): ganti pengunjung pada tiket milik parent (childLama -> childBaru).
// Kursi, kategori, status tetap; terjual tidak berubah.
bool editRelasiGantiPengunjung(ListRelasi &LR, adrKonser parent,
                               adrPengunjung childLama, adrPengunjung childBaru);

#endif
