#include <iostream>
#include "Tubes.h"
using namespace std;

int main()
{
    ListKarakter L;
    createListKarakter(L);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanMenu();
        cin >> pilihan;

        if (pilihan == 1) {
            loadDataUji(L);

        } else if (pilihan == 2) {
            int id, level, metode, idAcuan;
            string nama, role;
            cout << "ID Karakter (unik): ";
            cin >> id;
            if (findKarakter(L, id) != nullptr) {
                cout << "Gagal: ID Karakter " << id << " sudah digunakan!" << endl;
            } else {
                cout << "Nama Karakter (tanpa spasi): ";
                cin >> nama;
                cout << "Role (tanpa spasi): ";
                cin >> role;
                cout << "Level: ";
                cin >> level;

                adrKarakter p = createElemenKarakter(id, nama, role, level);
                cout << "Posisi insert (1. First | 2. Last | 3. After): ";
                cin >> metode;
                if (metode == 1) {
                    insertFirstKarakter(L, p);
                    cout << "Karakter berhasil ditambahkan di awal." << endl;
                } else if (metode == 2) {
                    insertLastKarakter(L, p);
                    cout << "Karakter berhasil ditambahkan di akhir." << endl;
                } else if (metode == 3) {
                    cout << "Masukkan ID karakter acuan: ";
                    cin >> idAcuan;
                    adrKarakter prec = findKarakter(L, idAcuan);
                    if (prec != nullptr) {
                        insertAfterKarakter(L, prec, p);
                        cout << "Karakter berhasil ditambahkan setelah ID " << idAcuan << "." << endl;
                    } else {
                        cout << "Karakter acuan tidak ditemukan. Penambahan dibatalkan." << endl;
                        delete p;
                    }
                }
            }

        } else if (pilihan == 3) {
            cout << "\n[DAFTAR KARAKTER]" << endl;
            printKarakter(L);

        } else if (pilihan == 4) {
            int id;
            cout << "Masukkan ID Karakter yang dicari: ";
            cin >> id;
            adrKarakter p = findKarakter(L, id);
            if (p != nullptr) {
                cout << "Ditemukan -> [" << p->info.idKarakter << "] "
                     << p->info.nama << " | Role: " << p->info.role
                     << " | Level: " << p->info.level << endl;
            } else {
                cout << "Karakter dengan ID " << id << " tidak ditemukan." << endl;
            }

        } else if (pilihan == 5) {
            int metode, idAcuan;
            adrKarakter hapusP = nullptr;
            cout << "Posisi delete (1. First | 2. Last | 3. After): ";
            cin >> metode;
            if (metode == 1) {
                deleteFirstKarakter(L, hapusP);
            } else if (metode == 2) {
                deleteLastKarakter(L, hapusP);
            } else if (metode == 3) {
                cout << "Masukkan ID karakter acuan sebelum yang dihapus: ";
                cin >> idAcuan;
                adrKarakter prec = findKarakter(L, idAcuan);
                deleteAfterKarakter(L, prec, hapusP);
            }
            if (hapusP != nullptr) {
                cout << "Karakter " << hapusP->info.nama << " beserta seluruh build-nya berhasil dihapus." << endl;
                delete hapusP;
            }

        } else if (pilihan == 6) {
            int id, dmg, metode;
            string namaBuild, equipment, buildAcuan;
            cout << "Masukkan ID Karakter tujuan: ";
            cin >> id;
            adrKarakter p = findKarakter(L, id);
            if (p == nullptr) {
                cout << "Karakter dengan ID " << id << " tidak ditemukan. Penambahan dibatalkan." << endl;
            } else {
                cout << "Nama Build (tanpa spasi): ";
                cin >> namaBuild;
                cout << "Equipment (gunakan '-' sebagai spasi): ";
                cin >> equipment;
                cout << "Total Damage: ";
                cin >> dmg;

                adrBuild q = createElemenBuild(namaBuild, equipment, dmg);
                cout << "Posisi insert build (1. First | 2. Last | 3. After): ";
                cin >> metode;
                if (metode == 1) {
                    insertFirstBuild(p, q);
                    cout << "Build ditambahkan di awal daftar build " << p->info.nama << "." << endl;
                } else if (metode == 2) {
                    insertLastBuild(p, q);
                    cout << "Build ditambahkan di akhir daftar build " << p->info.nama << "." << endl;
                } else if (metode == 3) {
                    cout << "Masukkan nama build acuan: ";
                    cin >> buildAcuan;
                    adrBuild prec = findBuild(p, buildAcuan);
                    if (prec != nullptr) {
                        insertAfterBuild(p, prec, q);
                        cout << "Build ditambahkan setelah " << buildAcuan << "." << endl;
                    } else {
                        cout << "Build acuan tidak ditemukan. Penambahan dibatalkan." << endl;
                        delete q;
                    }
                }
            }

        } else if (pilihan == 7) {
            int id;
            string namaBuild;
            cout << "Masukkan ID Karakter: ";
            cin >> id;
            adrKarakter p = findKarakter(L, id);
            if (p == nullptr) {
                cout << "Karakter tidak ditemukan." << endl;
            } else {
                cout << "\nDaftar Build milik " << p->info.nama << ":" << endl;
                printBuild(p);

                cout << "Cari build spesifik (ketik nama build, atau '-' untuk lewati): ";
                cin >> namaBuild;
                if (namaBuild != "-") {
                    adrBuild q = findBuild(p, namaBuild);
                    if (q != nullptr) {
                        cout << "Build ditemukan -> " << q->info.namaBuild
                             << " (" << q->info.equipment << ", DMG: " << q->info.totalDamage << ")" << endl;
                    } else {
                        cout << "Build '" << namaBuild << "' tidak ditemukan pada karakter ini." << endl;
                    }
                }
            }

        } else if (pilihan == 8) {
            int id, metode;
            string buildAcuan;
            cout << "Masukkan ID Karakter: ";
            cin >> id;
            adrKarakter p = findKarakter(L, id);
            if (p == nullptr) {
                cout << "Karakter tidak ditemukan." << endl;
            } else if (isEmptyBuild(p)) {
                cout << "Karakter ini belum punya build yang bisa dihapus." << endl;
            } else {
                adrBuild hapusQ = nullptr;
                cout << "Posisi delete build (1. First | 2. Last | 3. After): ";
                cin >> metode;
                if (metode == 1) {
                    deleteFirstBuild(p, hapusQ);
                } else if (metode == 2) {
                    deleteLastBuild(p, hapusQ);
                } else if (metode == 3) {
                    cout << "Masukkan nama build acuan sebelum yang dihapus: ";
                    cin >> buildAcuan;
                    adrBuild prec = findBuild(p, buildAcuan);
                    deleteAfterBuild(p, prec, hapusQ);
                }
                if (hapusQ != nullptr) {
                    cout << "Build '" << hapusQ->info.namaBuild << "' berhasil dihapus dari " << p->info.nama << "." << endl;
                    delete hapusQ;
                } else {
                    cout << "Penghapusan build gagal atau elemen tidak ditemukan." << endl;
                }
            }

        } else if (pilihan == 9) {
            cout << "\n[SELURUH STRUKTUR MULTI LINKED LIST]" << endl;
            printAll(L);

        } else if (pilihan == 10) {
            int id;
            cout << "Masukkan ID Karakter: ";
            cin >> id;
            adrKarakter p = findKarakter(L, id);
            if (p == nullptr) {
                cout << "Karakter tidak ditemukan." << endl;
            } else {
                cout << "\nStatistik Build " << p->info.nama << ":" << endl;
                cout << "- Jumlah Build       : " << countBuild(p) << endl;
                cout << "- Akumulasi Damage   : " << getTotalDamageKarakter(p) << endl;
                adrBuild maxB = getMaxDamageBuild(p);
                if (maxB != nullptr) {
                    cout << "- Build DMG Tertinggi: " << maxB->info.namaBuild
                         << " (" << maxB->info.totalDamage << ")" << endl;
                } else {
                    cout << "- Build DMG Tertinggi: belum punya build" << endl;
                }
            }
        }
    }

    return 0;
}
