#include "tubes.h"

// ================= PRIMITIVE PARENT (KARAKTER) =================

void createListKarakter(ListKarakter &L) {
    L.first = nullptr;
    L.last = nullptr;
    L.nextId = 101;
}

bool isEmptyKarakter(ListKarakter L) {
    if (L.first == nullptr && L.last == nullptr) {
        return true;
    } else {
        return false;
    }
}

adrKarakter createElemenKarakter(string nama, string role, int level) {
    if (level <= 0 || nama == "" || role == "") {
        cout << "Error createElemenKarakter: Data karakter tidak valid!" << endl;
        return nullptr;
    }
    adrKarakter p = new elemenKarakter;
    p->info.idKarakter = 0;
    p->info.nama = nama;
    p->info.role = role;
    p->info.level = level;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstBuild = nullptr;
    return p;
}

void insertFirstKarakter(ListKarakter &L, adrKarakter p) {
    if (p == nullptr) {
        cout << "Error insertFirstKarakter: Elemen karakter tidak valid (nullptr)." << endl;
        return;
    }
    p->info.idKarakter = L.nextId;
    L.nextId++;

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
    if (p == nullptr) {
        cout << "Error insertLastKarakter: Elemen karakter tidak valid (nullptr)." << endl;
        return;
    }
    p->info.idKarakter = L.nextId;
    L.nextId++;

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
    if (p == nullptr) {
        cout << "Error insertAfterKarakter: Elemen karakter baru tidak valid (nullptr)." << endl;
        return;
    }
    if (isEmptyKarakter(L) || prec == nullptr) {
        cout << "Error insertAfterKarakter: Elemen acuan (prec) tidak ditemukan atau list kosong." << endl;
        return;
    }
    if (prec == L.last) {
        insertLastKarakter(L, p);
    } else {
        p->info.idKarakter = L.nextId;
        L.nextId++;

        p->next = prec->next;
        p->prev = prec;
        prec->next->prev = p;
        prec->next = p;
    }
}

