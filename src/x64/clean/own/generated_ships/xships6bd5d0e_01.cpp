// xships6bd5d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6bd5d0e_calls.h"

namespace game::xships6bd5d0e {
namespace {
// 6BD5D0
s32 LandingSlotMessage_AcceptsType(s32 arg1) {
    if (arg1 != 132 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::LandingSlotMessage_AcceptsType), "auto_ships", "LandingSlotMessage_AcceptsType", GAME_STDCALL(LandingSlotMessage_AcceptsType)},
};
const bool installed = install(rows);
}  // namespace
}
