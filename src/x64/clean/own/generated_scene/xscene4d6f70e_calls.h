// xscene4d6f70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4d6f70e_types.h"

namespace game::xscene4d6f70e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = 0x415270;
constexpr u32 kFunction_NativeString_DestroyStorage = 0x41DD20;
constexpr u32 kFunction_SceneRecordPlayerSlot_Construct = 0x4C9800;
constexpr u32 kFunction_SceneRecordPlayerSlot_Destroy = 0x4C9820;
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_SceneRecord = 0xCE7950;   // table of functions
constexpr u32 kText_Command = 0xCE8A08;   // "Command"
constexpr u32 kText_CommandTarget = 0xCE89F8;   // "CommandTarget"
constexpr u32 kText__0gN = 0xCE89D4;   // "0gN"
constexpr u32 kText_sky_001 = 0xCE7AB0;   // "sky_001"
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(0xE18680);
inline float& g_E18AF4 = global<float>(0xE18AF4);
inline float& g_E18AF8 = global<float>(0xE18AF8);
inline float& g_E18AFC = global<float>(0xE18AFC);
inline float& g_E18B00 = global<float>(0xE18B00);
inline u8& g_E18B04 = global<u8>(0xE18B04);
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 SceneDatabase_QueueEntityCommand(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469610, self, {a1, a2, a3}); }
inline s32 LightingConfiguration_ConstructDefault(Word self) { return call<s32>(0x4B6800, self); }
inline s32 CloudLightColours_ConstructDefault(Word self) { return callVia<s32>(k3_004B6980, 0x4B6980, self); }
inline s32 SceneRecordList_DestroyAll(Word self) { return callVia<s32>(k3_004BF930, 0x4BF930, self); }
inline Object_10* RawTreeNode_Allocate18() { return call<Object_10*>(0x4C26B0, 0); }
inline s32 SceneRecordTextureLayer_ConstructDefaultA(Word self) { return callVia<s32>(k3_004C62A0, 0x4C62A0, self); }
inline s32 SceneRecordTextureLayer_ConstructDefaultB(Word self) { return call<s32>(0x4C63E0, self); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, 0x4C6890, self, {a1}); }
inline s32 SceneEnvironmentBlock_ConstructDefault(Word self) { return call<s32>(0x4CB420, self); }
inline s32 function_4CCB00(Word self) { return callVia<s32>(k3_004CCB00, 0x4CCB00, self); }
inline s32 StringAliasRecord_Destroy(Word self) { return callVia<s32>(k3_004D45A0, 0x4D45A0, self); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, 0x4D48A0, self, {a1}); }
inline StringAliasRecord* StringAliasRecord_CopyConstruct(Word self, Word a1) { return callVia<StringAliasRecord*>(k3_004D6F70, 0x4D6F70, self, {a1}); }
inline bool Game_BuildSceneRecord(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<bool>(0x4E1D70, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline Object_30* EnumNodePage_Construct64x14h(Word self, Word a1) { return call<Object_30*>(0x4E6370, self, {a1}); }
inline u8* SceneProperty_GetStringValue(Word self) { return callVia<u8*>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
