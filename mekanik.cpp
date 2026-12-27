#include "mekanik.h"
#include <utility>
#include <algorithm>

bool bolehDeposit(ListParty LP) {
    return LP.jumlahParty > 1;
}

adrBox cariBoxKosong(ListBox LB) {
    adrBox curr = LB.first;
    while (curr != nullptr) {
        if (curr->jumlahIsi < curr->kapasitas) return curr;
        curr = curr->next;
    }
    return nullptr;
}

bool tangkapPokemon(ListParty &LP, ListBox &LB, Pokemon P, string &msg) {
    if (LP.jumlahParty < 6) {
        adrParty node = alokasiParty(P);
        insertLastParty(LP, node);
        msg = "Berhasil! " + P.namaPokemon + " masuk ke Party (Slot " + to_string(LP.jumlahParty) + ").";
        return true;
    } else {
        adrBox targetBox = cariBoxKosong(LB);
        if (targetBox != nullptr) {
            insertPokemonToBox(targetBox, P);
            msg = "Party penuh (6/6)! " + P.namaPokemon + " otomatis dikirim ke " + targetBox->namaBox + ".";
            return true;
        } else {
            msg = "Penangkapan gagal: Party penuh dan semua Box penuh!";
            return false;
        }
    }
}

bool depositPokemon(ListParty &LP, ListBox &LB, int slotParty, int idBox, string &msg) {
    adrParty targetPoke = findPartyBySlot(LP, slotParty);
    if (targetPoke == nullptr) {
        msg = "Deposit gagal: Pilih slot party yang valid terlebih dahulu.";
        return false;
    }
    if (!bolehDeposit(LP)) {
        msg = "Deposit ditolak: " + targetPoke->info.namaPokemon + " adalah satu-satunya Pokemon di party!";
        return false;
    }
    adrBox targetBox = findBox(LB, idBox);
    if (targetBox == nullptr) {
        msg = "Deposit gagal: Box tujuan tidak ditemukan.";
        return false;
    }
    if (targetBox->jumlahIsi >= targetBox->kapasitas) {
        msg = "Deposit ditolak: " + targetBox->namaBox + " sudah penuh (" + to_string(targetBox->kapasitas) + "/" + to_string(targetBox->kapasitas) + ").";
        return false;
    }

    Pokemon data = targetPoke->info;
    deleteParty(LP, targetPoke);
    dealokasiParty(targetPoke);
    insertPokemonToBox(targetBox, data);
    msg = "Deposit berhasil: " + data.namaPokemon + " dipindahkan ke " + targetBox->namaBox + ".";
    return true;
}

bool withdrawPokemon(ListParty &LP, ListBox &LB, int idBox, int idPokemon, string &msg) {
    if (LP.jumlahParty >= 6) {
        msg = "Withdraw ditolak: Party sudah penuh (6/6)!";
        return false;
    }
    adrBox targetBox = findBox(LB, idBox);
    if (targetBox == nullptr) {
        msg = "Withdraw gagal: Box tidak ditemukan.";
        return false;
    }
    Pokemon data;
    if (!deletePokemonFromBox(targetBox, idPokemon, data)) {
        msg = "Withdraw gagal: Pilih Pokemon di Box terlebih dahulu.";
        return false;
    }
    adrParty node = alokasiParty(data);
    insertLastParty(LP, node);
    msg = "Withdraw berhasil: " + data.namaPokemon + " masuk ke Party (Slot " + to_string(LP.jumlahParty) + ").";
    return true;
}

bool tukarPosisiParty(ListParty &LP, int slot1, int slot2, string &msg) {
    if (slot1 == slot2) {
        msg = "Nomor slot sama, tidak ada perubahan.";
        return false;
    }
    if (slot1 > slot2) swap(slot1, slot2);

    adrParty A = findPartyBySlot(LP, slot1);
    adrParty B = findPartyBySlot(LP, slot2);
    if (A == nullptr || B == nullptr) {
        msg = "Tukar posisi gagal: Slot tidak valid.";
        return false;
    }

    if (A->next == B) {
        adrParty prevA = A->prev;
        adrParty nextB = B->next;

        if (prevA != nullptr) prevA->next = B; else LP.first = B;
        if (nextB != nullptr) nextB->prev = A; else LP.last = A;

        B->prev = prevA;
        B->next = A;
        A->prev = B;
        A->next = nextB;
    } else {
        adrParty prevA = A->prev;
        adrParty nextA = A->next;
        adrParty prevB = B->prev;
        adrParty nextB = B->next;

        if (prevA != nullptr) prevA->next = B; else LP.first = B;
        if (nextA != nullptr) nextA->prev = B;
        if (prevB != nullptr) prevB->next = A;
        if (nextB != nullptr) nextB->prev = A; else LP.last = A;

        A->prev = prevB;
        A->next = nextB;
        B->prev = prevA;
        B->next = nextA;
    }

    msg = "Swap slot " + to_string(slot1) + " <-> " + to_string(slot2) + " berhasil! Lead: " + LP.first->info.namaPokemon + ".";
    return true;
}

bool lepasPokemonParty(ListParty &LP, int slotParty, string &msg) {
    adrParty target = findPartyBySlot(LP, slotParty);
    if (target == nullptr) {
        msg = "Release gagal: Pilih Pokemon di Party terlebih dahulu.";
        return false;
    }
    if (!bolehDeposit(LP)) {
        msg = "Release ditolak: " + target->info.namaPokemon + " adalah satu-satunya Pokemon di party!";
        return false;
    }
    string nama = target->info.namaPokemon;
    deleteParty(LP, target);
    dealokasiParty(target);
    msg = nama + " telah dilepaskan (Release).";
    return true;
}

bool lepasPokemonBox(ListBox &LB, int idBox, int idPokemon, string &msg) {
    adrBox targetBox = findBox(LB, idBox);
    if (targetBox == nullptr) {
        msg = "Release gagal: Box tidak ditemukan.";
        return false;
    }
    Pokemon data;
    if (deletePokemonFromBox(targetBox, idPokemon, data)) {
        msg = data.namaPokemon + " dilepaskan dari " + targetBox->namaBox + ".";
        return true;
    } else {
        msg = "Release gagal: Pilih Pokemon di Box terlebih dahulu.";
        return false;
    }
}

bool healParty(ListParty &LP, string &msg) {
    adrParty curr = LP.first;
    while (curr != nullptr) {
        curr->info.hpSekarang = curr->info.hpMax;
        curr->info.pingsan = false;
        curr = curr->next;
    }
    msg = "Semua Pokemon di Party telah dipulihkan HP-nya!";
    return true;
}

bool naikkanLevelParty(ListParty &LP, int slotParty, string &msg) {
    adrParty target = findPartyBySlot(LP, slotParty);
    if (target == nullptr) {
        msg = "Level Up gagal: Pilih slot Party terlebih dahulu.";
        return false;
    }
    target->info.level++;
    target->info.hpMax += 4;
    target->info.hpSekarang = target->info.hpMax;
    msg = target->info.namaPokemon + " naik ke Lv." + to_string(target->info.level) + " (HP Max: " + to_string(target->info.hpMax) + ")!";
    return true;
}

bool ujiDamageParty(ListParty &LP, string &msg) {
    adrParty curr = LP.first;
    while (curr != nullptr) {
        curr->info.hpSekarang = max(1, curr->info.hpSekarang - 8);
        curr = curr->next;
    }
    msg = "Simulasi battle: Semua Pokemon Party menerima -8 damage!";
    return true;
}
