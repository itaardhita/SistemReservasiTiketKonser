#include "relasi.h"
#include <vector>
#include <stdexcept>

// Fungsi bantu input
string inputString(string label) {
    string s;
    cout << label;
    getline(cin, s);
    return s;
}

bool inputTeksWajib(const string &label, string &nilai) {
    while (true) {
        nilai = inputString(label);
        if (!cin) {
            return false;
        }
        if (nilai.find_first_not_of(" \t\r\n\v\f") != string::npos) {
            return true;
        }
        cout << "Kolom ini wajib diisi." << endl;
    }
}

bool inputInt(const string &label, int &nilai) {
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
            return true;
        } catch (const std::out_of_range &) {
            cout << "Angka terlalu besar, coba lagi." << endl;
        }
    }
}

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
    cout << "1. Insert konser" << endl;
    cout << "2. Insert pengunjung" << endl;
    cout << "3. Insert relasi (beli tiket)" << endl;
    cout << "4. Find konser" << endl;
    cout << "5. Find pengunjung" << endl;
    cout << "6. Find relasi (cek tiket)" << endl;
    cout << "7. Show all konser" << endl;
    cout << "8. Show all pengunjung" << endl;
    cout << "0. Keluar" << endl;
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
            if (!inputTeksWajib("ID konser     : ", k.id)) {
                break;
            }
            if (findKonser(LK, k.id) != NULL) {
                cout << "Gagal: ID konser sudah ada." << endl;
            } else {
                if (!inputTeksWajib("Nama konser  : ", k.nama)) {
                    break;
                }
                k.lokasi = inputString("Lokasi       : ");
                k.tanggal = inputString("Tanggal      : ");
                if (!inputInt("Harga tiket   : ", k.harga)) {
                    break;
                }
                if (!inputInt("Kuota         : ", k.kuota)) {
                    break;
                }
                k.terjual = 0;
                insertLastKonser(LK, createElmKonser(k));
                cout << "Konser berhasil ditambahkan." << endl;
            }
        } else if (pilihan == 2) {
            Pengunjung p;
            if (!inputTeksWajib("ID pengunjung : ", p.id)) {
                break;
            }
            if (findPengunjung(LP, p.id) != NULL) {
                cout << "Gagal: ID pengunjung sudah ada." << endl;
            } else {
                if (!inputTeksWajib("Nama          : ", p.nama)) {
                    break;
                }
                if (!inputInt("Usia          : ", p.usia)) {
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
            string idK = inputString("ID konser     : ");
            string idP = inputString("ID pengunjung : ");
            adrKonser K = findKonser(LK, idK);
            adrPengunjung P = findPengunjung(LP, idP);
            if (K == NULL || P == NULL) {
                // insertRelasi akan mencetak pesan gagal yang sesuai
                InfoRelasi kosong;
                insertRelasi(LR, K, P, kosong);
            } else {
                InfoRelasi x;
                x.nomorKursi = inputString("Nomor kursi (cth A12)       : ");
                x.kategoriTiket = inputPilihan("Kategori tiket", {"VIP", "Festival", "Regular"});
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
            adrKonser K = findKonser(LK, inputString("ID konser yang dicari: "));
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
            adrPengunjung P = findPengunjung(LP, inputString("ID pengunjung yang dicari: "));
            if (P == NULL) {
                cout << "Pengunjung tidak ditemukan." << endl;
            } else {
                cout << "Nama       : " << P->info.nama << endl;
                cout << "Usia       : " << P->info.usia << endl;
                cout << "Membership : " << P->info.membership << endl;
            }
        } else if (pilihan == 6) {
            adrKonser K = findKonser(LK, inputString("ID konser     : "));
            adrPengunjung P = findPengunjung(LP, inputString("ID pengunjung : "));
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
        } else if (pilihan != 0) {
            cout << "Menu tidak tersedia." << endl;
        }
    }
    cout << "Terima kasih." << endl;
    return 0;
}
