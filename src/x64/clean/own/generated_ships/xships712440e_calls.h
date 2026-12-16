// xships712440e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships712440e_types.h"

namespace game::xships712440e {
constexpr u32 kText_damage = 0xCFD7C8;   // "damage"
constexpr u32 kText_eN = 0xCFD7B8;   // "`eN"
constexpr u32 kText_eN_ = 0xCE89E8;   // "`eN"
inline s32& g_E188DC = global<s32>(0xE188DC);
namespace exe {
inline s32 SpatialIndex_DetachNode(Word self, Word a1) { return callVia<s32>(k3_0098A500, 0x98A500, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return call<SpatialIndex*>(0x42E630, self); }
inline s32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return call<s32>(0x4B3FC0, 0, {a1, a2, a3}); }
inline s32 ControlledListener_Publish(Word self) { return callVia<s32>(k3_004BCA80, 0x4BCA80, self); }
inline Object_14* STL_LegacySboString_ConstructSubstring(Word self, Word a1, Word a2, Word a3) { return call<Object_14*>(0x4CDBE0, self, {a1, a2, a3}); }
inline s32 STL_CheckedDwordVector_Append(Word self, Word a1) { return call<s32>(0x506DD0, self, {a1}); }
inline s32 UnitPartEntryPointers_ResizeCleared(Word self, Word a1) { return call<s32>(0x710420, self, {a1}); }
inline s32 UnitPartEntry_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7112E0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 PartNamedRecord_CopyLegacyName(Word self, Word a1) { return callVia<s32>(k3_00711C30, 0x711C30, self, {a1}); }
inline s32 STL_PartGroupRows_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x713270, self, {a1, a2, a3, a4, a5}); }
}
}
