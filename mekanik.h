#ifndef MEKANIK_H
#define MEKANIK_H

#include "party.h"
#include "pc_storage.h"
#include <string>

bool bolehDeposit(ListParty LP);
adrBox cariBoxKosong(ListBox LB);
bool tangkapPokemon(ListParty &LP, ListBox &LB, Pokemon P, string &msg);
bool depositPokemon(ListParty &LP, ListBox &LB, int slotParty, int idBox, string &msg);
bool withdrawPokemon(ListParty &LP, ListBox &LB, int idBox, int idPokemon, string &msg);
bool tukarPosisiParty(ListParty &LP, int slot1, int slot2, string &msg);
bool lepasPokemonParty(ListParty &LP, int slotParty, string &msg);
bool lepasPokemonBox(ListBox &LB, int idBox, int idPokemon, string &msg);
bool healParty(ListParty &LP, string &msg);
bool naikkanLevelParty(ListParty &LP, int slotParty, string &msg);
bool ujiDamageParty(ListParty &LP, string &msg);

#endif
