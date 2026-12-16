// xscene951450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene951450e_types.h"

namespace game::xscene951450e {
constexpr u32 kTable_EntityIdTable = 0xD19B88;   // table of functions
constexpr u32 kTable_VehicleClass = 0xD1A538;   // table of functions
constexpr u32 kTable_VehicleClass_ = 0xD1A534;   // table of functions
constexpr u32 kText_item = 0xD19B80;   // "item"
constexpr u32 kText_traffic = 0xCE5890;   // "traffic"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
namespace exe {
inline Object_8* operator_new(Word a1) { return call<Object_8*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline s32 TrafficManager_BuildRuntime(Word self) { return callVia<s32>(k3_004A5620, 0x4A5620, self); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, 0x5471B0, self, {a1}); }
inline s32 VehicleClass_ConstructLandFort(Word self) { return callVia<s32>(k3_00749180, 0x749180, self); }
inline s32 STL_StringArrayPair_Destruct(Word self, Word ebx_) { return callWith<s32>(0x79D220, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 GunPlatform_ActivateDeviceClassesAndPruneArcs(Word self) { return call<s32>(0x7F6E50, self); }
inline s32 DamageableClass_ActivateModelResource(Word self, Word a1) { return call<s32>(0x879AA0, self, {a1}); }
inline s32 SceneTokenizer_ConsumeToken(Word self) { return callVia<s32>(k3_008D8960, 0x8D8960, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return call<CString*>(0x8D8A70, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return call<bool>(0x8D9930, self, {a1}); }
inline s32 TrafficRecordVector_Clear(Word self) { return call<s32>(0x951160, self); }
inline s32 SceneFile_ReadTrafficItem(Word self, Word ebx_, Word a1) { return callWith<s32>(0x9512F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 EntityIdTable_Reset(Word self) { return callVia<s32>(k3_00951560, 0x951560, self); }
inline s32 function_95B860(Word self, Word a1) { return callVia<s32>(k3_0095B860, 0x95B860, self, {a1}); }
}
}
