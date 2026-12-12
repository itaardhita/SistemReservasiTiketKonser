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

// ================= PROGRESS 2 =================

// Lepas elemen R dari List Relasi. prec = elemen sebelum R (NULL jika R elemen pertama).
// Jumlah terjual konser dikurangi 1 jika kurangiTerjual true.
static void lepasRelasi(ListRelasi &L, adrRelasi prec, adrRelasi R, bool kurangiTerjual) {
    if (prec == NULL) {
        L.first = R->next;
    } else {
        prec->next = R->next;
    }
    if (kurangiTerjual && R->parent != NULL && R->parent->info.terjual > 0) {
        R->parent->info.terjual--;
    }
    R->next = NULL;
    R->parent = NULL;
    R->child = NULL;
    delete R;
}

// Hapus semua relasi milik konser; mengembalikan jumlah relasi yang dihapus
static int hapusRelasiKonser(ListRelasi &L, adrKonser parent) {
    int jumlah = 0;
    adrRelasi prec = NULL;
    adrRelasi R = L.first;
    while (R != NULL) {
        adrRelasi berikut = R->next;
        if (R->parent == parent) {
            lepasRelasi(L, prec, R, false);  // konser ikut dihapus, terjual tak perlu diubah
            jumlah++;
        } else {
            prec = R;
        }
        R = berikut;
    }
    return jumlah;
}

// Hapus semua relasi milik pengunjung; terjual tiap konser -1 per tiket
static int hapusRelasiPengunjung(ListRelasi &L, adrPengunjung child) {
    int jumlah = 0;
    adrRelasi prec = NULL;
    adrRelasi R = L.first;
    while (R != NULL) {
        adrRelasi berikut = R->next;
        if (R->child == child) {
            lepasRelasi(L, prec, R, true);
            jumlah++;
        } else {
            prec = R;
        }
        R = berikut;
    }
    return jumlah;
}

// spek (d)
bool deleteKonserDanRelasi(ListKonser &LK, ListRelasi &LR, string idKonser) {
    adrKonser K = findKonser(LK, idKonser);
    if (K == NULL) {
        cout << "Gagal: konser tidak ditemukan." << endl;
        return false;
    }
    int jumlah = hapusRelasiKonser(LR, K);   // relasi dulu, agar tidak ada dangling pointer
    deleteKonser(LK, K);
   cout << "Konser berhasil dihapus (" << jumlah
     << " tiket ikut dibatalkan)." << endl;
    return true;
}

// spek (e)
bool deletePengunjungDanRelasi(ListPengunjung &LP, ListRelasi &LR, string idPengunjung) {
    adrPengunjung P = findPengunjung(LP, idPengunjung);
    if (P == NULL) {
        cout << "Gagal: pengunjung tidak ditemukan." << endl;
        return false;
    }
    int jumlah = hapusRelasiPengunjung(LR, P);
    deletePengunjung(LP, P);
    cout << "Pengunjung berhasil dihapus";
    if (jumlah > 0) {
        cout << " (" << jumlah << " tiket ikut dibatalkan)";
    }
    cout << "." << endl;
    return true;
}

// spek (f)
bool deleteRelasi(ListRelasi &LR, adrKonser parent, adrPengunjung child) {
    if (parent == NULL) {
        cout << "Gagal: konser tidak ditemukan." << endl;
        return false;
    }
    if (child == NULL) {
        cout << "Gagal: pengunjung tidak ditemukan." << endl;
        return false;
    }
    adrRelasi prec = NULL;
    adrRelasi R = LR.first;
    while (R != NULL && !(R->parent == parent && R->child == child)) {
        prec = R;
        R = R->next;
    }
    if (R == NULL) {
        cout << "Gagal: pengunjung belum memiliki tiket konser ini." << endl;
        return false;
    }
    lepasRelasi(LR, prec, R, true);
    cout << "Tiket berhasil dibatalkan." << endl;
    return true;
}

