#include "pc_storage.h"
#include <iostream>

void createListBox(ListBox &LB) {
    LB.first = nullptr;
}

adrBox alokasiBox(int id, string nama, int kapasitas) {
    adrBox B = new elmBox;
    B->idBox = id;
    B->namaBox = nama;
    B->kapasitas = kapasitas;
    B->jumlahIsi = 0;
    B->firstPokemon = nullptr;
    B->next = nullptr;
    return B;
}

adrPokemon alokasiPokemonBox(Pokemon P) {
    adrPokemon node = new elmPokemon;
    node->info = P;
    node->next = nullptr;
    return node;
}

void insertBox(ListBox &LB, adrBox B) {
    if (LB.first == nullptr) {
        LB.first = B;
    } else {
        adrBox curr = LB.first;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = B;
    }
}

bool deleteBox(ListBox &LB, int idBox, string &msg) {
    adrBox curr = LB.first;
    adrBox prev = nullptr;
    while (curr != nullptr && curr->idBox != idBox) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) {
        msg = "Box tidak ditemukan.";
        return false;
    }
    if (curr->jumlahIsi > 0) {
        msg = "Gagal: " + curr->namaBox + " masih berisi Pokemon!";
        return false;
    }
    string nama = curr->namaBox;
    if (prev == nullptr) {
        LB.first = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;
    msg = nama + " berhasil dihapus.";
    return true;
}

adrBox findBox(ListBox LB, int idBox) {
    adrBox curr = LB.first;
    while (curr != nullptr) {
        if (curr->idBox == idBox) return curr;
        curr = curr->next;
    }
    return nullptr;
}

bool insertPokemonToBox(adrBox B, Pokemon P) {
    if (B == nullptr || B->jumlahIsi >= B->kapasitas) return false;
    adrPokemon node = alokasiPokemonBox(P);
    if (B->firstPokemon == nullptr) {
        B->firstPokemon = node;
    } else {
        adrPokemon curr = B->firstPokemon;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = node;
    }
    B->jumlahIsi++;
    return true;
}

bool deletePokemonFromBox(adrBox B, int idPokemon, Pokemon &outPoke) {
    if (B == nullptr || B->firstPokemon == nullptr) return false;
    adrPokemon curr = B->firstPokemon;
    adrPokemon prev = nullptr;
    while (curr != nullptr && curr->info.idPokemon != idPokemon) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) return false;

    outPoke = curr->info;
    if (prev == nullptr) {
        B->firstPokemon = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;
    B->jumlahIsi--;
    return true;
}

adrPokemon findPokemonInBox(adrBox B, int idPokemon) {
    if (B == nullptr) return nullptr;
    adrPokemon curr = B->firstPokemon;
    while (curr != nullptr) {
        if (curr->info.idPokemon == idPokemon) return curr;
        curr = curr->next;
    }
    return nullptr;
}

bool isIdExistGlobal(ListParty LP, ListBox LB, int id) {
    if (findPartyByID(LP, id) != nullptr) return true;
    adrBox curr = LB.first;
    while (curr != nullptr) {
        if (findPokemonInBox(curr, id) != nullptr) return true;
        curr = curr->next;
    }
    return false;
}

void findPokemonAllBox(ListBox LB, string nama) {
    bool ketemu = false;
    for (adrBox B = LB.first; B != nullptr; B = B->next)
        for (adrPokemon p = B->firstPokemon; p != nullptr; p = p->next)
            if (p->info.namaPokemon == nama) {
                cout << "  [" << B->namaBox << " (ID:" << B->idBox << ")] ID: " << p->info.idPokemon
                     << " | " << nama << " (" << p->info.tipe << ") Lv." << p->info.level << endl;
                ketemu = true;
            }
    if (!ketemu) cout << "  Tidak ditemukan di PC Storage.\n";
}

void printBox(adrBox B) {
    if (B == nullptr) { cout << "Box tidak ditemukan.\n"; return; }
    cout << B->namaBox << " (ID:" << B->idBox << ") [" << B->jumlahIsi << "/" << B->kapasitas << "]"
         << (B->firstPokemon == nullptr ? " (kosong)" : "") << endl;
    for (adrPokemon p = B->firstPokemon; p != nullptr; p = p->next)
        cout << "  |-- [" << p->info.idPokemon << "] " << p->info.namaPokemon << " (" << p->info.tipe
             << ") Lv " << p->info.level << " | HP " << p->info.hpSekarang << "/" << p->info.hpMax << endl;
}

void printAllBox(ListBox LB) {
    cout << "\n=== PC STORAGE ===\n";
    for (adrBox B = LB.first; B != nullptr; B = B->next) printBox(B);
}
