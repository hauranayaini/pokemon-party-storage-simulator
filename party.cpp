#include "party.h"
#include <iostream>
#include <iomanip>

void createListParty(ListParty &L) {
    L.first = nullptr;
    L.last = nullptr;
    L.jumlahParty = 0;
}

adrParty alokasiParty(Pokemon P) {
    adrParty node = new elmParty;
    node->info = P;
    node->next = nullptr;
    node->prev = nullptr;
    return node;
}

void dealokasiParty(adrParty &P) {
    delete P;
    P = nullptr;
}

void insertLastParty(ListParty &L, adrParty P) {
    if (L.jumlahParty >= 6) return;
    P->next = nullptr;
    P->prev = nullptr;
    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        L.last->next = P;
        P->prev = L.last;
        L.last = P;
    }
    L.jumlahParty++;
}

void deleteFirstParty(ListParty &L, adrParty &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else if (L.first == L.last) {
        P = L.first;
        L.first = nullptr;
        L.last = nullptr;
        L.jumlahParty--;
    } else {
        P = L.first;
        L.first = L.first->next;
        L.first->prev = nullptr;
        P->next = nullptr;
        L.jumlahParty--;
    }
}

void deleteLastParty(ListParty &L, adrParty &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else if (L.first == L.last) {
        deleteFirstParty(L, P);
    } else {
        P = L.last;
        L.last = L.last->prev;
        L.last->next = nullptr;
        P->prev = nullptr;
        L.jumlahParty--;
    }
}

void deleteParty(ListParty &L, adrParty P) {
    if (P == nullptr || L.first == nullptr) return;
    if (P == L.first) {
        adrParty temp;
        deleteFirstParty(L, temp);
    } else if (P == L.last) {
        adrParty temp;
        deleteLastParty(L, temp);
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
        P->next = nullptr;
        P->prev = nullptr;
        L.jumlahParty--;
    }
}

adrParty findPartyByID(ListParty L, int id) {
    adrParty curr = L.first;
    while (curr != nullptr) {
        if (curr->info.idPokemon == id) return curr;
        curr = curr->next;
    }
    return nullptr;
}

adrParty findPartyBySlot(ListParty L, int slot) {
    if (slot < 1 || slot > L.jumlahParty) return nullptr;
    adrParty curr = L.first;
    int idx = 1;
    while (curr != nullptr && idx < slot) {
        curr = curr->next;
        idx++;
    }
    return curr;
}

adrParty findPartyByNama(ListParty L, string nama) {
    adrParty curr = L.first;
    while (curr != nullptr && curr->info.namaPokemon != nama) curr = curr->next;
    return curr;
}

static void printBaris(int slot, Pokemon P) {
    cout << left << setw(6) << slot << setw(5) << P.idPokemon << setw(14) << P.namaPokemon
         << setw(10) << P.tipe << setw(5) << P.level << P.hpSekarang << "/" << P.hpMax
         << (slot == 1 ? "  <- lead" : "") << endl;
}

void printPartyForward(ListParty L) {
    cout << "\n=== PARTY (" << L.jumlahParty << "/6) ===\nSlot  ID   Nama          Tipe      Lv   HP\n";
    int slot = 1;
    for (adrParty c = L.first; c != nullptr; c = c->next) printBaris(slot++, c->info);
}

void printPartyBackward(ListParty L) {
    cout << "\n=== PARTY (belakang -> depan) ===\nSlot  ID   Nama          Tipe      Lv   HP\n";
    int slot = L.jumlahParty;
    for (adrParty c = L.last; c != nullptr; c = c->prev) printBaris(slot--, c->info);
}

void printChainParty(ListParty L) {
    cout << "NIL <- ";
    for (adrParty c = L.first; c != nullptr; c = c->next)
        cout << "[" << c->info.namaPokemon << "]" << (c->next != nullptr ? " <-> " : "");
    cout << " -> NIL\n";
}
