// xsound778780e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound778780e_calls.h"

namespace game::xsound778780e {
namespace {
// 778780
void VoiceMuteTable_SetMuted(VoiceMuteTable* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    const s32 find = exe::VoiceMuteTable_Find(self, arg1, arg2);
    const s32 find2 = exe::VoiceMuteTable_Find(self, arg3, arg4);
    if (find >= 0 && find2 >= 0) at<u8>(self, find * 8 + find2) = 1;
}

x32::Rep rows[] = {
    {0x778780, "auto_sound", "VoiceMuteTable_SetMuted", GAME_MEMBER(VoiceMuteTable_SetMuted)},
};
const bool installed = install(rows);
}  // namespace
}
