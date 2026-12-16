// xscene87fb90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene87fb90e_types.h"

namespace game::xscene87fb90e {
constexpr u32 kTable_Landscape = 0xCEA090;   // table of functions
constexpr u32 kTable_Landscape_ = 0xCEA078;   // table of functions
constexpr u32 kTable_Landscape__ = 0xCEA070;   // table of functions
constexpr u32 kTable_Landscape___ = 0xCEA06C;   // table of functions
constexpr u32 kTable_Landscape____ = 0xCEA050;   // table of functions
constexpr u32 kText_N = 0xCE8BA4;   // "@~N"
constexpr u32 kText_eN = 0xCEA05C;   // "`eN"
constexpr u32 kText_eN_ = 0xCE89E8;   // "`eN"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
namespace exe {
inline s32 SpatialIndex_DetachNode(Word self, Word a1) { return callVia<s32>(k3_0098A500, 0x98A500, self, {a1}); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 OceanWaveField_RemoveFloatingObject(Word self, Word edi_, Word a1) { return callWith<s32>(0xB9FE00, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 DYN_QueueBodyRelease_Provisional(Word self, Word a1) { return call<s32>(0xC34F70, self, {a1}); }
inline s32 AvoidZoneRegistry_ResetLayers(Word self) { return callVia<s32>(k3_00423AF0, 0x423AF0, self); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return call<SpatialIndex*>(0x42E630, self); }
inline AvoidZoneRegistry* AvoidZoneRegistry_GetSingleton(Word self) { return call<AvoidZoneRegistry*>(0x4C17D0, self); }
inline s32 PatchIndexList_Push(Word self, Word a1) { return call<s32>(0x880A60, self, {a1}); }
inline s32 LandscapePatch_EmitInteriorIndices(Word self, Word a1) { return callVia<s32>(k3_00880D10, 0x880D10, self, {a1}); }
inline s32 LandscapePatch_EmitCol0EdgeIndices(Word self, Word a1, Word a2) { return callVia<s32>(k3_00880E50, 0x880E50, self, {a1, a2}); }
inline s32 LandscapePatch_EmitRow0EdgeIndices(Word self, Word a1, Word a2) { return call<s32>(0x880FF0, self, {a1, a2}); }
inline s32 LandscapePatch_EmitCol32EdgeIndices(Word self, Word a1, Word a2) { return callVia<s32>(k3_00881180, 0x881180, self, {a1, a2}); }
inline s32 LandscapePatch_EmitRow32EdgeIndices(Word self, Word a1, Word a2) { return callVia<s32>(k3_00881350, 0x881350, self, {a1, a2}); }
inline s32 function_882620(Word self, Word a1, Word a2) { return call<s32>(0x882620, self, {a1, a2}); }
inline s32 Landscape_ReleaseTerrain(Word self) { return callVia<s32>(k3_008826F0, 0x8826F0, self); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(0x9287B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
