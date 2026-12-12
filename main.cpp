#include "relasi.h"
#include <vector>
#include <stdexcept>

// ===== Fungsi bantu input (semua mengembalikan false jika input ditutup/EOF) =====

// Baca satu baris teks (boleh kosong)
bool inputString(const string &label, string &nilai) {
    cout << label;
    return static_cast<bool>(getline(cin, nilai));
}

// Baca teks yang tidak boleh kosong / hanya spasi
bool inputTeksWajib(const string &label, string &nilai) {
    while (true) {
        if (!inputString(label, nilai)) {
            return false;
        }
        if (nilai.find_first_not_of(" \t\r\n\v\f") != string::npos) {
            return true;
        }
        cout << "Kolom ini wajib diisi." << endl;
    }
}

// ID dibaca dengan aturan yang sama di setiap menu.
bool inputID(const string &label, string &id) {
    if (!inputTeksWajib(label, id)) {
        return false;
    }
    const char *spasi = " \t\r\n\v\f";
    size_t awal = id.find_first_not_of(spasi);
    size_t akhir = id.find_last_not_of(spasi);
    id = id.substr(awal, akhir - awal + 1);
    return true;
}

// Baca bilangan bulat >= minimal
bool inputInt(const string &label, int &nilai, int minimal = 0) {
    string s;
    while (true) {
        cout << label;
        if (!getline(cin, s)) {
            return false;
        }
        if (s.empty() || s.find_first_not_of("0123456789") != string::npos) {
            cout << "Input harus berupa angka." << endl;
            continue;
        }
        try {
            nilai = stoi(s);
        } catch (const std::out_of_range &) {
            cout << "Angka terlalu besar, coba lagi." << endl;
            continue;
        }
        if (nilai < minimal) {
            cout << "Angka minimal " << minimal << "." << endl;
            continue;
        }
        return true;
    }
}

// Pilih salah satu opsi lewat nomor; mengembalikan "" jika input ditutup
string inputPilihan(const string &label, const vector<string> &opsi) {
    cout << label << endl;
    for (size_t i = 0; i < opsi.size(); i++) {
        cout << i + 1 << ". " << opsi[i] << endl;
    }

    string nomor;
    while (true) {
        cout << "Pilih nomor: ";
        if (!getline(cin, nomor)) {
            return "";
        }
        for (size_t i = 0; i < opsi.size(); i++) {
            if (nomor == to_string(i + 1)) {
                return opsi[i];
            }
        }
        cout << "Masukkan nomor dari 1 sampai " << opsi.size() << "." << endl;
    }
}

void menu() {
    cout << endl;
    cout << "===== SISTEM RESERVASI TIKET KONSER =====" << endl;
    cout << " 1. Insert konser" << endl;
    cout << " 2. Insert pengunjung" << endl;
    cout << " 3. Insert relasi (beli tiket)" << endl;
    cout << " 4. Find konser" << endl;
    cout << " 5. Find pengunjung" << endl;
    cout << " 6. Find relasi (cek tiket)" << endl;
    cout << " 7. Show all konser" << endl;
    cout << " 8. Show all pengunjung" << endl;
    cout << " 9. Delete konser (relasinya ikut dihapus)" << endl;
    cout << "10. Delete pengunjung (relasinya ikut dihapus)" << endl;
    cout << "11. Delete relasi (batalkan tiket)" << endl;
    cout << "12. Show pengunjung dari konser tertentu" << endl;
    cout << "13. Show konser dari pengunjung tertentu" << endl;
    cout << "14. Show setiap konser beserta pengunjung" << endl;
    cout << "15. Count jumlah pengunjung suatu konser" << endl;
    cout << "16. Count jumlah konser yang dibeli pengunjung" << endl;
    cout << "17. Show setiap pengunjung beserta konser" << endl;
    cout << "18. Count pengunjung yang belum punya tiket" << endl;
    cout << "19. Count konser yang belum punya pembeli" << endl;
    cout << "20. Edit relasi (ganti konser / ganti pengunjung)" << endl;
    cout << " 0. Keluar" << endl;
}

