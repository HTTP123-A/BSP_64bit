// xscript6b88e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6b88e0e_calls.h"
#include "../auto/plain_support.h"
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_6B8AD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = esi;
    esi = arg1;
    eax = esi;
    word8 = edi;
    edi = eax + 1;
    goto at6B8AE0;
at6B8AE0:
    setLow(edx, memory<u8>(eax));
    eax += 1;
    if (u8(edx) != 0) goto at6B8AE0;
    edx = arg4;
    wordC = edx;
    edx = arg3;
    word10 = edx;
    edx = arg2;
    word14 = edx;
    word18 = esi;
    eax -= edi;
    word1C = eax;
    word20 = esi;
    enter(c, entry - 0x20, game::exe::fn::models::BSP_LuaMachine_RunChunk, game::exe::fn::script::BSP_LuaMachine_RunString + 0x32);  // LuaMachine_RunChunk
    edi = word8;
    esi = word4;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaVariantVector_Resize), "auto_script", "LuaVariantVector_Resize", GAME_MEMBER(LuaVariantVector_Resize)},
    {EXE_ROW(fn::script::BSP_LuaVariantVectorHolder_Reset), "auto_script", "LuaVariantVectorHolder_Reset", GAME_MEMBER(LuaVariantVectorHolder_Reset)},
    {EXE_ROW(fn::script::BSP_LuaMachine_RunString), "auto_script", "LuaMachine_RunString", enter_6B8AD0},
};
extern "C" const x32::Fn k3a_006B88E0 = GAME_MEMBER(LuaVariantVector_Resize); extern "C" void k3_006B88E0(x32::Cpu& c) { k3a_006B88E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B89C0 = GAME_MEMBER(LuaVariantVectorHolder_Reset); extern "C" void k3_006B89C0(x32::Cpu& c) { k3a_006B89C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B8AD0 = enter_6B8AD0; extern "C" void k3_006B8AD0(x32::Cpu& c) { k3a_006B8AD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
