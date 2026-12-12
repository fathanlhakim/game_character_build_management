#include "Tubes.h"

// ================= PRIMITIVE PARENT (KARAKTER) =================

void createListKarakter(ListKarakter &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyKarakter(ListKarakter L) {
    if (L.first == nullptr && L.last == nullptr) {
        return true;
    } else {
        return false;
    }
}

adrKarakter createElemenKarakter(int id, string nama, string role, int level) {
    adrKarakter p = new elemenKarakter;
    p->info.idKarakter = id;
    p->info.nama = nama;
    p->info.role = role;
    p->info.level = level;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstBuild = nullptr;
    return p;
}

void insertFirstKarakter(ListKarakter &L, adrKarakter p) {
    if (isEmptyKarakter(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->next = L.first;
        L.first->prev = p;
        L.first = p;
    }
}

void insertLastKarakter(ListKarakter &L, adrKarakter p) {
    if (isEmptyKarakter(L)) {
        L.first = p;
        L.last = p;
    } else {
        L.last->next = p;
        p->prev = L.last;
        L.last = p;
    }
}

void insertAfterKarakter(ListKarakter &L, adrKarakter prec, adrKarakter p) {
    if (prec == nullptr) {
        cout << "Elemen acuan (prec) tidak valid." << endl;
    } else if (prec == L.last) {
        insertLastKarakter(L, p);
    } else {
        p->next = prec->next;
        p->prev = prec;
        prec->next->prev = p;
        prec->next = p;
    }
}

void deleteFirstKarakter(ListKarakter &L, adrKarakter &p) {
    if (isEmptyKarakter(L)) {
        cout << "List karakter kosong, tidak ada yang dapat dihapus." << endl;
        p = nullptr;
    } else {
        p = L.first;
        adrBuild q;
        while (!isEmptyBuild(p)) {
            deleteFirstBuild(p, q);
            delete q;
        }

        if (L.first == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else {
            L.first = L.first->next;
            L.first->prev = nullptr;
            p->next = nullptr;
        }
    }
}

void deleteLastKarakter(ListKarakter &L, adrKarakter &p) {
    if (isEmptyKarakter(L)) {
        cout << "List karakter kosong, tidak ada yang dapat dihapus." << endl;
        p = nullptr;
    } else {
        p = L.last;
        adrBuild q;
        while (!isEmptyBuild(p)) {
            deleteFirstBuild(p, q);
            delete q;
        }

        if (L.first == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else {
            L.last = L.last->prev;
            L.last->next = nullptr;
            p->prev = nullptr;
        }
    }
}

void deleteAfterKarakter(ListKarakter &L, adrKarakter prec, adrKarakter &p) {
    if (isEmptyKarakter(L) || prec == nullptr || prec->next == nullptr) {
        cout << "Penghapusan setelah elemen tersebut tidak dapat dilakukan." << endl;
        p = nullptr;
    } else if (prec->next == L.last) {
        deleteLastKarakter(L, p);
    } else {
        p = prec->next;
        adrBuild q;
        while (!isEmptyBuild(p)) {
            deleteFirstBuild(p, q);
            delete q;
        }

        prec->next = p->next;
        p->next->prev = prec;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

adrKarakter findKarakter(ListKarakter L, int id) {
    adrKarakter temp = L.first;
    while (temp != nullptr) {
        if (temp->info.idKarakter == id) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

void printKarakter(ListKarakter L) {
    if (isEmptyKarakter(L)) {
        cout << "Daftar karakter kosong." << endl;
        return;
    }
    adrKarakter temp = L.first;
    while (temp != nullptr) {
        cout << "[" << temp->info.idKarakter << "] "
             << temp->info.nama << " | Role: " << temp->info.role
             << " | Level: " << temp->info.level << endl;
        temp = temp->next;
    }
}

// ================= PRIMITIVE CHILD (BUILD) =================

bool isEmptyBuild(adrKarakter p) {
    if (p == nullptr || p->firstBuild == nullptr) {
        return true;
    } else {
        return false;
    }
}

adrBuild createElemenBuild(string namaBuild, string equipment, int totalDamage) {
    adrBuild q = new elemenBuild;
    q->info.namaBuild = namaBuild;
    q->info.equipment = equipment;
    q->info.totalDamage = totalDamage;
    q->next = nullptr;
    q->prev = nullptr;
    return q;
}

void insertFirstBuild(adrKarakter &p, adrBuild q) {
    if (p == nullptr) return;
    if (isEmptyBuild(p)) {
        p->firstBuild = q;
    } else {
        q->next = p->firstBuild;
        p->firstBuild->prev = q;
        p->firstBuild = q;
    }
}

void insertLastBuild(adrKarakter &p, adrBuild q) {
    if (p == nullptr) return;
    if (isEmptyBuild(p)) {
        p->firstBuild = q;
    } else {
        adrBuild temp = p->firstBuild;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = q;
        q->prev = temp;
    }
}

void insertAfterBuild(adrKarakter &p, adrBuild prec, adrBuild q) {
    if (p == nullptr || prec == nullptr) {
        cout << "Parent atau build acuan tidak valid." << endl;
        return;
    }
    q->next = prec->next;
    q->prev = prec;
    if (prec->next != nullptr) {
        prec->next->prev = q;
    }
    prec->next = q;
}

void deleteFirstBuild(adrKarakter &p, adrBuild &q) {
    if (p == nullptr || isEmptyBuild(p)) {
        q = nullptr;
    } else {
        q = p->firstBuild;
        if (q->next == nullptr) {
            p->firstBuild = nullptr;
        } else {
            p->firstBuild = q->next;
            p->firstBuild->prev = nullptr;
            q->next = nullptr;
        }
    }
}

void deleteLastBuild(adrKarakter &p, adrBuild &q) {
    if (p == nullptr || isEmptyBuild(p)) {
        q = nullptr;
    } else {
        adrBuild temp = p->firstBuild;
        if (temp->next == nullptr) {
            q = temp;
            p->firstBuild = nullptr;
        } else {
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            q = temp;
            temp->prev->next = nullptr;
            q->prev = nullptr;
        }
    }
}

void deleteAfterBuild(adrKarakter &p, adrBuild prec, adrBuild &q) {
    if (p == nullptr || isEmptyBuild(p) || prec == nullptr || prec->next == nullptr) {
        q = nullptr;
    } else {
        q = prec->next;
        prec->next = q->next;
        if (q->next != nullptr) {
            q->next->prev = prec;
        }
        q->next = nullptr;
        q->prev = nullptr;
    }
}

adrBuild findBuild(adrKarakter p, string namaBuild) {
    if (p == nullptr || isEmptyBuild(p)) {
        return nullptr;
    }
    adrBuild temp = p->firstBuild;
    while (temp != nullptr) {
        if (temp->info.namaBuild == namaBuild) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

void printBuild(adrKarakter p) {
    if (p == nullptr) {
        cout << "Karakter tidak ditemukan." << endl;
        return;
    }
    if (isEmptyBuild(p)) {
        cout << "  -> Karakter ini belum punya build." << endl;
        return;
    }
    adrBuild q = p->firstBuild;
    while (q != nullptr) {
        cout << "  -> Build: " << q->info.namaBuild
             << " | Equipment: " << q->info.equipment
             << " | Total Damage: " << q->info.totalDamage << endl;
        q = q->next;
    }
}

// ================= TRAVERSAL & FITUR TAMBAHAN =================

void printAll(ListKarakter L) {
    if (isEmptyKarakter(L)) {
        cout << "Data Multi Linked List kosong." << endl;
        return;
    }
    adrKarakter p = L.first;
    while (p != nullptr) {
        cout << "Karakter [" << p->info.idKarakter << "]: " << p->info.nama
             << " (Role: " << p->info.role << ", Level: " << p->info.level << ")" << endl;
        if (isEmptyBuild(p)) {
            cout << "  -> belum punya build" << endl;
        } else {
            printBuild(p);
        }
        cout << "--------------------------------------------------" << endl;
        p = p->next;
    }
}

int countBuild(adrKarakter p) {
    int count = 0;
    if (p != nullptr) {
        adrBuild q = p->firstBuild;
        while (q != nullptr) {
            count++;
            q = q->next;
        }
    }
    return count;
}

adrBuild getMaxDamageBuild(adrKarakter p) {
    if (p == nullptr || isEmptyBuild(p)) return nullptr;
    adrBuild maxBuild = p->firstBuild;
    adrBuild q = p->firstBuild->next;
    while (q != nullptr) {
        if (q->info.totalDamage > maxBuild->info.totalDamage) {
            maxBuild = q;
        }
        q = q->next;
    }
    return maxBuild;
}

int getTotalDamageKarakter(adrKarakter p) {
    int total = 0;
    if (p != nullptr) {
        adrBuild q = p->firstBuild;
        while (q != nullptr) {
            total += q->info.totalDamage;
            q = q->next;
        }
    }
    return total;
}

void loadDataUji(ListKarakter &L) {
    adrKarakter k1 = createElemenKarakter(101, "Arthur", "Tank", 40);
    adrKarakter k2 = createElemenKarakter(102, "Lyra", "Mage", 35);
    adrKarakter k3 = createElemenKarakter(103, "Kael", "Assassin", 38);
    adrKarakter k4 = createElemenKarakter(104, "Freya", "Support", 30);

    insertLastKarakter(L, k1);
    insertLastKarakter(L, k2);
    insertLastKarakter(L, k3);
    insertLastKarakter(L, k4);

    insertLastBuild(k1, createElemenBuild("Bertahan", "Perisai-Baja", 1200));
    insertLastBuild(k1, createElemenBuild("Serang", "Pedang-Api", 3400));

    insertLastBuild(k2, createElemenBuild("Burst", "Tongkat-Es", 5200));
    insertLastBuild(k2, createElemenBuild("Support", "Jubah-Cahaya", 800));

    insertLastBuild(k3, createElemenBuild("Crit", "Belati-Bayangan", 6100));

    cout << "Data uji awal (4 karakter, 5 build) berhasil dimuat!" << endl;
}

void tampilkanMenu() {
    cout << "\n=== GAME CHARACTER BUILD MANAGEMENT ===" << endl;
    cout << "1.  Muat Data Uji Otomatis (C.2 & C.4)" << endl;
    cout << "2.  Tambah Karakter (First / Last / After)" << endl;
    cout << "3.  Tampilkan Semua Karakter (printKarakter)" << endl;
    cout << "4.  Cari Karakter berdasarkan ID (findKarakter)" << endl;
    cout << "5.  Hapus Karakter (First / Last / After)" << endl;
    cout << "6.  Tambah Build ke Karakter (First / Last / After)" << endl;
    cout << "7.  Cari & Tampilkan Build Karakter (findBuild & printBuild)" << endl;
    cout << "8.  Hapus Build dari Karakter (First / Last / After)" << endl;
    cout << "9.  Tampilkan Seluruh Struktur MLL (printAll)" << endl;
    cout << "10. Rekap Statistik Build Karakter (Fitur Tambahan)" << endl;
    cout << "0.  Keluar" << endl;
    cout << "Pilih menu: ";
}
