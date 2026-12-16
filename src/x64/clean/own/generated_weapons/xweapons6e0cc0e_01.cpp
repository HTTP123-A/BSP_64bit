// xweapons6e0cc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e0cc0e_calls.h"

namespace game::xweapons6e0cc0e {
namespace {
// 6E0CC0
void thunk_BSP_ObserverMember9348_Destruct(ObserverMember9348* self) {
    exe::ObserverMember9348_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::thunk_BSP_ObserverMember9348_Destruct), "auto_weapons", "thunk_BSP_ObserverMember9348_Destruct", GAME_MEMBER(thunk_BSP_ObserverMember9348_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
