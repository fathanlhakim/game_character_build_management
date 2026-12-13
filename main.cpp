#include <iostream>
#include "tubes.h"

using namespace std;

int main() {
    ListKarakter L;
    createListKarakter(L);

    int pilihan = -1;
    bool valid;

    while (pilihan != 0) {
        tampilkanMenu();

        valid = false;
        while (!valid) {
            cout << "Pilih menu (0 - 10): ";
            cin >> pilihan;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Input tidak valid! Harap masukkan angka menu (0 - 10)." << endl;
            } else if (pilihan < 0 || pilihan > 10) {
                cout << "Pilihan menu tidak tersedia! Silakan pilih angka 0 - 10." << endl;
            } else {
                valid = true;
            }
        }

        if (pilihan == 1) {
            loadDataUji(L);

        } else if (pilihan == 2) {
            int level, metode, idAcuan;
            string nama, role;

            cout << "ID Karakter otomatis: " << L.nextId << endl;

            valid = false;
            while (!valid) {
                cout << "Nama Karakter (tanpa spasi): ";
                cin >> nama;
                if (cin.fail() || nama == "") {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Nama tidak valid! Silakan ulangi." << endl;
                } else {
                    valid = true;
                }
            }

            valid = false;
            while (!valid) {
                cout << "Role (tanpa spasi): ";
                cin >> role;
                if (cin.fail() || role == "") {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Role tidak valid! Silakan ulangi." << endl;
                } else {
                    valid = true;
                }
            }

            valid = false;
            while (!valid) {
                cout << "Level (1 - 999): ";
                cin >> level;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Input tidak valid! Level harus berupa angka." << endl;
                } else if (level <= 0 || level > 999) {
                    cout << "Level harus antara 1 - 999! Silakan ulangi." << endl;
                } else {
                    valid = true;
                }
            }

            adrKarakter p = createElemenKarakter(nama, role, level);

            valid = false;
            while (!valid) {
                cout << "Posisi insert (1. First | 2. Last | 3. After): ";
                cin >> metode;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Input tidak valid! Harap masukkan angka 1, 2, atau 3." << endl;
                } else if (metode < 1 || metode > 3) {
                    cout << "Pilihan posisi tidak tersedia! Pilih 1, 2, atau 3." << endl;
                } else {
                    valid = true;
                }
            }

            if (metode == 1) {
                insertFirstKarakter(L, p);
                cout << "Karakter berhasil ditambahkan di awal dengan ID " << p->info.idKarakter << "." << endl;
            } else if (metode == 2) {
                insertLastKarakter(L, p);
                cout << "Karakter berhasil ditambahkan di akhir dengan ID " << p->info.idKarakter << "." << endl;
            } else if (metode == 3) {
                if (isEmptyKarakter(L)) {
                    cout << "List masih kosong, karakter otomatis dimasukkan sebagai elemen pertama." << endl;
                    insertFirstKarakter(L, p);
                    cout << "ID Karakter: " << p->info.idKarakter << endl;
                } else {
                    adrKarakter prec = nullptr;
                    while (prec == nullptr) {
                        cout << "Masukkan ID karakter acuan: ";
                        cin >> idAcuan;
                        if (cin.fail()) {
                            cin.clear();
                            cin.ignore(10000, '\n');
                            cout << "Input tidak valid! ID harus berupa angka." << endl;
                        } else {
                            prec = findKarakter(L, idAcuan);
                            if (prec == nullptr) {
                                cout << "Karakter dengan ID " << idAcuan << " tidak ditemukan! Silakan ulangi." << endl;
                            }
                        }
                    }
                    insertAfterKarakter(L, prec, p);
                    cout << "Karakter berhasil ditambahkan setelah ID " << idAcuan
                         << " dengan ID " << p->info.idKarakter << "." << endl;
                }
            }

        } else if (pilihan == 3) {
            cout << "\n[DAFTAR KARAKTER]" << endl;
            printKarakter(L);

        } else if (pilihan == 4) {
            if (isEmptyKarakter(L)) {
                cout << "List karakter masih kosong." << endl;
            } else {
                int id;
                valid = false;
                while (!valid) {
                    cout << "Masukkan ID Karakter yang dicari: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Input tidak valid! ID harus berupa angka." << endl;
                    } else if (id <= 0) {
                        cout << "ID harus angka positif! Silakan ulangi." << endl;
                    } else {
                        valid = true;
                    }
                }

                adrKarakter p = findKarakter(L, id);
                if (p != nullptr) {
                    cout << "Ditemukan -> [" << p->info.idKarakter << "] "
                         << p->info.nama << " | Role: " << p->info.role
                         << " | Level: " << p->info.level << endl;
                } else {
                    cout << "Karakter dengan ID " << id << " tidak ditemukan." << endl;
                }
            }

        } else if (pilihan == 5) {
            if (isEmptyKarakter(L)) {
                cout << "List karakter masih kosong, tidak ada yang bisa dihapus." << endl;
            } else {
                int idHapus;
                adrKarakter hapusP = nullptr;

                while (hapusP == nullptr) {
                    cout << "Masukkan ID Karakter yang akan dihapus: ";
                    cin >> idHapus;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Input tidak valid! ID harus berupa angka." << endl;
                    } else if (findKarakter(L, idHapus) == nullptr) {
                        cout << "Karakter dengan ID " << idHapus << " tidak ditemukan! Silakan ulangi." << endl;
                    } else {
                        deleteKarakterByValue(L, idHapus, hapusP);
                    }
                }

                cout << "Karakter [" << hapusP->info.idKarakter << "] " << hapusP->info.nama
                     << " beserta seluruh build-nya berhasil dihapus." << endl;
                delete hapusP;
            }

        } else if (pilihan == 6) {
            if (isEmptyKarakter(L)) {
                cout << "List karakter masih kosong! Tambahkan karakter terlebih dahulu." << endl;
            } else {
                int id, dmg, metode;
                string namaBuild, equipment, buildAcuan;
                adrKarakter p = nullptr;

                while (p == nullptr) {
                    cout << "Masukkan ID Karakter tujuan: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Input tidak valid! ID harus berupa angka." << endl;
                    } else {
                        p = findKarakter(L, id);
                        if (p == nullptr) {
                            cout << "Karakter dengan ID " << id << " tidak ditemukan! Silakan ulangi." << endl;
                        }
                    }
                }

                valid = false;
                while (!valid) {
                    cout << "Nama Build (tanpa spasi): ";
                    cin >> namaBuild;
                    if (cin.fail() || namaBuild == "") {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Nama build tidak valid! Silakan ulangi." << endl;
                    } else if (findBuild(p, namaBuild) != nullptr) {
                        cout << "Nama build '" << namaBuild << "' sudah ada pada karakter ini! Masukkan nama lain." << endl;
                    } else {
                        valid = true;
                    }
                }

                valid = false;
                while (!valid) {
                    cout << "Equipment (gunakan '-' sebagai spasi): ";
                    cin >> equipment;
                    if (cin.fail() || equipment == "") {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Equipment tidak valid! Silakan ulangi." << endl;
                    } else {
                        valid = true;
                    }
                }

                valid = false;
                while (!valid) {
                    cout << "Total Damage (0 - 999999): ";
                    cin >> dmg;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Input tidak valid! Total Damage harus berupa angka." << endl;
                    } else if (dmg < 0 || dmg > 999999) {
                        cout << "Total Damage harus antara 0 - 999999! Silakan ulangi." << endl;
                    } else {
                        valid = true;
                    }
                }

                adrBuild q = createElemenBuild(namaBuild, equipment, dmg);

                valid = false;
                while (!valid) {
                    cout << "Posisi insert build (1. First | 2. Last | 3. After): ";
                    cin >> metode;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Input tidak valid! Harap masukkan angka 1, 2, atau 3." << endl;
                    } else if (metode < 1 || metode > 3) {
                        cout << "Pilihan posisi tidak tersedia! Pilih 1, 2, atau 3." << endl;
                    } else {
                        valid = true;
                    }
                }

                if (metode == 1) {
                    insertFirstBuild(p, q);
                    cout << "Build ditambahkan di awal daftar build " << p->info.nama << "." << endl;
                } else if (metode == 2) {
                    insertLastBuild(p, q);
                    cout << "Build ditambahkan di akhir daftar build " << p->info.nama << "." << endl;
                } else if (metode == 3) {
                    if (isEmptyBuild(p)) {
                        cout << "Build masih kosong, otomatis dimasukkan sebagai build pertama." << endl;
                        insertFirstBuild(p, q);
                    } else {
                        adrBuild prec = nullptr;
                        while (prec == nullptr) {
                            cout << "Masukkan nama build acuan: ";
                            cin >> buildAcuan;
                            prec = findBuild(p, buildAcuan);
                            if (prec == nullptr) {
                                cout << "Build acuan '" << buildAcuan << "' tidak ditemukan! Silakan ulangi." << endl;
                            }
                        }
                        insertAfterBuild(p, prec, q);
                        cout << "Build ditambahkan setelah " << buildAcuan << "." << endl;
                    }
                }
            }

        } else if (pilihan == 7) {
            if (isEmptyKarakter(L)) {
                cout << "List karakter masih kosong." << endl;
            } else {
                int id;
                string namaBuild;
                adrKarakter p = nullptr;

                while (p == nullptr) {
                    cout << "Masukkan ID Karakter: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Input tidak valid! ID harus berupa angka." << endl;
                    } else {
                        p = findKarakter(L, id);
                        if (p == nullptr) {
                            cout << "Karakter dengan ID " << id << " tidak ditemukan! Silakan ulangi." << endl;
                        }
                    }
                }

                cout << "\nDaftar Build milik " << p->info.nama << ":" << endl;
                printBuild(p);

                if (!isEmptyBuild(p)) {
                    valid = false;
                    while (!valid) {
                        cout << "Cari build spesifik (ketik nama build, atau '-' untuk lewati): ";
                        cin >> namaBuild;
                        if (namaBuild == "-") {
                            valid = true;
                        } else {
                            adrBuild q = findBuild(p, namaBuild);
                            if (q != nullptr) {
                                cout << "Build ditemukan -> " << q->info.namaBuild
                                     << " (" << q->info.equipment << ", DMG: " << q->info.totalDamage << ")" << endl;
                                valid = true;
                            } else {
                                cout << "Build '" << namaBuild << "' tidak ditemukan! Ulangi atau ketik '-' untuk lewati." << endl;
                            }
                        }
                    }
                }
            }

        } else if (pilihan == 8) {
            if (isEmptyKarakter(L)) {
                cout << "List karakter masih kosong." << endl;
            } else {
                int id;
                string namaBuildHapus;
                adrKarakter p = nullptr;

                while (p == nullptr) {
                    cout << "Masukkan ID Karakter: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Input tidak valid! ID harus berupa angka." << endl;
                    } else {
                        p = findKarakter(L, id);
                        if (p == nullptr) {
                            cout << "Karakter dengan ID " << id << " tidak ditemukan! Silakan ulangi." << endl;
                        }
                    }
                }

                if (isEmptyBuild(p)) {
                    cout << "Karakter ini belum punya build yang bisa dihapus." << endl;
                } else {
                    cout << "\nDaftar Build milik " << p->info.nama << ":" << endl;
                    printBuild(p);

                    adrBuild hapusQ = nullptr;
                    while (hapusQ == nullptr) {
                        cout << "Masukkan nama build yang akan dihapus: ";
                        cin >> namaBuildHapus;
                        if (findBuild(p, namaBuildHapus) == nullptr) {
                            cout << "Build '" << namaBuildHapus << "' tidak ditemukan! Silakan ulangi." << endl;
                        } else {
                            deleteBuildByValue(p, namaBuildHapus, hapusQ);
                        }
                    }

                    cout << "Build '" << hapusQ->info.namaBuild << "' berhasil dihapus dari " << p->info.nama << "." << endl;
                    delete hapusQ;
                }
            }

        } else if (pilihan == 9) {
            cout << "\n[SELURUH KATAKTER & BUILD]" << endl;
            printAll(L);

        } else if (pilihan == 10) {
            if (isEmptyKarakter(L)) {
                cout << "List karakter masih kosong." << endl;
            } else {
                int id;
                adrKarakter p = nullptr;

                while (p == nullptr) {
                    cout << "Masukkan ID Karakter: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Input tidak valid! ID harus berupa angka." << endl;
                    } else {
                        p = findKarakter(L, id);
                        if (p == nullptr) {
                            cout << "Karakter dengan ID " << id << " tidak ditemukan! Silakan ulangi." << endl;
                        }
                    }
                }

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

        } else if (pilihan == 0) {
            cout << "Keluar dari program. Terima kasih!" << endl;
        }
    }

    return 0;
}
