// xscene87fb90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene87fb90e_types.h"

namespace game::xscene87fb90e {
constexpr u32 kTable_Landscape = game::exe::var::rdata::rdata_CEA090;   // table of functions
constexpr u32 kTable_Landscape_ = game::exe::var::rdata::rdata_CEA078;   // table of functions
constexpr u32 kTable_Landscape__ = game::exe::var::rdata::rdata_CEA070;   // table of functions
constexpr u32 kTable_Landscape___ = game::exe::var::rdata::rdata_CEA06C;   // table of functions
constexpr u32 kTable_Landscape____ = game::exe::var::rdata::rdata_CEA050;   // table of functions
constexpr u32 kText_N = game::exe::var::rdata::rdata_CE8BA4;   // "@~N"
constexpr u32 kText_eN = game::exe::var::text::eN_CEA05C;   // "`eN"
constexpr u32 kText_eN_ = game::exe::vtable::Node;   // "`eN"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
namespace exe {
inline s32 SpatialIndex_DetachNode(Word self, Word a1) { return callVia<s32>(k3_0098A500, game::exe::fn::other::BSP_SpatialIndex_DetachNode, self, {a1}); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 OceanWaveField_RemoveFloatingObject(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::ocean::BSP_OceanWaveField_RemoveFloatingObject, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 DYN_QueueBodyRelease_Provisional(Word self, Word a1) { return callVia<s32>(k3_00C34F70, game::exe::fn::ship::releaseBody, self, {a1}); }
inline s32 AvoidZoneRegistry_ResetLayers(Word self) { return callVia<s32>(k3_00423AF0, game::exe::fn::ai::BSP_AvoidZoneRegistry_ResetLayers, self); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline AvoidZoneRegistry* AvoidZoneRegistry_GetSingleton(Word self) { return callVia<AvoidZoneRegistry*>(k3_004C17D0, game::exe::fn::ai::BSP_AvoidZoneRegistry_GetSingleton, self); }
inline s32 PatchIndexList_Push(Word self, Word a1) { return callVia<s32>(k3_00880A60, game::exe::fn::other::BSP_PatchIndexList_Push, self, {a1}); }
inline s32 LandscapePatch_EmitInteriorIndices(Word self, Word a1) { return callVia<s32>(k3_00880D10, game::exe::fn::ocean::BSP_LandscapePatch_EmitInteriorIndices, self, {a1}); }
inline s32 LandscapePatch_EmitCol0EdgeIndices(Word self, Word a1, Word a2) { return callVia<s32>(k3_00880E50, game::exe::fn::ocean::BSP_LandscapePatch_EmitCol0EdgeIndices, self, {a1, a2}); }
inline s32 LandscapePatch_EmitRow0EdgeIndices(Word self, Word a1, Word a2) { return callVia<s32>(k3_00880FF0, game::exe::fn::ocean::BSP_LandscapePatch_EmitRow0EdgeIndices, self, {a1, a2}); }
inline s32 LandscapePatch_EmitCol32EdgeIndices(Word self, Word a1, Word a2) { return callVia<s32>(k3_00881180, game::exe::fn::ocean::BSP_LandscapePatch_EmitCol32EdgeIndices, self, {a1, a2}); }
inline s32 LandscapePatch_EmitRow32EdgeIndices(Word self, Word a1, Word a2) { return callVia<s32>(k3_00881350, game::exe::fn::ocean::BSP_LandscapePatch_EmitRow32EdgeIndices, self, {a1, a2}); }
inline s32 function_882620(Word self, Word a1, Word a2) { return callVia<s32>(k3_00882620, game::exe::fn::other::fn_882620, self, {a1, a2}); }
inline s32 Landscape_ReleaseTerrain(Word self) { return callVia<s32>(k3_008826F0, game::exe::fn::ocean::BSP_Landscape_ReleaseTerrain, self); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::units::endEntity, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