void deleteFirstKarakter(ListKarakter &L, adrKarakter &p) {
    if (isEmptyKarakter(L)) {
        cout << "Error deleteFirstKarakter: List karakter kosong, tidak ada yang dapat dihapus." << endl;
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
        cout << "Error deleteLastKarakter: List karakter kosong, tidak ada yang dapat dihapus." << endl;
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
    if (isEmptyKarakter(L)) {
        cout << "Error deleteAfterKarakter: List karakter kosong." << endl;
        p = nullptr;
    } else if (prec == nullptr) {
        cout << "Error deleteAfterKarakter: Elemen acuan (prec) tidak valid." << endl;
        p = nullptr;
    } else if (prec->next == nullptr) {
        cout << "Error deleteAfterKarakter: Tidak ada elemen karakter setelah acuan tersebut." << endl;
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

void deleteKarakterByValue(ListKarakter &L, int id, adrKarakter &p) {
    p = nullptr;
    if (isEmptyKarakter(L)) {
        cout << "Error deleteKarakterByValue: List karakter kosong." << endl;
        return;
    }
    adrKarakter target = findKarakter(L, id);
    if (target == nullptr) {
        cout << "Error deleteKarakterByValue: Karakter dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    if (target == L.first) {
        deleteFirstKarakter(L, p);
    } else if (target == L.last) {
        deleteLastKarakter(L, p);
    } else {
        deleteAfterKarakter(L, target->prev, p);
    }
}

adrKarakter findKarakter(ListKarakter L, int id) {
    if (isEmptyKarakter(L) || id <= 0) {
        return nullptr;
    }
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
    if (namaBuild == "" || equipment == "" || totalDamage < 0) {
        cout << "Error createElemenBuild: Data build tidak valid!" << endl;
        return nullptr;
    }
    adrBuild q = new elemenBuild;
    q->info.namaBuild = namaBuild;
    q->info.equipment = equipment;
    q->info.totalDamage = totalDamage;
    q->next = nullptr;
    q->prev = nullptr;
    return q;
}

void insertFirstBuild(adrKarakter &p, adrBuild q) {
    if (p == nullptr) {
        cout << "Error insertFirstBuild: Karakter tujuan tidak ditemukan (nullptr)." << endl;
        return;
    }
    if (q == nullptr) {
        cout << "Error insertFirstBuild: Elemen build tidak valid (nullptr)." << endl;
        return;
    }
    if (findBuild(p, q->info.namaBuild) != nullptr) {
        cout << "Error insertFirstBuild: Nama build sudah ada pada karakter ini." << endl;
        return;
    }
    if (isEmptyBuild(p)) {
        p->firstBuild = q;
    } else {
        q->next = p->firstBuild;
        p->firstBuild->prev = q;
        p->firstBuild = q;
    }
}

void insertLastBuild(adrKarakter &p, adrBuild q) {
    if (p == nullptr) {
        cout << "Error insertLastBuild: Karakter tujuan tidak ditemukan (nullptr)." << endl;
        return;
    }
    if (q == nullptr) {
        cout << "Error insertLastBuild: Elemen build tidak valid (nullptr)." << endl;
        return;
    }
    if (findBuild(p, q->info.namaBuild) != nullptr) {
        cout << "Error insertLastBuild: Nama build sudah ada pada karakter ini." << endl;
        return;
    }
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
    if (p == nullptr) {
        cout << "Error insertAfterBuild: Karakter tujuan tidak ditemukan (nullptr)." << endl;
        return;
    }
    if (prec == nullptr || isEmptyBuild(p)) {
        cout << "Error insertAfterBuild: Build acuan (prec) tidak valid atau karakter belum punya build." << endl;
        return;
    }
    if (q == nullptr) {
        cout << "Error insertAfterBuild: Elemen build baru tidak valid (nullptr)." << endl;
        return;
    }
    if (findBuild(p, q->info.namaBuild) != nullptr) {
        cout << "Error insertAfterBuild: Nama build sudah ada pada karakter ini." << endl;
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
    if (p == nullptr) {
        cout << "Error deleteFirstBuild: Karakter tidak ditemukan (nullptr)." << endl;
        q = nullptr;
    } else if (isEmptyBuild(p)) {
        cout << "Error deleteFirstBuild: Karakter ini belum punya build." << endl;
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
    if (p == nullptr) {
        cout << "Error deleteLastBuild: Karakter tidak ditemukan (nullptr)." << endl;
        q = nullptr;
    } else if (isEmptyBuild(p)) {
        cout << "Error deleteLastBuild: Karakter ini belum punya build." << endl;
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
    if (p == nullptr) {
        cout << "Error deleteAfterBuild: Karakter tidak ditemukan (nullptr)." << endl;
        q = nullptr;
    } else if (isEmptyBuild(p)) {
        cout << "Error deleteAfterBuild: Karakter ini belum punya build." << endl;
        q = nullptr;
    } else if (prec == nullptr) {
        cout << "Error deleteAfterBuild: Build acuan (prec) tidak valid." << endl;
        q = nullptr;
    } else if (prec->next == nullptr) {
        cout << "Error deleteAfterBuild: Tidak ada build setelah acuan tersebut." << endl;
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

void deleteBuildByValue(adrKarakter &p, string namaBuild, adrBuild &q) {
    q = nullptr;
    if (p == nullptr) {
        cout << "Error deleteBuildByValue: Karakter tidak ditemukan (nullptr)." << endl;
        return;
    }
    if (isEmptyBuild(p)) {
        cout << "Error deleteBuildByValue: Karakter ini belum punya build." << endl;
        return;
    }
    adrBuild target = findBuild(p, namaBuild);
    if (target == nullptr) {
        cout << "Error deleteBuildByValue: Build '" << namaBuild << "' tidak ditemukan." << endl;
        return;
    }
    if (target == p->firstBuild) {
        deleteFirstBuild(p, q);
    } else if (target->next == nullptr) {
        deleteLastBuild(p, q);
    } else {
        deleteAfterBuild(p, target->prev, q);
    }
}

adrBuild findBuild(adrKarakter p, string namaBuild) {
    if (p == nullptr || isEmptyBuild(p) || namaBuild == "") {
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
        cout << "Error printBuild: Karakter tidak ditemukan." << endl;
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
        cout << "Data Masih Kosong." << endl;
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
    if (p == nullptr) return 0;
    int count = 0;
    adrBuild q = p->firstBuild;
    while (q != nullptr) {
        count++;
        q = q->next;
    }
    return count;
}

adrBuild getMaxDamageBuild(adrKarakter p) {
    if (p == nullptr || isEmptyBuild(p)) {
        return nullptr;
    }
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
    if (p == nullptr) return 0;
    int total = 0;
    adrBuild q = p->firstBuild;
    while (q != nullptr) {
        total += q->info.totalDamage;
        q = q->next;
    }
    return total;
}

void tampilkanMenu() {
    cout << "\n=== GAME CHARACTER BUILD MANAGEMENT ===" << endl;
    cout << "1.  Muat Data Uji Otomatis" << endl;
    cout << "2.  Tambah Karakter" << endl;
    cout << "3.  Tampilkan Semua Karakter" << endl;
    cout << "4.  Cari Karakter berdasarkan ID" << endl;
    cout << "5.  Hapus Karakter berdasarkan ID" << endl;
    cout << "6.  Tambah Build ke Karakter" << endl;
    cout << "7.  Cari & Tampilkan Build Karakter" << endl;
    cout << "8.  Hapus Build berdasarkan Nama" << endl;
    cout << "9.  Tampilkan Seluruh Karakter & Build" << endl;
    cout << "10. Rekap Statistik Build Karakter" << endl;
    cout << "0.  Keluar" << endl;
}

void loadDataUji(ListKarakter &L) {
    if (L.nextId > 101) {
        cout << "Data uji hanya dapat dimuat saat belum ada karakter yang dibuat!" << endl;
        return;
    }

    adrKarakter k1 = createElemenKarakter("Arthur", "Tank", 40);
    adrKarakter k2 = createElemenKarakter("Lyra", "Mage", 35);
    adrKarakter k3 = createElemenKarakter("Kael", "Assassin", 38);
    adrKarakter k4 = createElemenKarakter("Freya", "Support", 30);

    insertLastKarakter(L, k1);
    insertLastKarakter(L, k2);
    insertLastKarakter(L, k3);
    insertLastKarakter(L, k4);

    insertLastBuild(k1, createElemenBuild("Bertahan", "Perisai-Baja", 1200));
    insertLastBuild(k1, createElemenBuild("Serang", "Pedang-Api", 3400));

    insertLastBuild(k2, createElemenBuild("Burst", "Tongkat-Es", 5200));
    insertLastBuild(k2, createElemenBuild("Support", "Jubah-Cahaya", 800));

    insertLastBuild(k3, createElemenBuild("Crit", "Belati-Bayangan", 6100));

    cout << "Data uji awal berhasil dimuat!" << endl;
}
