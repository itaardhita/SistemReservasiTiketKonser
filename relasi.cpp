#include "relasi.h"
#include <cctype>

static string normalisasiKursi(string kursi) {
    const char *spasi = " \t\r\n\f\v";
    size_t awal = kursi.find_first_not_of(spasi);
    if (awal == string::npos) {
        return "";
    }

    size_t akhir = kursi.find_last_not_of(spasi);
    kursi = kursi.substr(awal, akhir - awal + 1);
    for (char &huruf : kursi) {
        huruf = static_cast<char>(std::toupper(static_cast<unsigned char>(huruf)));
    }
    return kursi;
}

void createListRelasi(ListRelasi &L) {
    L.first = NULL;
}

adrRelasi createElmRelasi(InfoRelasi x, adrKonser parent, adrPengunjung child) {
    adrRelasi R = new elmRelasi;
    R->info = x;
    R->parent = parent;
    R->child = child;
    R->next = NULL;
    return R;
}

// Cari relasi antara parent dan child tertentu
adrRelasi findRelasi(ListRelasi L, adrKonser parent, adrPengunjung child) {
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->parent == parent && R->child == child) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

// Cek apakah nomor kursi sudah dipakai pada konser tertentu
adrRelasi findKursi(ListRelasi L, adrKonser parent, string kursi) {
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->parent == parent && R->info.nomorKursi == kursi) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

bool insertRelasi(ListRelasi &L, adrKonser parent, adrPengunjung child, InfoRelasi x) {
    if (parent == NULL) {
        cout << "Gagal: konser tidak ditemukan." << endl;
        return false;
    }
    if (child == NULL) {
        cout << "Gagal: pengunjung tidak ditemukan." << endl;
        return false;
    }
    if (findRelasi(L, parent, child) != NULL) {
        cout << "Gagal: pengunjung sudah memiliki tiket konser ini." << endl;
        return false;
    }
    x.nomorKursi = normalisasiKursi(x.nomorKursi);
    if (x.nomorKursi.empty()) {
        cout << "Gagal: nomor kursi wajib diisi." << endl;
        return false;
    }
    if (findKursi(L, parent, x.nomorKursi) != NULL) {
        cout << "Gagal: nomor kursi " << x.nomorKursi << " sudah dipakai." << endl;
        return false;
    }
    if (parent->info.terjual >= parent->info.kuota) {
        cout << "Gagal: kuota konser sudah penuh." << endl;
        return false;
    }

    adrRelasi R = createElmRelasi(x, parent, child);
    if (L.first == NULL) {
        L.first = R;
    } else {
        adrRelasi Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = R;
    }
    parent->info.terjual++;
    return true;
}

void showRelasi(adrRelasi R) {
    if (R == NULL) {
        return;
    }
    cout << "Konser     : " << R->parent->info.nama << " (" << R->parent->info.id << ")" << endl;
    cout << "Pengunjung : " << R->child->info.nama << " (" << R->child->info.id << ")" << endl;
    cout << "Kursi      : " << R->info.nomorKursi << endl;
    cout << "Kategori   : " << R->info.kategoriTiket << endl;
    cout << "Status     : " << R->info.statusBayar << endl;
}