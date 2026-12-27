#include <iostream>
#include <string>
#include <cstdlib>
#include "mekanik.h"
using namespace std;

string baca(string tanya) {
    string s;
    cout << tanya;
    if (!(cin >> s)) exit(0);
    return s;
}

int angka(string tanya) {
    while (true) {
        string s = baca(tanya);
        if (s.size() < 7 && s.find_first_not_of("0123456789") == string::npos) return stoi(s);
        cout << "Masukkan angka.\n";
    }
}

void initDataAwal(ListParty &LP, ListBox &LB) {
    createListParty(LP);
    createListBox(LB);
    for (int i = 1; i <= 3; i++) insertBox(LB, alokasiBox(i, "Box " + to_string(i), 5));
    insertLastParty(LP, alokasiParty({1, "Charmander", "Fire", 8, 30, 30, false}));
    insertLastParty(LP, alokasiParty({2, "Pidgey", "Flying", 5, 22, 22, false}));
    insertLastParty(LP, alokasiParty({3, "Rattata", "Normal", 3, 18, 18, false}));
    insertPokemonToBox(findBox(LB, 1), {4, "Zubat", "Poison", 6, 20, 20, false});
    insertPokemonToBox(findBox(LB, 1), {5, "Caterpie", "Bug", 4, 16, 16, false});
    insertPokemonToBox(findBox(LB, 3), {6, "Geodude", "Rock", 7, 25, 25, false});
}

int main() {
    ListParty LP;
    ListBox LB;
    initDataAwal(LP, LB);
    int pilih;
    do {
        cout << "\n=== POKEMON PARTY & PC STORAGE ===\n"
             << " 1. Tangkap Pokemon      8. Naikkan level\n"
             << " 2. Lihat party          9. Heal party\n"
             << " 3. Tukar posisi        10. Lepas dari party\n"
             << " 4. Deposit ke Box      11. Lepas dari Box\n"
             << " 5. Withdraw dari Box   12. Tambah Box\n"
             << " 6. Lihat semua Box     13. Hapus Box kosong\n"
             << " 7. Cari Pokemon         0. Keluar\n";
        pilih = angka("Pilihan: ");
        string msg;
        if (pilih == 1) {
            Pokemon P;
            P.idPokemon = angka("ID: ");
            if (isIdExistGlobal(LP, LB, P.idPokemon)) {
                cout << "Gagal: ID Pokemon sudah ada di Party atau PC Storage.\n";
                continue;
            }
            P.namaPokemon = baca("Nama (tanpa spasi): ");
            P.tipe = baca("Tipe: ");
            P.level = angka("Level (1-100): ");
            P.hpMax = angka("HP maksimum: ");
            if (P.level < 1 || P.level > 100 || P.hpMax < 1) {
                cout << "Level atau HP tidak valid.\n";
                continue;
            }
            P.hpSekarang = P.hpMax;
            P.pingsan = false;
            tangkapPokemon(LP, LB, P, msg);
        } else if (pilih == 2) {
            printPartyForward(LP);
            printPartyBackward(LP);
            printChainParty(LP);
        } else if (pilih == 3) {
            printPartyForward(LP);
            int a = angka("Slot pertama: ");
            int b = angka("Slot kedua: ");
            cout << "Sebelum: ";
            printChainParty(LP);
            if (tukarPosisiParty(LP, a, b, msg)) {
                cout << "Sesudah: ";
                printChainParty(LP);
            }
        } else if (pilih == 4) {
            printPartyForward(LP);
            printAllBox(LB);
            int slot = angka("Slot party: ");
            int box = angka("ID Box tujuan: ");
            depositPokemon(LP, LB, slot, box, msg);
        } else if (pilih == 5) {
            printAllBox(LB);
            int box = angka("ID Box: ");
            int id = angka("ID Pokemon: ");
            withdrawPokemon(LP, LB, box, id, msg);
        } else if (pilih == 6) {
            printAllBox(LB);
        } else if (pilih == 7) {
            string nama = baca("Nama Pokemon: ");
            adrParty p = findPartyByNama(LP, nama);
            if (p != nullptr) cout << "  Ditemukan di Party (ID " << p->info.idPokemon << ").\n";
            else cout << "  Tidak ditemukan di Party.\n";
            findPokemonAllBox(LB, nama);
        } else if (pilih == 8) {
            printPartyForward(LP);
            naikkanLevelParty(LP, angka("Slot party: "), msg);
        } else if (pilih == 9) {
            healParty(LP, msg);
        } else if (pilih == 10) {
            printPartyForward(LP);
            int slot = angka("Slot party: ");
            if (baca("Yakin lepas? (y/n): ") == "y") lepasPokemonParty(LP, slot, msg);
            else msg = "Dibatalkan.";
        } else if (pilih == 11) {
            printAllBox(LB);
            int box = angka("ID Box: ");
            int id = angka("ID Pokemon: ");
            if (baca("Yakin lepas? (y/n): ") == "y") lepasPokemonBox(LB, box, id, msg);
            else msg = "Dibatalkan.";
        } else if (pilih == 12) {
            int id = 1;
            while (findBox(LB, id) != nullptr) id++;
            insertBox(LB, alokasiBox(id, "Box " + to_string(id), 5));
            msg = "Box " + to_string(id) + " ditambahkan.";
        } else if (pilih == 13) {
            printAllBox(LB);
            deleteBox(LB, angka("ID Box: "), msg);
        } else if (pilih != 0) {
            msg = "Pilihan tidak ada.";
        }
        if (!msg.empty()) cout << msg << endl;
    } while (pilih != 0);
    return 0;
}
