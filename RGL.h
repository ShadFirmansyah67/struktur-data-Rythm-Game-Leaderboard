#ifndef RGL_H_INCLUDED
#define RGL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct InfoLagu {
    string judul;
    string artis;
    int kesulitan;
};

struct InfoCatatan {
    string username;
    int skor;
    int combo;
    double akurasi;
    string grade;
};

struct ElmChild;
struct ElmParent;
typedef ElmChild *adrChild;
typedef ElmParent *adrParent;

struct ElmChild {
    InfoCatatan info;
    adrChild next;
};

struct ElmParent {
    InfoLagu info;
    adrParent next;
    adrChild firstChild;
};

struct ListParent {
    adrParent first;
};

void createList(ListParent &L);
adrParent createParent(string judul, string artis, int kesulitan);
bool insertParent(ListParent &L, adrParent P);
bool deleteParent(ListParent &L, string judul);
adrParent findParent(ListParent L, string judul);
void printParent(ListParent L);

string hitungGrade(double akurasi);
adrChild createChild(string username, int skor, int combo, double akurasi);
void printInfoChild(adrChild C);
void insertChild(adrParent P, adrChild C);
bool deleteChild(adrParent P, string username);
adrChild findChild(adrParent P, string username);
void printChild(adrParent P);

void printAll(ListParent L);

int countChild(adrParent P);
void findPlayerAll(ListParent L, string username);

#endif
