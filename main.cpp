#include "RGL.h"
#include <limits>

string inputStr(string label) {
    string s;
    cout << label;
    getline(cin, s);
    return s;
}

int inputInt(string label) {
    int x;
    while (true) {
        cout << label;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input harus angka!" << endl;
    }
}

double inputAkurasi(string label) {
    double x;
    while (true) {
        cout << label;
        if (cin >> x && x >= 0 && x <= 100) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Akurasi harus angka 0 sampai 100!" << endl;
    }
}

void isiDataContoh(ListParent &L) {
    if (L.first != nullptr) {
        return;
    }
    insertParent(L, createParent("Freedom Dive", "xi", 9));
    insertParent(L, createParent("Blue Zenith", "xi", 10));
    insertParent(L, createParent("Senbonzakura", "Kurousa-P", 7));

    adrParent P = findParent(L, "Freedom Dive");
    insertChild(P, createChild("mrekk", 1000000, 1250, 100.00));
    insertChild(P, createChild("cryshina", 985420, 1230, 99.12));
    insertChild(P, createChild("Ivaxa", 962870, 1175, 97.30));
    insertChild(P, createChild("Akolibed", 941200, 1098, 94.85));
    insertChild(P, createChild("NINERIK", 925640, 1042, 92.40));
    insertChild(P, createChild("Shin", 919022, 998, 90.22));

    P = findParent(L, "Blue Zenith");
    insertChild(P, createChild("cryshina", 958300, 1420, 98.20));
    insertChild(P, createChild("mrekk", 951770, 1388, 97.90));
    insertChild(P, createChild("milosz", 913450, 1301, 93.60));
    insertChild(P, createChild("lifeline", 887200, 1190, 90.15));
    insertChild(P, createChild("Zylice", 845960, 1022, 85.70));
    insertChild(P, createChild("Shin", 832888, 1011, 82.22));

    P = findParent(L, "Senbonzakura");
    insertChild(P, createChild("sytho", 996400, 820, 99.60));
    insertChild(P, createChild("NyanPotato", 974100, 801, 98.05));
    insertChild(P, createChild("lifeline", 948800, 770, 96.40));
    insertChild(P, createChild("Ivaxa", 902350, 712, 91.80));
    insertChild(P, createChild("Shin", 844444, 640, 87.67));
}

void menu() {
    cout << endl;
    cout << "===== RHYTHM GAME LEADERBOARD (MLL) =====" << endl;
    cout << "1.  Tambah lagu (parent)" << endl;
    cout << "2.  Hapus lagu (parent)" << endl;
    cout << "3.  Cari lagu" << endl;
    cout << "4.  Tampilkan semua lagu" << endl;
    cout << "5.  Tambah catatan permainan (child)" << endl;
    cout << "6.  Hapus catatan permainan (child)" << endl;
    cout << "7.  Cari catatan permainan pada lagu" << endl;
    cout << "8.  Tampilkan leaderboard sebuah lagu" << endl;
    cout << "9.  Tampilkan seluruh data (printAll)" << endl;
    cout << "10. Cari pemain di semua lagu" << endl;
    cout << "11. Muat ulang data contoh (jika data kosong)" << endl;
    cout << "0.  Keluar" << endl;
}

int main() {
    ListParent L;
    createList(L);
    isiDataContoh(L);
    printAll(L);
    int pil;
    do {
        menu();
        pil = inputInt("Pilih: ");
        cout << endl;
        if (pil == 1) {
            string j = inputStr("Judul lagu : ");
            string a = inputStr("Artis      : ");
            int k = inputInt("Kesulitan (1-10): ");
            if (insertParent(L, createParent(j, a, k))) {
                cout << "Lagu berhasil ditambahkan." << endl;
            } else {
                cout << "Gagal: judul lagu sudah ada." << endl;
            }
        } else if (pil == 2) {
            string j = inputStr("Judul lagu yang dihapus: ");
            if (deleteParent(L, j)) {
                cout << "Lagu beserta catatannya berhasil dihapus." << endl;
            } else {
                cout << "Lagu tidak ditemukan / data kosong." << endl;
            }
        } else if (pil == 3) {
            adrParent P = findParent(L, inputStr("Judul lagu: "));
            if (P != nullptr) {
                cout << "Ditemukan: " << P->info.judul << " - " << P->info.artis
                     << " (Kesulitan " << P->info.kesulitan << "), "
                     << countChild(P) << " catatan" << endl;
            } else {
                cout << "Lagu tidak ditemukan." << endl;
            }
        } else if (pil == 4) {
            printParent(L);
        } else if (pil == 5) {
            adrParent P = findParent(L, inputStr("Judul lagu: "));
            if (P == nullptr) {
                cout << "Lagu tidak ditemukan." << endl;
            } else {
                string u = inputStr("Username: ");
                if (findChild(P, u) != nullptr) {
                    cout << "Gagal: username sudah punya catatan di lagu ini." << endl;
                } else {
                    int s = inputInt("Skor   : ");
                    int c = inputInt("Combo  : ");
                    double a = inputAkurasi("Akurasi (0-100): ");
                    insertChild(P, createChild(u, s, c, a));
                    cout << "Catatan berhasil ditambahkan." << endl;
                }
            }
        } else if (pil == 6) {
            adrParent P = findParent(L, inputStr("Judul lagu: "));
            if (P == nullptr) {
                cout << "Lagu tidak ditemukan." << endl;
            } else if (deleteChild(P, inputStr("Username yang dihapus: "))) {
                cout << "Catatan berhasil dihapus." << endl;
            } else {
                cout << "Catatan tidak ditemukan / kosong." << endl;
            }
        } else if (pil == 7) {
            adrParent P = findParent(L, inputStr("Judul lagu: "));
            if (P == nullptr) {
                cout << "Lagu tidak ditemukan." << endl;
            } else {
                adrChild C = findChild(P, inputStr("Username: "));
                if (C != nullptr) {
                    printInfoChild(C);
                } else {
                    cout << "Catatan tidak ditemukan." << endl;
                }
            }
        } else if (pil == 8) {
            adrParent P = findParent(L, inputStr("Judul lagu: "));
            if (P != nullptr) {
                cout << "Leaderboard " << P->info.judul << ":" << endl;
                printChild(P);
            } else {
                cout << "Lagu tidak ditemukan." << endl;
            }
        } else if (pil == 9) {
            printAll(L);
        } else if (pil == 10) {
            findPlayerAll(L, inputStr("Username: "));
        } else if (pil == 11) {
            isiDataContoh(L);
            cout << "Data contoh dimuat." << endl;
        } else if (pil != 0) {
            cout << "Menu tidak valid." << endl;
        }
    } while (pil != 0);

    cout << "Program selesai." << endl;
    return 0;
}
