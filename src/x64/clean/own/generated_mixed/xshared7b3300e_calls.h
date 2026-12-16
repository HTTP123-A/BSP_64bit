// xshared7b3300e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared7b3300e_types.h"

namespace game::xshared7b3300e {
constexpr u32 kTable_BotCondition = 0xD05840;   // table of functions
constexpr u32 kTable_NetPath = 0xD054B4;   // table of functions
constexpr u32 kTable_NetPath_ = 0xD054AC;   // table of functions
constexpr u32 kTable_NetPath__ = 0xD054A8;   // table of functions
constexpr u32 kTable_NetPath___ = 0xD054A0;   // table of functions
constexpr u32 kTable_NetPath____ = 0xD0546C;   // table of functions
constexpr u32 kTable_PilotPlanElement = 0xD056E8;   // table of functions
constexpr u32 kText_P4 = 0xD054D0;   // "P4{"
constexpr u32 kText_x = 0xD053D8;   // " "{"
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Point3Array_SetAtDirty(Word self, Word a1, Word a2) { return callVia<s32>(k3_00480860, 0x480860, self, {a1, a2}); }
inline s32 function_480890(Word self, Word a1) { return callVia<s32>(k3_00480890, 0x480890, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return call<s32>(0x77E380, self); }
inline s32 PathOwner_SaveEntityAndPoints(Word self, Word a1) { return callVia<s32>(k3_007B0BA0, 0x7B0BA0, self, {a1}); }
inline s32 Point3PtrArray_Destruct(Word self) { return callVia<s32>(k3_007B1A80, 0x7B1A80, self); }
inline s32 Point3PtrArray_EraseAt(Word self, Word a1) { return callVia<s32>(k3_007B1B40, 0x7B1B40, self, {a1}); }
inline s32 Point3PtrArray_InsertAt(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B2850, 0x7B2850, self, {a1, a2}); }
inline s32 function_7B3190(Word self, Word a1) { return call<s32>(0x7B3190, self, {a1}); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
