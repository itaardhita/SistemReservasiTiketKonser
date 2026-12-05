#include "pengunjung.h"

void createListPengunjung(ListPengunjung &L) {
    L.first = NULL;
}

adrPengunjung createElmPengunjung(infotypePengunjung x) {
    adrPengunjung P = new elmPengunjung;
    P->info = x;
    P->next = NULL;
    return P;
}

// Insert last (telusuri sampai elemen terakhir)
void insertLastPengunjung(ListPengunjung &L, adrPengunjung P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrPengunjung Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrPengunjung findPengunjung(ListPengunjung L, string id) {
    adrPengunjung P = L.first;
    while (P != NULL) {
        if (P->info.id == id) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void showAllPengunjung(ListPengunjung L) {
    if (L.first == NULL) {
        cout << "Data pengunjung masih kosong." << endl;
        return;
    }
    adrPengunjung P = L.first;
    int no = 1;
    cout << "=== DAFTAR PENGUNJUNG ===" << endl;
    while (P != NULL) {
        cout << no << ". ID         : " << P->info.id << endl;
        cout << "   Nama       : " << P->info.nama << endl;
        cout << "   Usia       : " << P->info.usia << endl;
        cout << "   Membership : " << P->info.membership << endl;
        P = P->next;
        no++;
    }
}