// spek (l)
void showPengunjungDariKonser(ListRelasi L, adrKonser parent) {
    cout << "=== PENGUNJUNG KONSER " << parent->info.nama << " (" << parent->info.id << ") ===" << endl;
    int no = 0;
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->parent == parent) {
            no++;
            cout << no << ". " << R->child->info.nama << " (" << R->child->info.id << ")" << endl;
            cout << "   Usia       : " << R->child->info.usia << endl;
            cout << "   Membership : " << R->child->info.membership << endl;
            cout << "   Kursi      : " << R->info.nomorKursi << endl;
            cout << "   Kategori   : " << R->info.kategoriTiket << endl;
            cout << "   Status     : " << R->info.statusBayar << endl;
        }
        R = R->next;
    }
    if (no == 0) {
        cout << "Belum ada pengunjung." << endl;
    }
}

// spek (m)
void showKonserDariPengunjung(ListRelasi L, adrPengunjung child) {
    cout << "=== KONSER PENGUNJUNG " << child->info.nama << " (" << child->info.id << ") ===" << endl;
    int no = 0;
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->child == child) {
            no++;
            cout << no << ". " << R->parent->info.nama << " (" << R->parent->info.id << ")" << endl;
            cout << "   Lokasi     : " << R->parent->info.lokasi << endl;
            cout << "   Tanggal    : " << R->parent->info.tanggal << endl;
            cout << "   Kursi      : " << R->info.nomorKursi << endl;
            cout << "   Kategori   : " << R->info.kategoriTiket << endl;
            cout << "   Status     : " << R->info.statusBayar << endl;
        }
        R = R->next;
    }
    if (no == 0) {
        cout << "Belum membeli tiket konser apa pun." << endl;
    }
}

// spek (n)
void showAllKonserBesertaPengunjung(ListKonser LK, ListRelasi LR) {
    if (LK.first == NULL) {
        cout << "Data konser masih kosong." << endl;
        return;
    }
    cout << "=== KONSER BESERTA PENGUNJUNG ===" << endl;
    adrKonser K = LK.first;
    while (K != NULL) {
        cout << "Konser: " << K->info.nama << " (" << K->info.id << ") - "
             << K->info.terjual << "/" << K->info.kuota << endl;
        int no = 0;
        adrRelasi R = LR.first;
        while (R != NULL) {
            if (R->parent == K) {
                no++;
                cout << "  " << no << ". " << R->child->info.nama << " (" << R->child->info.id << ")"
                     << " | Kursi " << R->info.nomorKursi
                     << " | " << R->info.kategoriTiket
                     << " | " << R->info.statusBayar << endl;
            }
            R = R->next;
        }
        if (no == 0) {
            cout << "  Belum ada pengunjung." << endl;
        }
        K = K->next;
    }
}

// spek (p)
int countPengunjungKonser(ListRelasi L, adrKonser parent) {
    int jumlah = 0;
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->parent == parent) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

// spek (q)
int countKonserPengunjung(ListRelasi L, adrPengunjung child) {
    int jumlah = 0;
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->child == child) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

// ================= PROGRESS 3 =================

// spek (o)
void showAllPengunjungBesertaKonser(ListPengunjung LP, ListRelasi LR) {
    if (LP.first == NULL) {
        cout << "Data pengunjung masih kosong." << endl;
        return;
    }
    cout << "=== PENGUNJUNG BESERTA KONSER ===" << endl;
    adrPengunjung P = LP.first;
    while (P != NULL) {
        cout << "Pengunjung: " << P->info.nama << " (" << P->info.id << ") - "
             << P->info.membership << endl;
        int no = 0;
        adrRelasi R = LR.first;
        while (R != NULL) {
            if (R->child == P) {
                no++;
                cout << "  " << no << ". " << R->parent->info.nama << " (" << R->parent->info.id << ")"
                     << " | " << R->parent->info.lokasi
                     << " | " << R->parent->info.tanggal
                     << " | Kursi " << R->info.nomorKursi
                     << " | " << R->info.kategoriTiket
                     << " | " << R->info.statusBayar << endl;
            }
            R = R->next;
        }
        if (no == 0) {
            cout << "  Belum membeli tiket konser apa pun." << endl;
        }
        P = P->next;
    }
}

