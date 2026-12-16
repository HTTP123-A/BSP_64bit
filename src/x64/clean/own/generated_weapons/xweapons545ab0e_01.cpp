// xweapons545ab0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons545ab0e_calls.h"

namespace game::xweapons545ab0e {
namespace {
// 545AB0
void HudWeaponGroupEntryA_DestructUnwind(HudWeaponGroupEntryA* self) {
    exe::HudWeaponGroupEntryA_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::HudWeaponGroupEntryA_DestructUnwind), "auto_weapons", "HudWeaponGroupEntryA_DestructUnwind", GAME_MEMBER(HudWeaponGroupEntryA_DestructUnwind)},
};
const bool installed = install(rows);
}  // namespace
}
