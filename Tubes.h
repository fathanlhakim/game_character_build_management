#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>

using namespace std;

typedef struct elemenKarakter *adrKarakter;
typedef struct elemenBuild *adrBuild;

// Info Parent
struct Karakter {
    int idKarakter;
    string nama;
    string role;
    int level;
};

// Info Child
struct Build {
    string namaBuild;
    string equipment;
    int totalDamage;
};

// Elemen Parent (Doubly Linked List + pointer ke child pertama)
struct elemenKarakter {
    Karakter info;
    adrKarakter next;
    adrKarakter prev;
    adrBuild firstBuild;
};

// Elemen Child (Doubly Linked List)
struct elemenBuild {
    Build info;
    adrBuild next;
    adrBuild prev;
};

// List Utama (Parent List) + counter auto-increment ID
struct ListKarakter {
    adrKarakter first;
    adrKarakter last;
    int nextId;
};

// ================= PRIMITIVE PARENT (KARAKTER) =================
void createListKarakter(ListKarakter &L);
bool isEmptyKarakter(ListKarakter L);
adrKarakter createElemenKarakter(string nama, string role, int level);

void insertFirstKarakter(ListKarakter &L, adrKarakter p);
void insertLastKarakter(ListKarakter &L, adrKarakter p);
void insertAfterKarakter(ListKarakter &L, adrKarakter prec, adrKarakter p);

void deleteFirstKarakter(ListKarakter &L, adrKarakter &p);
void deleteLastKarakter(ListKarakter &L, adrKarakter &p);
void deleteAfterKarakter(ListKarakter &L, adrKarakter prec, adrKarakter &p);
void deleteKarakterByValue(ListKarakter &L, int id, adrKarakter &p);

adrKarakter findKarakter(ListKarakter L, int id);
void printKarakter(ListKarakter L);

// ================= PRIMITIVE CHILD (BUILD) =================
bool isEmptyBuild(adrKarakter p);
adrBuild createElemenBuild(string namaBuild, string equipment, int totalDamage);

void insertFirstBuild(adrKarakter &p, adrBuild q);
void insertLastBuild(adrKarakter &p, adrBuild q);
void insertAfterBuild(adrKarakter &p, adrBuild prec, adrBuild q);

void deleteFirstBuild(adrKarakter &p, adrBuild &q);
void deleteLastBuild(adrKarakter &p, adrBuild &q);
void deleteAfterBuild(adrKarakter &p, adrBuild prec, adrBuild &q);
void deleteBuildByValue(adrKarakter &p, string namaBuild, adrBuild &q);

adrBuild findBuild(adrKarakter p, string namaBuild);
void printBuild(adrKarakter p);

// ================= TRAVERSAL & FITUR TAMBAHAN =================
void printAll(ListKarakter L);
int countBuild(adrKarakter p);
adrBuild getMaxDamageBuild(adrKarakter p);
int getTotalDamageKarakter(adrKarakter p);
void tampilkanMenu();
void loadDataUji(ListKarakter &L);

#endif // TUBES_H_INCLUDED
