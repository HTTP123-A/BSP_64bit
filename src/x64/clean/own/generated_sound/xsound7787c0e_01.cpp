// xsound7787c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound7787c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound7787c0e {
namespace {
// 7787C0
void VoiceMuteTable_ClearMuted(VoiceMuteTable* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    const s32 find = exe::VoiceMuteTable_Find(self, arg1, arg2);
    const s32 find2 = exe::VoiceMuteTable_Find(self, arg3, arg4);
    if (find >= 0 && find2 >= 0) at<u8>(self, find * 8 + find2) = 0;
}

// 7DE490
void PlaneEngineSound_StepParams(PlaneEngineSound* self, float dt) {
    if (!self->field_10) return;
    auto* math = &self->field_14;
    exe::Math_StepTowards(math, math->field_8, self->field_14.field_4 * dt);
    auto* math2 = &self->field_20;
    exe::Math_StepTowards(math2, math2->field_8, self->field_20.field_4 * dt);
    callVirtual(self->field_10.get(), 4, {math->field_0});
    callVirtual(self->field_10.get(), 3, {math2->field_0});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_VoiceMuteTable_ClearMuted), "auto_sound", "VoiceMuteTable_ClearMuted", GAME_MEMBER(VoiceMuteTable_ClearMuted)},
    {EXE_ROW(fn::planes::BSP_PlaneEngineSound_StepParams), "auto_sound", "PlaneEngineSound_StepParams", GAME_MEMBER(PlaneEngineSound_StepParams)},
};
extern "C" const x32::Fn k3a_007787C0 = GAME_MEMBER(VoiceMuteTable_ClearMuted); extern "C" void k3_007787C0(x32::Cpu& c) { k3a_007787C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DE490 = GAME_MEMBER(PlaneEngineSound_StepParams); extern "C" void k3_007DE490(x32::Cpu& c) { k3a_007DE490(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
