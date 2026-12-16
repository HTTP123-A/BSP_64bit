// xscript887560e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript887560e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript887560e {
namespace {
// 887560
MissionLuaDeferredCall* MissionLuaDeferredCall_CopyArguments(MissionLuaDeferredCall* self, Object_2* srcVector) {
    exe::LuaVariantVector_Resize(self, 0);
    exe::LuaVariantVector_Reserve(self, srcVector->field_4);
    const s32 value = 0;
    for (s32 i = 0; i < srcVector->field_4; ++i) exe::LuaVariantVector_PushBack(self, srcVector->field_0 + i * 20);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionLuaDeferredCall_CopyArguments), "auto_script", "MissionLuaDeferredCall_CopyArguments", GAME_MEMBER(MissionLuaDeferredCall_CopyArguments)},
};
extern "C" const x32::Fn k3a_00887560 = GAME_MEMBER(MissionLuaDeferredCall_CopyArguments); extern "C" void k3_00887560(x32::Cpu& c) { k3a_00887560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
