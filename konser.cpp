#include "konser.h"

void createListKonser(ListKonser &L) {
    L.first = NULL;
    L.last = NULL;
}

adrKonser createElmKonser(infotypeKonser x) {
    adrKonser P = new elmKonser;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

// Insert last (pakai pointer last)
void insertLastKonser(ListKonser &L, adrKonser P) {
    if (L.first == NULL) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

// Delete konser P dari double linked list
void deleteKonser(ListKonser &L, adrKonser P) {
    if (P == NULL) {
        return;
    }
    if (L.first == P && L.last == P) {          // satu-satunya elemen
        L.first = NULL;
        L.last = NULL;
    } else if (L.first == P) {                  // elemen pertama
        L.first = P->next;
        L.first->prev = NULL;
    } else if (L.last == P) {                   // elemen terakhir
        L.last = P->prev;
        L.last->next = NULL;
    } else {                                    // elemen tengah
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }
    P->next = NULL;
    P->prev = NULL;
    delete P;
}

// Cari konser berdasarkan ID, return NULL jika tidak ada
adrKonser findKonser(ListKonser L, string id) {
    adrKonser P = L.first;
    while (P != NULL) {
        if (P->info.id == id) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void showAllKonser(ListKonser L) {
    if (L.first == NULL) {
        cout << "Data konser masih kosong." << endl;
        return;
    }
    adrKonser P = L.first;
    int no = 1;
    cout << "=== DAFTAR KONSER ===" << endl;
    while (P != NULL) {
        cout << no << ". ID       : " << P->info.id << endl;
        cout << "   Nama     : " << P->info.nama << endl;
        cout << "   Lokasi   : " << P->info.lokasi << endl;
        cout << "   Tanggal  : " << P->info.tanggal << endl;
        cout << "   Harga    : Rp" << P->info.harga << endl;
        cout << "   Terjual  : " << P->info.terjual << "/" << P->info.kuota << endl;
        P = P->next;
        no++;
    }
}
