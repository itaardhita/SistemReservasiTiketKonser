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

// Delete pengunjung P dari single linked list (pakai pointer bantu di belakang)
void deletePengunjung(ListPengunjung &L, adrPengunjung P) {
    if (P == NULL || L.first == NULL) {
        return;
    }
    if (L.first == P) {                         // elemen pertama
        L.first = P->next;
    } else {
        adrPengunjung prec = L.first;
        while (prec != NULL && prec->next != P) {
            prec = prec->next;
        }
        if (prec == NULL) {                     // P tidak ada di list
            return;
        }
        prec->next = P->next;
    }
    P->next = NULL;
    delete P;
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
