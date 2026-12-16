// xscene4f0eb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4f0eb0e_types.h"

namespace game::xscene4f0eb0e {
constexpr u32 kTable_Landscape = 0xCEA090;   // table of functions
constexpr u32 kTable_Landscape_ = 0xCEA078;   // table of functions
constexpr u32 kTable_Landscape__ = 0xCEA070;   // table of functions
constexpr u32 kTable_Landscape___ = 0xCEA06C;   // table of functions
constexpr u32 kTable_Landscape____ = 0xCEA050;   // table of functions
constexpr u32 kTable_SpawnPoint = 0xCEA218;   // table of functions
constexpr u32 kTable_SpawnPoint_ = 0xCEA200;   // table of functions
constexpr u32 kTable_SpawnPoint__ = 0xCEA1F8;   // table of functions
constexpr u32 kTable_SpawnPoint___ = 0xCEA1F4;   // table of functions
constexpr u32 kTable_SpawnPoint____ = 0xCEA1EC;   // table of functions
constexpr u32 kTable_UnitPartCollisionShape = 0xCE89DC;   // table of functions
constexpr u32 kText_AffterEffects = 0xCEA404;   // "AffterEffects"
constexpr u32 kText_Cloud = 0xCE7524;   // "Cloud"
constexpr u32 kText_CompetitiveModeParty = 0xCEA460;   // "CompetitiveModeParty"
constexpr u32 kText_DummyAIEnabled = 0xCEA478;   // "DummyAIEnabled"
constexpr u32 kText_FileSystemLua = 0xCEA518;   // "FileSystemLua"
constexpr u32 kText_GameStageScript = 0xCEA500;   // "GameStageScript"
constexpr u32 kText_GroundCollision = 0xCEA3BC;   // "GroundCollision"
constexpr u32 kText_IdleCameraPos = 0xCEA420;   // "IdleCameraPos"
constexpr u32 kText_LocKitPaths = 0xCEA444;   // "LocKitPaths"
constexpr u32 kText_Map = 0xCEA3F8;   // "Map"
constexpr u32 kText_MaxPlayerNum = 0xCEA450;   // "MaxPlayerNum"
constexpr u32 kText_MultiPlay = 0xCEA438;   // "MultiPlay"
constexpr u32 kText_N = 0xCE8BA4;   // "@~N"
constexpr u32 kText_Sound = 0xCEA3FC;   // "Sound"
constexpr u32 kText_SpectatorEnabled = 0xCEA3A8;   // "SpectatorEnabled"
constexpr u32 kText_StageScript = 0xCEA4F4;   // "StageScript"
constexpr u32 kText_StageScriptCompetiton = 0xCEA4A4;   // "StageScriptCompetiton"
constexpr u32 kText_StageScriptDuel = 0xCEA4E4;   // "StageScriptDuel"
constexpr u32 kText_StageScriptEscort = 0xCEA4D0;   // "StageScriptEscort"
constexpr u32 kText_StageScriptIslandCapture = 0xCEA488;   // "StageScriptIslandCapture"
constexpr u32 kText_StageScriptSiege = 0xCEA4BC;   // "StageScriptSiege"
constexpr u32 kText_Title = 0xCEA510;   // "Title"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_eN = 0xCE89E8;   // "`eN"
constexpr u32 kText_eN_ = 0xCEA05C;   // "`eN"
constexpr u32 kText_g_Environment = 0xCEA3E8;   // "g_Environment"
constexpr u32 kText_g_Ocean = 0xCEA430;   // "g_Ocean"
constexpr u32 kText_g_PostProcess = 0xCEA3CC;   // "g_PostProcess"
constexpr u32 kText_g_Terrain = 0xCEA3DC;   // "g_Terrain"
constexpr u32 kText_g_Weather = 0xCEA414;   // "g_Weather"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Entity5C* operator_new(Word a1) { return call<Entity5C*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(0x48E9F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_5* FrameJobPool_GetSingleton(Word self) { return call<Object_5*>(0x4C1130, self); }
inline s32 SceneRecordHeader_Destruct(Word self) { return call<s32>(0x4C6520, self); }
inline s32 SceneEnvironmentBlock_ConstructDefault(Word self) { return call<s32>(0x4CB420, self); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE520, self, edx_, {a1, a2}); }
inline s32 Game_ApplyMapBounds(Word self, Word ebx_) { return callWith<s32>(0x4D5BD0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 CollisionNode_InitFields(Word self) { return callVia<s32>(k3_004E6480, 0x4E6480, self); }
inline s32 Map_ReadExtentPropertiesAndApply(Word self) { return call<s32>(0x4E6C00, self); }
inline s32 SceneRecord_LoadCloudAreas(Word self, Word edx_) { return callRegisters<s32>(0x4E7220, self, edx_); }
inline s32 function_4E79F0() { return call<s32>(0x4E79F0, 0); }
inline Object_17* function_4E7AE0() { return call<Object_17*>(0x4E7AE0, 0); }
inline Object_3* Entity5C_Construct(Word self, Word a1) { return call<Object_3*>(0x4E7F90, self, {a1}); }
inline s32 function_4E8150(Word self) { return call<s32>(0x4E8150, self); }
inline s32 SceneRecord_ReadPlayerSlot(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004E82F0, 0x4E82F0, self, edx_, {a1}); }
inline s32 SceneRecord_ApplyPostEffectProperties(Word self, Word edx_) { return callRegisters<s32>(0x4E8510, self, edx_); }
inline s32 SceneHeader_Assign(Word self, Word a1) { return call<s32>(0x4E8BF0, self, {a1}); }
inline s32 SceneRecord_ReadWaterProperties(Word self, Word edx_) { return callRegisters<s32>(0x4EB9B0, self, edx_); }
inline s32 SceneRecord_ReadWeatherFogAndCloudLights(Word self, Word edx_) { return callRegisters<s32>(0x4ECA30, self, edx_); }
inline s32 SceneRecord_ReadMusicAndAmbience(Word self, Word edx_) { return callRegistersVia<s32>(k3_004ED690, 0x4ED690, self, edx_); }
inline s32 SceneRecord_ReadSkyAndLights(Word self, Word edx_) { return callRegistersVia<s32>(k3_004EE450, 0x4EE450, self, edx_); }
inline s32 SceneRecord_ReadStaticShadowAndShaderTextures(Word self, Word edx_) { return callRegisters<s32>(0x4EE9E0, self, edx_); }
inline s32 function_4F02E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4F02E0, self, {a1, a2, a3, a4, a5}); }
inline s32 SceneUnit_DeferHierarchyToProperties(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x4F03C0, self, edx_, {a1}); }
inline Landscape* Landscape_Construct(Word self, Word a1) { return callVia<Landscape*>(k3_004F11C0, 0x4F11C0, self, {a1}); }
inline SpawnPoint* SpawnPoint_ConstructBody(Word self, Word a1) { return callVia<SpawnPoint*>(k3_004F1610, 0x4F1610, self, {a1}); }
inline s32 SceneHeader_AppendUnquotedNames(Word self, Word edx_) { return callRegistersVia<s32>(k3_004F1B60, 0x4F1B60, self, edx_); }
inline s32 IdleCamera_LoadShotPairs(Word self) { return call<s32>(0x551440, self); }
inline s32 EntityNetworkId_FromNameStub(Word a1, Word a2) { return callVia<s32>(k3_006AF3D0, 0x6AF3D0, 0, {a1, a2}); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return call<s32>(0x77E380, self); }
inline s32 UnitOwnerEntity_Construct(Word self, Word a1) { return call<s32>(0x77EED0, self, {a1}); }
inline SceneHeader* SceneProperty_GetStringValue(Word self) { return callVia<SceneHeader*>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 GameEntity_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00928630, 0x928630, self, {a1, a2}); }
inline s32 split_command_line(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0094EC70, 0x94EC70, self, edx_, {a1}); }
inline Object_11* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_11*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
