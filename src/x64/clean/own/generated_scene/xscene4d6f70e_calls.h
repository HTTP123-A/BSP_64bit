// xscene4d6f70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4d6f70e_types.h"

namespace game::xscene4d6f70e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty;
constexpr u32 kFunction_NativeString_DestroyStorage = game::exe::fn::other::BSP_NativeString_DestroyStorage;
constexpr u32 kFunction_SceneRecordPlayerSlot_Construct = game::exe::fn::other::BSP_SceneRecordPlayerSlot_Construct;
constexpr u32 kFunction_SceneRecordPlayerSlot_Destroy = game::exe::fn::other::BSP_SceneRecordPlayerSlot_Destroy;
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_SceneRecord = game::exe::var::rdata::rdata_CE7950;   // table of functions
constexpr u32 kText_Command = game::exe::var::text::Command;   // "Command"
constexpr u32 kText_CommandTarget = game::exe::var::text::CommandTarget;   // "CommandTarget"
constexpr u32 kText__0gN = game::exe::var::text::scenePropertyTable;   // "0gN"
constexpr u32 kText_sky_001 = game::exe::var::text::sky_001;   // "sky_001"
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(game::exe::var::mission::unitStock);
inline float& g_E18AF4 = global<float>(game::exe::var::data::data_E18AF4);
inline float& g_E18AF8 = global<float>(game::exe::var::data::data_E18AF8);
inline float& g_E18AFC = global<float>(game::exe::var::data::data_E18AFC);
inline float& g_E18B00 = global<float>(game::exe::var::data::data_E18B00);
inline u8& g_E18B04 = global<u8>(game::exe::var::data::data_E18B04);
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 SceneDatabase_QueueEntityCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00469610, game::exe::fn::other::BSP_SceneDatabase_QueueEntityCommand, self, {a1, a2, a3}); }
inline s32 LightingConfiguration_ConstructDefault(Word self) { return callVia<s32>(k3_004B6800, game::exe::fn::render::BSP_LightingConfiguration_ConstructDefault, self); }
inline s32 CloudLightColours_ConstructDefault(Word self) { return callVia<s32>(k3_004B6980, game::exe::fn::render::BSP_CloudLightColours_ConstructDefault, self); }
inline s32 SceneRecordList_DestroyAll(Word self) { return callVia<s32>(k3_004BF930, game::exe::fn::other::BSP_SceneRecordList_DestroyAll, self); }
inline Object_10* RawTreeNode_Allocate18() { return callVia<Object_10*>(k3_004C26B0, game::exe::fn::other::BSP_RawTreeNode_Allocate18_004c26b0, 0); }
inline s32 SceneRecordTextureLayer_ConstructDefaultA(Word self) { return callVia<s32>(k3_004C62A0, game::exe::fn::ocean::firstSettingsDust, self); }
inline s32 SceneRecordTextureLayer_ConstructDefaultB(Word self) { return callVia<s32>(k3_004C63E0, game::exe::fn::ocean::firstSettingsBeams, self); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, game::exe::fn::other::BSP_Game_SelectSceneRecord, self, {a1}); }
inline s32 SceneEnvironmentBlock_ConstructDefault(Word self) { return callVia<s32>(k3_004CB420, game::exe::fn::other::BSP_SceneEnvironmentBlock_ConstructDefault, self); }
inline s32 function_4CCB00(Word self) { return callVia<s32>(k3_004CCB00, game::exe::fn::scene::fn_4CCB00, self); }
inline s32 StringAliasRecord_Destroy(Word self) { return callVia<s32>(k3_004D45A0, game::exe::fn::other::BSP_StringAliasRecord_Destroy, self); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, game::exe::fn::other::BSP_PooledStringList_CopyConstruct, self, {a1}); }
inline StringAliasRecord* StringAliasRecord_CopyConstruct(Word self, Word a1) { return callVia<StringAliasRecord*>(k3_004D6F70, game::exe::fn::other::BSP_StringAliasRecord_CopyConstruct, self, {a1}); }
inline bool Game_BuildSceneRecord(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<bool>(game::exe::fn::other::BSP_Game_BuildSceneRecord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline Object_30* EnumNodePage_Construct64x14h(Word self, Word a1) { return callVia<Object_30*>(k3_004E6370, game::exe::fn::other::BSP_EnumNodePage_Construct64x14h, self, {a1}); }
inline u8* SceneProperty_GetStringValue(Word self) { return callVia<u8*>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
