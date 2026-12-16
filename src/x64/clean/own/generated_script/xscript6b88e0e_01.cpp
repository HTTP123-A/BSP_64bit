// xscript6b88e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6b88e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6b88e0e {
namespace {
// 6B88E0
void LuaVariantVector_Resize(LuaVariantVector* self, s32 size) {
    if (size > self->capacity) exe::LuaVariantVector_Reserve(self, size);
    for (s32 i = self->size; i < size; ++i) {
        MissionLuaVariant* missionLuaVariant = pointer<MissionLuaVariant>(self->data + i * 20);
        if (missionLuaVariant) exe::MissionLuaVariant_InitializeRaw20(missionLuaVariant);
    }
    while (size < self->size) {
        --self->size;
        callVirtual(pointer<void>(self->data + self->size * 20), 0, {0});
    }
    self->size = size;
}

// 6B89C0
void LuaVariantVectorHolder_Reset(LuaVariantVectorHolder* self, s32 arg1) {
    if (self->field_4 == 0) {
        self->field_4 = arg1;
        return;
    }
    exe::LuaVariantVector_Resize(&self->field_8, 0);
    self->field_4 = 0;
    self->field_4 = arg1;
}

// 6B8AD0
s32 LuaMachine_RunString(LuaMachine* self, u8* to, s32 arg2, s32 arg3, s32 arg4) {
    const s32 value = addressOf(to + 1);
    auto* p = to;
    for (;;) {
        auto* p2 = p + 1;
        if (*p == 0) return exe::LuaMachine_RunChunk(self, to, s32(addressOf(p2)) - value, to, arg2, arg3, arg4);
        p = p2;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaVariantVector_Resize), "auto_script", "LuaVariantVector_Resize", GAME_MEMBER(LuaVariantVector_Resize)},
    {EXE_ROW(fn::script::BSP_LuaVariantVectorHolder_Reset), "auto_script", "LuaVariantVectorHolder_Reset", GAME_MEMBER(LuaVariantVectorHolder_Reset)},
    {EXE_ROW(fn::script::BSP_LuaMachine_RunString), "auto_script", "LuaMachine_RunString", GAME_MEMBER(LuaMachine_RunString)},
};
extern "C" const x32::Fn k3a_006B88E0 = GAME_MEMBER(LuaVariantVector_Resize); extern "C" void k3_006B88E0(x32::Cpu& c) { k3a_006B88E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B89C0 = GAME_MEMBER(LuaVariantVectorHolder_Reset); extern "C" void k3_006B89C0(x32::Cpu& c) { k3a_006B89C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B8AD0 = GAME_MEMBER(LuaMachine_RunString); extern "C" void k3_006B8AD0(x32::Cpu& c) { k3a_006B8AD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
