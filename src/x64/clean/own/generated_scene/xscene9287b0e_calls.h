// xscene9287b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene9287b0e_types.h"

namespace game::xscene9287b0e {
constexpr u32 kTable_GameEntity = game::exe::var::rdata::rdata_D192E0;   // table of functions
constexpr u32 kTable_GameEntity_ = game::exe::var::rdata::rdata_D192C8;   // table of functions
constexpr u32 kTable_GameEntity__ = game::exe::var::rdata::rdata_D192C0;   // table of functions
constexpr u32 kTable_GameEntity___ = game::exe::var::rdata::rdata_D192BC;   // table of functions
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kTable_Simple3dScene = game::exe::vtable::Simple3dScene;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_MapLights = game::exe::var::text::MapLights;   // "MapLights"
constexpr u32 kText_SceneHandlerCamera = game::exe::var::text::SceneHandlerCamera;   // "SceneHandlerCamera"
constexpr u32 kText_Simple3dSceneHandler = game::exe::var::text::Simple3dSceneHandler;   // "Simple3dSceneHandler"
constexpr u32 kText_TestDirectionalLight = game::exe::var::text::TestDirectionalLight;   // "TestDirectionalLight"
constexpr u32 kText_gameEntity = game::exe::var::text::gameEntity;   // "_gameEntity"
constexpr u32 kText_roleAvailable = game::exe::var::text::roleAvailable;   // "roleAvailable"
constexpr u32 kText_thinkFunction = game::exe::var::text::thinkFunction;   // "thinkFunction"
constexpr u32 kText_timing = game::exe::var::text::timing;   // "timing"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline float* const table_E0CF40 = &global<float>(game::exe::var::data::data_E0CF40);
inline Ref<Object_19>& g_E188A8 = global<Ref<Object_19>>(game::exe::var::theGame);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 SpatialIndex_DetachNode(Word self, Word a1) { return callVia<s32>(k3_0098A500, game::exe::fn::other::BSP_SpatialIndex_DetachNode, self, {a1}); }
inline Object_31* Viewport_Construct(Word self) { return callVia<Object_31*>(k3_00B1F850, game::exe::fn::render::startViewport, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return callVia<s32>(k3_00B6FDF0, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, game::exe::fn::render::clearColour, self, {a1}); }
inline Camera* CameraPool_AllocateStaticRawSlot() { return callVia<Camera*>(k3_00B71930, game::exe::fn::render::takeCamera, 0); }
inline Scene* Camera_SetSystemFogOwner(Word self, Word a1) { return callVia<Scene*>(k3_00B71940, game::exe::fn::render::BSP_Camera_SetSystemFogOwner, self, {a1}); }
inline s32 Camera_SetViewport(Word self, Word a1) { return callVia<s32>(k3_00B71990, game::exe::fn::render::setViewport, self, {a1}); }
inline Node* Camera_Construct(Word self, Word a1) { return callVia<Node*>(k3_00B71A80, game::exe::fn::render::startCamera, self, {a1}); }
inline s32 NativeScene_Release(Word self) { return callVia<s32>(k3_00B72250, game::exe::fn::nativeScene::release, self); }
inline s32 Scene_SetSceneResource(Word self, Word a1) { return callVia<s32>(k3_00B723F0, game::exe::fn::files::BSP_Scene_SetSceneResource, self, {a1}); }
inline Scene* NativeScene_Construct(Word self, Word a1) { return callVia<Scene*>(k3_00B724E0, game::exe::fn::other::BSP_NativeScene_Construct, self, {a1}); }
inline s32 DirectionalLightPool_AllocateStaticSlot() { return callVia<s32>(k3_00B7BD40, game::exe::fn::render::BSP_DirectionalLightPool_AllocateStaticSlot, 0); }
inline Lighting* AmbientLight_Construct(Word self) { return callVia<Lighting*>(k3_00B7C290, game::exe::fn::render::BSP_AmbientLight_Construct, self); }
inline Node* DirectionalLight_Construct(Word self, Word a1) { return callVia<Node*>(k3_00B7C6B0, game::exe::fn::render::BSP_DirectionalLight_Construct, self, {a1}); }
inline s32 SceneResource_SetAmbientLight(Word self, Word a1) { return callVia<s32>(k3_00B825D0, game::exe::fn::render::BSP_SceneResource_SetAmbientLight, self, {a1}); }
inline SceneResource* SceneResource_Construct(Word self, Word a1) { return callVia<SceneResource*>(k3_00B83C50, game::exe::fn::files::BSP_SceneResource_Construct, self, {a1}); }
inline s32 SystemFogOwner_SetScalar68(Word self, Word a1) { return callVia<s32>(k3_00B84D00, game::exe::fn::ocean::fog68, self, {a1}); }
inline s32 SystemFogOwner_SetScalar78(Word self, Word a1) { return callVia<s32>(k3_00B84D40, game::exe::fn::ocean::fog78, self, {a1}); }
inline SystemFogOwner* SystemFogOwner_Construct(Word self) { return callVia<SystemFogOwner*>(k3_00B84E50, game::exe::fn::ocean::startFog, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BD5EB0, game::exe::fn::script::BSP_LuaReader_HasKey, self, {a1, a2}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00BD68D0, game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 Dyn_Transform_Expand3x4To4x4(Word self, Word a1) { return callVia<s32>(k3_00C33650, game::exe::fn::other::Dyn_Transform_Expand3x4To4x4, self, {a1}); }
inline s32 function_C336C0(Word self, Word a1) { return callVia<s32>(k3_00C336C0, game::exe::fn::planes::makePhysicsPose, self, {a1}); }
inline s32 DYN_QueueBodyRelease_Provisional(Word self, Word a1) { return callVia<s32>(k3_00C34F70, game::exe::fn::ship::releaseBody, self, {a1}); }
inline Dyn* function_C43EA0(Word self, Word a1, Word a2) { return callVia<Dyn*>(k3_00C43EA0, game::exe::fn::shared::fn_C43EA0, self, {a1, a2}); }
inline s32 function_C56CF0(Word self, Word a1) { return callVia<s32>(k3_00C56CF0, game::exe::fn::planes::setPhysicsPose, self, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00419510, game::exe::fn::other::BSP_Vector3f_Normalize, self, edx_); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline s32 UnitList_EraseNode(Word self, Word a1) { return callVia<s32>(k3_004837D0, game::exe::fn::list::erase, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return callVia<s32>(k3_00484540, game::exe::fn::list::append, self, {a1}); }
inline s32 Lighting_ApplyConfiguration(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004BACD0, game::exe::fn::render::BSP_Lighting_ApplyConfiguration, self, edx_, {a1}); }
inline s32 Entity_SetWorldPoseMatrix(Word self, Word a1) { return callVia<s32>(k3_00741E90, game::exe::fn::entity::setWorldPoseMatrix, self, {a1}); }
inline s32 Entity_SetThinkScriptName(Word self, Word a1) { return callVia<s32>(k3_0088A330, game::exe::fn::entity::setThinkScriptName, self, {a1}); }
inline s32 function_923860() { return callVia<s32>(k3_00923860, game::exe::fn::scene::fn_923860, 0); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline s32 Entity_DestructBase(Word self) { return callVia<s32>(k3_00925780, game::exe::fn::ship::destructProp, self); }
inline s32 SceneNode_AttachToParents(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009258F0, game::exe::fn::other::BSP_SceneNode_AttachToParents, self, {a1, a2, a3}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline s32 SEntity_MirrorIdentityToThisTable(Word self) { return callVia<s32>(k3_00928100, game::exe::fn::other::SEntity_MirrorIdentityToThisTable, self); }
inline s32 MissionEntity_RegisterLuaScript(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::missionEntity::registerLuaScript, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 EntityDetachAndKill(Word self) { return callVia<s32>(k3_00929D70, game::exe::fn::other::BSP_EntityDetachAndKill, self); }
inline s32 EntityIdTable_Release(Word self, Word a1) { return callVia<s32>(k3_009516D0, game::exe::fn::other::BSP_EntityIdTable_Release, self, {a1}); }
}
}