int main() {
    ListKonser LK;
    ListPengunjung LP;
    ListRelasi LR;
    createListKonser(LK);
    createListPengunjung(LP);
    createListRelasi(LR);

    int pilihan = -1;
    while (pilihan != 0) {
        menu();
        if (!inputInt("Pilih menu: ", pilihan)) {
            break;
        }
        cout << endl;

        if (pilihan == 1) {
            Konser k;
            if (!inputID("ID konser     : ", k.id)) {
                break;
            }
            if (findKonser(LK, k.id) != NULL) {
                cout << "Gagal: ID konser sudah ada." << endl;
            } else {
                if (!inputTeksWajib("Nama konser  : ", k.nama)) {
                    break;
                }
                if (!inputString("Lokasi       : ", k.lokasi)) {
                    break;
                }
                if (!inputString("Tanggal      : ", k.tanggal)) {
                    break;
                }
                if (!inputInt("Harga tiket   : ", k.harga)) {
                    break;
                }
                if (!inputInt("Kuota         : ", k.kuota, 1)) {
                    break;
                }
                k.terjual = 0;
                insertLastKonser(LK, createElmKonser(k));
                cout << "Konser berhasil ditambahkan." << endl;
            }
        } else if (pilihan == 2) {
            Pengunjung p;
            if (!inputID("ID pengunjung : ", p.id)) {
                break;
            }
            if (findPengunjung(LP, p.id) != NULL) {
                cout << "Gagal: ID pengunjung sudah ada." << endl;
            } else {
                if (!inputTeksWajib("Nama          : ", p.nama)) {
                    break;
                }
                if (!inputInt("Usia          : ", p.usia, 1)) {
                    break;
                }
                p.membership = inputPilihan("Membership", {"Regular", "Silver", "Gold"});
                if (p.membership.empty()) {
                    break;
                }
                insertLastPengunjung(LP, createElmPengunjung(p));
                cout << "Pengunjung berhasil ditambahkan." << endl;
            }
        } else if (pilihan == 3) {
            string idK, idP;
            if (!inputID("ID konser     : ", idK) || !inputID("ID pengunjung : ", idP)) {
                break;
            }
            adrKonser K = findKonser(LK, idK);
            adrPengunjung P = findPengunjung(LP, idP);
            if (K == NULL || P == NULL) {
                // insertRelasi akan mencetak pesan gagal yang sesuai
                InfoRelasi kosong;
                insertRelasi(LR, K, P, kosong);
            } else {
                InfoRelasi x;
                if (!inputString("Nomor kursi (cth A12)       : ", x.nomorKursi)) {
                    break;
                }
                x.kategoriTiket = inputPilihan("Kategori tiket", {"VIP", "Festival", "CAT"});
                if (x.kategoriTiket.empty()) {
                    break;
                }
                x.statusBayar = inputPilihan("Status bayar", {"Lunas", "Belum"});
                if (x.statusBayar.empty()) {
                    break;
                }
                if (insertRelasi(LR, K, P, x)) {
                    cout << "Tiket berhasil dipesan." << endl;
                }
            }
        } else if (pilihan == 4) {
            string id;
            if (!inputID("ID konser yang dicari: ", id)) {
                break;
            }
            adrKonser K = findKonser(LK, id);
            if (K == NULL) {
                cout << "Konser tidak ditemukan." << endl;
            } else {
                cout << "Nama    : " << K->info.nama << endl;
                cout << "Lokasi  : " << K->info.lokasi << endl;
                cout << "Tanggal : " << K->info.tanggal << endl;
                cout << "Harga   : Rp" << K->info.harga << endl;
                cout << "Terjual : " << K->info.terjual << "/" << K->info.kuota << endl;
            }
        } else if (pilihan == 5) {
            string id;
            if (!inputID("ID pengunjung yang dicari: ", id)) {
                break;
            }
            adrPengunjung P = findPengunjung(LP, id);
            if (P == NULL) {
                cout << "Pengunjung tidak ditemukan." << endl;
            } else {
                cout << "Nama       : " << P->info.nama << endl;
                cout << "Usia       : " << P->info.usia << endl;
                cout << "Membership : " << P->info.membership << endl;
            }
        } else if (pilihan == 6) {
            string idK, idP;
            if (!inputID("ID konser     : ", idK) || !inputID("ID pengunjung : ", idP)) {
                break;
            }
            adrKonser K = findKonser(LK, idK);
            adrPengunjung P = findPengunjung(LP, idP);
            if (K == NULL || P == NULL) {
                cout << "Konser atau pengunjung tidak ditemukan." << endl;
            } else {
                adrRelasi R = findRelasi(LR, K, P);
                if (R == NULL) {
                    cout << "Pengunjung belum memiliki tiket konser ini." << endl;
                } else {
                    cout << "Relasi ditemukan:" << endl;
                    showRelasi(R);
                }
            }
        } else if (pilihan == 7) {
            showAllKonser(LK);
        } else if (pilihan == 8) {
            showAllPengunjung(LP);
        } else if (pilihan == 9) {
            string id;
            if (!inputID("ID konser yang dihapus: ", id)) {
                break;
            }
            deleteKonserDanRelasi(LK, LR, id);
        } else if (pilihan == 10) {
            string id;
            if (!inputID("ID pengunjung yang dihapus: ", id)) {
                break;
            }
            deletePengunjungDanRelasi(LP, LR, id);
        } else if (pilihan == 11) {
            string idK, idP;
            if (!inputID("ID konser     : ", idK) || !inputID("ID pengunjung : ", idP)) {
                break;
            }
            deleteRelasi(LR, findKonser(LK, idK), findPengunjung(LP, idP));
        } else if (pilihan == 12) {
            string id;
            if (!inputID("ID konser     : ", id)) {
                break;
            }
            adrKonser K = findKonser(LK, id);
            if (K == NULL) {
                cout << "Konser tidak ditemukan." << endl;
            } else {
                showPengunjungDariKonser(LR, K);
            }
        } else if (pilihan == 13) {
            string id;
            if (!inputID("ID pengunjung : ", id)) {
                break;
            }
            adrPengunjung P = findPengunjung(LP, id);
            if (P == NULL) {
                cout << "Pengunjung tidak ditemukan." << endl;
            } else {
                showKonserDariPengunjung(LR, P);
            }
        } else if (pilihan == 14) {
            showAllKonserBesertaPengunjung(LK, LR);
        } else if (pilihan == 15) {
            string id;
            if (!inputID("ID konser     : ", id)) {
                break;
            }
            adrKonser K = findKonser(LK, id);
            if (K == NULL) {
                cout << "Konser tidak ditemukan." << endl;
            } else {
                cout << "Jumlah pengunjung konser " << K->info.nama << ": "
                     << countPengunjungKonser(LR, K) << endl;
            }
        } else if (pilihan == 16) {
            string id;
            if (!inputID("ID pengunjung : ", id)) {
                break;
            }
            adrPengunjung P = findPengunjung(LP, id);
            if (P == NULL) {
                cout << "Pengunjung tidak ditemukan." << endl;
            } else {
                cout << "Jumlah konser yang dibeli " << P->info.nama << ": "
                     << countKonserPengunjung(LR, P) << endl;
            }
        } else if (pilihan == 17) {
            showAllPengunjungBesertaKonser(LP, LR);
        } else if (pilihan == 18) {
            cout << "Jumlah pengunjung tanpa tiket: " << countPengunjungTanpaTiket(LP, LR) << endl;
        } else if (pilihan == 19) {
            cout << "Jumlah konser tanpa pembeli: " << countKonserTanpaPembeli(LK, LR) << endl;
        } else if (pilihan == 20) {
            string jenis = inputPilihan("Jenis edit", {"Ganti konser pada tiket", "Ganti pengunjung pada tiket"});
            if (jenis.empty()) {
                break;
            }
            if (jenis == "Ganti konser pada tiket") {
                string idLama, idP, idBaru, kursi;
                if (!inputID("ID konser asal   : ", idLama) || !inputID("ID pengunjung   : ", idP)
                    || !inputID("ID konser tujuan : ", idBaru)
                    || !inputString("Nomor kursi baru (cth A12): ", kursi)) {
                    break;
                }
                editRelasiGantiKonser(LR, findKonser(LK, idLama), findPengunjung(LP, idP),
                                      findKonser(LK, idBaru), kursi);
            } else {
                string idK, idLama, idBaru;
                if (!inputID("ID konser            : ", idK) || !inputID("ID pengunjung asal   : ", idLama)
                    || !inputID("ID pengunjung tujuan : ", idBaru)) {
                    break;
                }
                editRelasiGantiPengunjung(LR, findKonser(LK, idK), findPengunjung(LP, idLama),
                                          findPengunjung(LP, idBaru));
            }
        } else if (pilihan != 0) {
            cout << "Menu tidak tersedia." << endl;
        }
    }
    // Bebaskan tiket sebelum menghapus konser dan pengunjung yang ditunjuk.
    while (LR.first != NULL) {
        adrRelasi tiket = LR.first;
        LR.first = tiket->next;
        delete tiket;
    }
    while (LK.first != NULL) {
        deleteKonser(LK, LK.first);
    }
    while (LP.first != NULL) {
        deletePengunjung(LP, LP.first);
    }
    cout << "Terima kasih." << endl;
    return 0;
}
