// xships712440e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships712440e_types.h"

namespace game::xships712440e {
constexpr u32 kText_damage = game::exe::var::text::damage;   // "damage"
constexpr u32 kText_eN = game::exe::var::text::eN_CFD7B8;   // "`eN"
constexpr u32 kText_eN_ = game::exe::vtable::Node;   // "`eN"
inline s32& g_E188DC = global<s32>(game::exe::var::shipUnit::controlledUnit);
namespace exe {
inline s32 SpatialIndex_DetachNode(Word self, Word a1) { return callVia<s32>(k3_0098A500, game::exe::fn::other::BSP_SpatialIndex_DetachNode, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline s32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004B3FC0, game::exe::fn::other::STL_UnsignedByteSequence_Compare_004b3fc0, 0, {a1, a2, a3}); }
inline s32 ControlledListener_Publish(Word self) { return callVia<s32>(k3_004BCA80, game::exe::fn::shipUnit::endControl, self); }
inline Object_14* STL_LegacySboString_ConstructSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_004CDBE0, game::exe::fn::other::STL_LegacySboString_ConstructSubstring_004cdbe0, self, {a1, a2, a3}); }
inline s32 STL_CheckedDwordVector_Append(Word self, Word a1) { return callVia<s32>(k3_00506DD0, game::exe::fn::other::STL_CheckedDwordVector_Append_00506dd0, self, {a1}); }
inline s32 UnitPartEntryPointers_ResizeCleared(Word self, Word a1) { return callVia<s32>(k3_00710420, game::exe::fn::other::BSP_UnitPartEntryPointers_ResizeCleared, self, {a1}); }
inline s32 UnitPartEntry_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_UnitPartEntry_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 PartNamedRecord_CopyLegacyName(Word self, Word a1) { return callVia<s32>(k3_00711C30, game::exe::fn::other::BSP_PartNamedRecord_CopyLegacyName, self, {a1}); }
inline s32 STL_PartGroupRows_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00713270, game::exe::fn::other::STL_PartGroupRows_Resize_00713270, self, {a1, a2, a3, a4, a5}); }
}
}