// spek (r)
int countPengunjungTanpaTiket(ListPengunjung LP, ListRelasi LR) {
    int jumlah = 0;
    adrPengunjung P = LP.first;
    while (P != NULL) {
        if (countKonserPengunjung(LR, P) == 0) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

// spek (s)
int countKonserTanpaPembeli(ListKonser LK, ListRelasi LR) {
    int jumlah = 0;
    adrKonser K = LK.first;
    while (K != NULL) {
        if (countPengunjungKonser(LR, K) == 0) {
            jumlah++;
        }
        K = K->next;
    }
    return jumlah;
}

// spek (t-1)
bool editRelasiGantiKonser(ListRelasi &LR, adrKonser konserLama, adrPengunjung child,
                           adrKonser konserBaru, string kursiBaru) {
    if (konserLama == NULL) {
        cout << "Gagal: konser asal tidak ditemukan." << endl;
        return false;
    }
    if (child == NULL) {
        cout << "Gagal: pengunjung tidak ditemukan." << endl;
        return false;
    }
    if (konserBaru == NULL) {
        cout << "Gagal: konser tujuan tidak ditemukan." << endl;
        return false;
    }
    adrRelasi R = findRelasi(LR, konserLama, child);
    if (R == NULL) {
        cout << "Gagal: pengunjung belum memiliki tiket konser asal." << endl;
        return false;
    }
    if (konserLama == konserBaru) {
        cout << "Gagal: konser tujuan sama dengan konser asal." << endl;
        return false;
    }
    if (findRelasi(LR, konserBaru, child) != NULL) {
        cout << "Gagal: pengunjung sudah memiliki tiket konser tujuan." << endl;
        return false;
    }
    kursiBaru = normalisasiKursi(kursiBaru);
    if (kursiBaru.empty()) {
        cout << "Gagal: nomor kursi wajib diisi." << endl;
        return false;
    }
    if (findKursi(LR, konserBaru, kursiBaru) != NULL) {
        cout << "Gagal: nomor kursi " << kursiBaru << " sudah dipakai di konser tujuan." << endl;
        return false;
    }
    if (konserBaru->info.terjual >= konserBaru->info.kuota) {
        cout << "Gagal: kuota konser tujuan sudah penuh." << endl;
        return false;
    }

    if (konserLama->info.terjual > 0) {
        konserLama->info.terjual--;
    }
    konserBaru->info.terjual++;
    R->parent = konserBaru;
    R->info.nomorKursi = kursiBaru;
    cout << "Tiket berhasil dipindah ke konser " << konserBaru->info.nama << "." << endl;
    return true;
}

// spek (t-2)
bool editRelasiGantiPengunjung(ListRelasi &LR, adrKonser parent,
                               adrPengunjung childLama, adrPengunjung childBaru) {
    if (parent == NULL) {
        cout << "Gagal: konser tidak ditemukan." << endl;
        return false;
    }
    if (childLama == NULL) {
        cout << "Gagal: pengunjung asal tidak ditemukan." << endl;
        return false;
    }
    if (childBaru == NULL) {
        cout << "Gagal: pengunjung tujuan tidak ditemukan." << endl;
        return false;
    }
    adrRelasi R = findRelasi(LR, parent, childLama);
    if (R == NULL) {
        cout << "Gagal: pengunjung asal belum memiliki tiket konser ini." << endl;
        return false;
    }
    if (childLama == childBaru) {
        cout << "Gagal: pengunjung tujuan sama dengan pengunjung asal." << endl;
        return false;
    }
    if (findRelasi(LR, parent, childBaru) != NULL) {
        cout << "Gagal: pengunjung tujuan sudah memiliki tiket konser ini." << endl;
        return false;
    }
    R->child = childBaru;
    cout << "Tiket berhasil dialihkan ke " << childBaru->info.nama << "." << endl;
    return true;
}
