// xscene4f0eb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4f0eb0e_types.h"

namespace game::xscene4f0eb0e {
constexpr u32 kTable_Landscape = game::exe::var::rdata::rdata_CEA090;   // table of functions
constexpr u32 kTable_Landscape_ = game::exe::var::rdata::rdata_CEA078;   // table of functions
constexpr u32 kTable_Landscape__ = game::exe::var::rdata::rdata_CEA070;   // table of functions
constexpr u32 kTable_Landscape___ = game::exe::var::rdata::rdata_CEA06C;   // table of functions
constexpr u32 kTable_Landscape____ = game::exe::var::rdata::rdata_CEA050;   // table of functions
constexpr u32 kTable_SpawnPoint = game::exe::var::rdata::rdata_CEA218;   // table of functions
constexpr u32 kTable_SpawnPoint_ = game::exe::var::rdata::rdata_CEA200;   // table of functions
constexpr u32 kTable_SpawnPoint__ = game::exe::var::rdata::rdata_CEA1F8;   // table of functions
constexpr u32 kTable_SpawnPoint___ = game::exe::var::rdata::rdata_CEA1F4;   // table of functions
constexpr u32 kTable_SpawnPoint____ = game::exe::var::rdata::rdata_CEA1EC;   // table of functions
constexpr u32 kTable_UnitPartCollisionShape = game::exe::var::rdata::rdata_CE89DC;   // table of functions
constexpr u32 kText_AffterEffects = game::exe::var::text::AffterEffects;   // "AffterEffects"
constexpr u32 kText_Cloud = game::exe::var::text::Cloud;   // "Cloud"
constexpr u32 kText_CompetitiveModeParty = game::exe::var::text::CompetitiveModeParty;   // "CompetitiveModeParty"
constexpr u32 kText_DummyAIEnabled = game::exe::var::text::DummyAIEnabled;   // "DummyAIEnabled"
constexpr u32 kText_FileSystemLua = game::exe::var::text::FileSystemLua;   // "FileSystemLua"
constexpr u32 kText_GameStageScript = game::exe::var::text::GameStageScript;   // "GameStageScript"
constexpr u32 kText_GroundCollision = game::exe::var::text::GroundCollision;   // "GroundCollision"
constexpr u32 kText_IdleCameraPos = game::exe::var::text::IdleCameraPos;   // "IdleCameraPos"
constexpr u32 kText_LocKitPaths = game::exe::var::text::LocKitPaths;   // "LocKitPaths"
constexpr u32 kText_Map = game::exe::var::text::Map_CEA3F8;   // "Map"
constexpr u32 kText_MaxPlayerNum = game::exe::var::text::MaxPlayerNum;   // "MaxPlayerNum"
constexpr u32 kText_MultiPlay = game::exe::var::text::MultiPlay;   // "MultiPlay"
constexpr u32 kText_N = game::exe::var::rdata::rdata_CE8BA4;   // "@~N"
constexpr u32 kText_Sound = game::exe::var::text::Sound;   // "Sound"
constexpr u32 kText_SpectatorEnabled = game::exe::var::text::SpectatorEnabled;   // "SpectatorEnabled"
constexpr u32 kText_StageScript = game::exe::var::text::StageScript;   // "StageScript"
constexpr u32 kText_StageScriptCompetiton = game::exe::var::text::StageScriptCompetiton;   // "StageScriptCompetiton"
constexpr u32 kText_StageScriptDuel = game::exe::var::text::StageScriptDuel;   // "StageScriptDuel"
constexpr u32 kText_StageScriptEscort = game::exe::var::text::StageScriptEscort;   // "StageScriptEscort"
constexpr u32 kText_StageScriptIslandCapture = game::exe::var::text::StageScriptIslandCapture;   // "StageScriptIslandCapture"
constexpr u32 kText_StageScriptSiege = game::exe::var::text::StageScriptSiege;   // "StageScriptSiege"
constexpr u32 kText_Title = game::exe::var::text::Title;   // "Title"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_eN = game::exe::vtable::Node;   // "`eN"
constexpr u32 kText_eN_ = game::exe::var::text::eN_CEA05C;   // "`eN"
constexpr u32 kText_g_Environment = game::exe::var::text::g_Environment;   // "g_Environment"
constexpr u32 kText_g_Ocean = game::exe::var::text::g_Ocean;   // "g_Ocean"
constexpr u32 kText_g_PostProcess = game::exe::var::text::g_PostProcess;   // "g_PostProcess"
constexpr u32 kText_g_Terrain = game::exe::var::text::g_Terrain;   // "g_Terrain"
constexpr u32 kText_g_Weather = game::exe::var::text::g_Weather;   // "g_Weather"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Entity5C* operator_new(Word a1) { return call<Entity5C*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_ScenePropertyBag_Contains, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_5* FrameJobPool_GetSingleton(Word self) { return callVia<Object_5*>(k3_004C1130, game::exe::fn::app::BSP_FrameJobPool_GetSingleton, self); }
inline s32 SceneRecordHeader_Destruct(Word self) { return callVia<s32>(k3_004C6520, game::exe::fn::other::BSP_SceneRecordHeader_Destruct, self); }
inline s32 SceneEnvironmentBlock_ConstructDefault(Word self) { return callVia<s32>(k3_004CB420, game::exe::fn::other::BSP_SceneEnvironmentBlock_ConstructDefault, self); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline s32 Game_ApplyMapBounds(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_Game_ApplyMapBounds, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 CollisionNode_InitFields(Word self) { return callVia<s32>(k3_004E6480, game::exe::fn::app::BSP_CollisionNode_InitFields, self); }
inline s32 Map_ReadExtentPropertiesAndApply(Word self) { return callVia<s32>(k3_004E6C00, game::exe::fn::other::BSP_Map_ReadExtentPropertiesAndApply, self); }
inline s32 SceneRecord_LoadCloudAreas(Word self, Word edx_) { return callRegistersVia<s32>(k3_004E7220, game::exe::fn::ocean::BSP_SceneRecord_LoadCloudAreas, self, edx_); }
inline s32 function_4E79F0() { return callVia<s32>(k3_004E79F0, game::exe::fn::other::fn_4E79F0, 0); }
inline Object_17* function_4E7AE0() { return callVia<Object_17*>(k3_004E7AE0, game::exe::fn::other::fn_4E7AE0, 0); }
inline Object_3* Entity5C_Construct(Word self, Word a1) { return callVia<Object_3*>(k3_004E7F90, game::exe::fn::other::BSP_Entity5C_Construct, self, {a1}); }
inline s32 function_4E8150(Word self) { return callVia<s32>(k3_004E8150, game::exe::fn::other::fn_4E8150, self); }
inline s32 SceneRecord_ReadPlayerSlot(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004E82F0, game::exe::fn::other::BSP_SceneRecord_ReadPlayerSlot, self, edx_, {a1}); }
inline s32 SceneRecord_ApplyPostEffectProperties(Word self, Word edx_) { return callRegistersVia<s32>(k3_004E8510, game::exe::fn::other::BSP_SceneRecord_ApplyPostEffectProperties, self, edx_); }
inline s32 SceneHeader_Assign(Word self, Word a1) { return callVia<s32>(k3_004E8BF0, game::exe::fn::other::BSP_SceneHeader_Assign, self, {a1}); }
inline s32 SceneRecord_ReadWaterProperties(Word self, Word edx_) { return callRegistersVia<s32>(k3_004EB9B0, game::exe::fn::ocean::BSP_SceneRecord_ReadWaterProperties, self, edx_); }
inline s32 SceneRecord_ReadWeatherFogAndCloudLights(Word self, Word edx_) { return callRegistersVia<s32>(k3_004ECA30, game::exe::fn::render::BSP_SceneRecord_ReadWeatherFogAndCloudLights, self, edx_); }
inline s32 SceneRecord_ReadMusicAndAmbience(Word self, Word edx_) { return callRegistersVia<s32>(k3_004ED690, game::exe::fn::sound::BSP_SceneRecord_ReadMusicAndAmbience, self, edx_); }
inline s32 SceneRecord_ReadSkyAndLights(Word self, Word edx_) { return callRegistersVia<s32>(k3_004EE450, game::exe::fn::render::BSP_SceneRecord_ReadSkyAndLights, self, edx_); }
inline s32 SceneRecord_ReadStaticShadowAndShaderTextures(Word self, Word edx_) { return callRegistersVia<s32>(k3_004EE9E0, game::exe::fn::render::BSP_SceneRecord_ReadStaticShadowAndShaderTexture, self, edx_); }
inline s32 function_4F02E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004F02E0, game::exe::fn::other::fn_4F02E0, self, {a1, a2, a3, a4, a5}); }
inline s32 SceneUnit_DeferHierarchyToProperties(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004F03C0, game::exe::fn::models::BSP_SceneUnit_DeferHierarchyToProperties, self, edx_, {a1}); }
inline Landscape* Landscape_Construct(Word self, Word a1) { return callVia<Landscape*>(k3_004F11C0, game::exe::fn::ocean::BSP_Landscape_Construct, self, {a1}); }
inline SpawnPoint* SpawnPoint_ConstructBody(Word self, Word a1) { return callVia<SpawnPoint*>(k3_004F1610, game::exe::fn::other::BSP_SpawnPoint_ConstructBody, self, {a1}); }
inline s32 SceneHeader_AppendUnquotedNames(Word self, Word edx_) { return callRegistersVia<s32>(k3_004F1B60, game::exe::fn::other::BSP_SceneHeader_AppendUnquotedNames, self, edx_); }
inline s32 IdleCamera_LoadShotPairs(Word self) { return callVia<s32>(k3_00551440, game::exe::fn::camera::BSP_IdleCamera_LoadShotPairs, self); }
inline s32 EntityNetworkId_FromNameStub(Word a1, Word a2) { return callVia<s32>(k3_006AF3D0, game::exe::fn::units::numberForName, 0, {a1, a2}); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return callVia<s32>(k3_0077E380, game::exe::fn::other::BSP_UnitOwnerEntity_Destruct, self); }
inline s32 UnitOwnerEntity_Construct(Word self, Word a1) { return callVia<s32>(k3_0077EED0, game::exe::fn::ordnance::construct, self, {a1}); }
inline SceneHeader* SceneProperty_GetStringValue(Word self) { return callVia<SceneHeader*>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 GameEntity_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00928630, game::exe::fn::units::constructEntity, self, {a1, a2}); }
inline s32 split_command_line(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0094EC70, game::exe::fn::other::split_command_line_0094ec70, self, edx_, {a1}); }
inline Object_11* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_11*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
