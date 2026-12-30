#include "RGL.h"
#include <iomanip>
#include <cctype>

void createList(ListParent &L) {
    L.first = nullptr;
}

adrParent createParent(string judul, string artis, int kesulitan) {
    adrParent P = new ElmParent;
    P->info.judul = judul;
    P->info.artis = artis;
    P->info.kesulitan = kesulitan;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

adrParent findParent(ListParent L, string judul) {
    adrParent P = L.first;
    while (P != nullptr) {
        if (P->info.judul == judul) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

bool insertParent(ListParent &L, adrParent P) {
    if (findParent(L, P->info.judul) != nullptr) {
        return false;
    }
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrParent Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

void deleteAllChild(adrParent P) {
    while (P->firstChild != nullptr) {
        adrChild C = P->firstChild;
        P->firstChild = C->next;
        delete C;
    }
}

bool deleteParent(ListParent &L, string judul) {
    if (L.first == nullptr) {
        return false;
    }
    adrParent P = L.first;
    adrParent prev = nullptr;
    while (P != nullptr && P->info.judul != judul) {
        prev = P;
        P = P->next;
    }
    if (P == nullptr) {
        return false;
    }
    if (prev == nullptr) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }
    deleteAllChild(P);
    delete P;
    return true;
}

void printParent(ListParent L) {
    if (L.first == nullptr) {
        cout << "Data lagu kosong." << endl;
        return;
    }
    int i = 1;
    adrParent P = L.first;
    while (P != nullptr) {
        cout << i << ". " << P->info.judul << " | Artis: " << P->info.artis
             << " | Kesulitan: " << P->info.kesulitan << endl;
        i++;
        P = P->next;
    }
}

string hitungGrade(double akurasi) {
    if (akurasi >= 100) {
        return "SS";
    } else if (akurasi >= 95) {
        return "S";
    } else if (akurasi >= 90) {
        return "A";
    } else if (akurasi >= 80) {
        return "B";
    } else if (akurasi >= 70) {
        return "C";
    }
    return "D";
}

adrChild createChild(string username, int skor, int combo, double akurasi) {
    adrChild C = new ElmChild;
    C->info.username = username;
    C->info.skor = skor;
    C->info.combo = combo;
    C->info.akurasi = akurasi;
    C->info.grade = hitungGrade(akurasi);
    C->next = nullptr;
    return C;
}

void printInfoChild(adrChild C) {
    cout << C->info.username << " | Skor: " << C->info.skor
         << " | Akurasi: " << fixed << setprecision(2) << C->info.akurasi << "%"
         << " | Combo: " << C->info.combo
         << " | Grade: " << C->info.grade << endl;
}

void insertChild(adrParent P, adrChild C) {
    if (P->firstChild == nullptr || C->info.skor > P->firstChild->info.skor) {
        C->next = P->firstChild;
        P->firstChild = C;
    } else {
        adrChild Q = P->firstChild;
        while (Q->next != nullptr && Q->next->info.skor >= C->info.skor) {
            Q = Q->next;
        }
        C->next = Q->next;
        Q->next = C;
    }
}

adrChild findChild(adrParent P, string username) {
    adrChild C = P->firstChild;
    while (C != nullptr) {
        if (C->info.username == username) {
            return C;
        }
        C = C->next;
    }
    return nullptr;
}

bool deleteChild(adrParent P, string username) {
    if (P->firstChild == nullptr) {
        return false;
    }
    adrChild C = P->firstChild;
    adrChild prev = nullptr;
    while (C != nullptr && C->info.username != username) {
        prev = C;
        C = C->next;
    }
    if (C == nullptr) {
        return false;
    }
    if (prev == nullptr) {
        P->firstChild = C->next;
    } else {
        prev->next = C->next;
    }
    delete C;
    return true;
}

void printChild(adrParent P) {
    if (P->firstChild == nullptr) {
        cout << "   (belum ada catatan permainan)" << endl;
        return;
    }
    cout << "   " << left << setw(5) << "Rank" << setw(14) << "Username"
         << right << setw(8) << "Akurasi" << "  " << setw(6) << "Combo"
         << "  " << setw(9) << "Skor" << "   " << left << "Grade" << endl;
    int rank = 1;
    adrChild C = P->firstChild;
    while (C != nullptr) {
        cout << "   " << left << setw(5) << ("#" + to_string(rank))
             << setw(14) << C->info.username
             << right << fixed << setprecision(2) << setw(7) << C->info.akurasi << "%"
             << "  " << setw(6) << C->info.combo
             << "  " << setw(9) << C->info.skor
             << "   " << left << C->info.grade << endl;
        rank++;
        C = C->next;
    }
}

void printAll(ListParent L) {
    if (L.first == nullptr) {
        cout << "Data kosong." << endl;
        return;
    }
    adrParent P = L.first;
    while (P != nullptr) {
        cout << "[LAGU] " << P->info.judul << " - " << P->info.artis
             << " (Kesulitan " << P->info.kesulitan << ")" << endl;
        printChild(P);
        P = P->next;
    }
}

int countChild(adrParent P) {
    int n = 0;
    adrChild C = P->firstChild;
    while (C != nullptr) {
        n++;
        C = C->next;
    }
    return n;
}

static string toLowerStr(string s) {
    for (size_t i = 0; i < s.length(); i++) {
        s[i] = tolower((unsigned char)s[i]);
    }
    return s;
}

void findPlayerAll(ListParent L, string username) {
    string target = toLowerStr(username);
    int jumlah = 0;
    adrParent P = L.first;
    while (P != nullptr) {
        int rank = 1;
        adrChild C = P->firstChild;
        while (C != nullptr) {
            if (toLowerStr(C->info.username) == target) {
                if (jumlah == 0) {
                    cout << "Pemain: " << C->info.username << endl;
                    cout << "Ada di leaderboard lagu:" << endl;
                }
                jumlah++;
                cout << jumlah << ". " << P->info.judul << " - " << P->info.artis
                     << " (peringkat #" << rank << " dari " << countChild(P) << ")" << endl;
                cout << "   Skor: " << C->info.skor
                     << " | Akurasi: " << fixed << setprecision(2) << C->info.akurasi << "%"
                     << " | Combo: " << C->info.combo
                     << " | Grade: " << C->info.grade << endl;
                break;
            }
            rank++;
            C = C->next;
        }
        P = P->next;
    }
    if (jumlah == 0) {
        cout << "Pemain tidak ditemukan di leaderboard mana pun." << endl;
    } else {
        cout << "Total: " << jumlah << " lagu." << endl;
    }
}
