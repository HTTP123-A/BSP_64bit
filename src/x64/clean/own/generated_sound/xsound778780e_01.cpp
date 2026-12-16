// xsound778780e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound778780e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound778780e {
namespace {
// 778780
void VoiceMuteTable_SetMuted(VoiceMuteTable* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    const s32 find = exe::VoiceMuteTable_Find(self, arg1, arg2);
    const s32 find2 = exe::VoiceMuteTable_Find(self, arg3, arg4);
    if (find >= 0 && find2 >= 0) at<u8>(self, find * 8 + find2) = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_VoiceMuteTable_SetMuted), "auto_sound", "VoiceMuteTable_SetMuted", GAME_MEMBER(VoiceMuteTable_SetMuted)},
};
extern "C" const x32::Fn k3a_00778780 = GAME_MEMBER(VoiceMuteTable_SetMuted); extern "C" void k3_00778780(x32::Cpu& c) { k3a_00778780(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
