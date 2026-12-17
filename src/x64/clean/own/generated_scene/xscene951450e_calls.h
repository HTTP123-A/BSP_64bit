// xscene951450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene951450e_types.h"

namespace game::xscene951450e {
constexpr u32 kTable_EntityIdTable = game::exe::var::rdata::rdata_D19B88;   // table of functions
constexpr u32 kTable_VehicleClass = game::exe::var::rdata::rdata_D1A538;   // table of functions
constexpr u32 kTable_VehicleClass_ = game::exe::var::rdata::rdata_D1A534;   // table of functions
constexpr u32 kText_item = game::exe::var::text::item;   // "item"
constexpr u32 kText_traffic = game::exe::var::planes::nameTraffic;   // "traffic"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
namespace exe {
inline Object_8* operator_new(Word a1) { return call<Object_8*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline s32 TrafficManager_BuildRuntime(Word self) { return callVia<s32>(k3_004A5620, game::exe::fn::other::BSP_TrafficManager_BuildRuntime, self); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, game::exe::fn::mountArray::resize, self, {a1}); }
inline s32 VehicleClass_ConstructLandFort(Word self) { return callVia<s32>(k3_00749180, game::exe::fn::other::BSP_VehicleClass_ConstructLandFort, self); }
inline s32 STL_StringArrayPair_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::STL_StringArrayPair_Destruct_0079d220, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 GunPlatform_ActivateDeviceClassesAndPruneArcs(Word self) { return callVia<s32>(k3_007F6E50, game::exe::fn::weapons::BSP_GunPlatform_ActivateDeviceClassesAndPruneArc, self); }
inline s32 DamageableClass_ActivateModelResource(Word self, Word a1) { return callVia<s32>(k3_00879AA0, game::exe::fn::models::BSP_DamageableClass_ActivateModelResource, self, {a1}); }
inline s32 SceneTokenizer_ConsumeToken(Word self) { return callVia<s32>(k3_008D8960, game::exe::fn::other::BSP_SceneTokenizer_ConsumeToken, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return callVia<CString*>(k3_008D8A70, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return callVia<bool>(k3_008D9930, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, self, {a1}); }
inline s32 TrafficRecordVector_Clear(Word self) { return callVia<s32>(k3_00951160, game::exe::fn::other::BSP_TrafficRecordVector_Clear, self); }
inline s32 SceneFile_ReadTrafficItem(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::files::BSP_SceneFile_ReadTrafficItem, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 EntityIdTable_Reset(Word self) { return callVia<s32>(k3_00951560, game::exe::fn::other::BSP_EntityIdTable_Reset, self); }
inline s32 function_95B860(Word self, Word a1) { return callVia<s32>(k3_0095B860, game::exe::fn::scene::fn_95B860, self, {a1}); }
}
}
