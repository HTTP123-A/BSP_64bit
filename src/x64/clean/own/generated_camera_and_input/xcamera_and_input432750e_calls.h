// xcamera_and_input432750e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input432750e_types.h"

namespace game::xcamera_and_input432750e {
constexpr u32 kTable_CameraMover = game::exe::var::rdata::rdata_CE3B28;   // table of functions
constexpr u32 kTable_CameraMover_ = game::exe::var::rdata::rdata_CE3B0C;   // table of functions
constexpr u32 kTable_CameraMover__ = game::exe::var::rdata::rdata_CE3B04;   // table of functions
constexpr u32 kTable_CameraMover___ = game::exe::var::rdata::rdata_CE3AEC;   // table of functions
constexpr u32 kText_CameraLookat_01 = game::exe::var::text::CameraLookat_01;   // "CameraLookat 01"
constexpr u32 kText_CameraPosition_01 = game::exe::var::text::CameraPosition_01;   // "CameraPosition 01"
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(game::exe::var::theGame);
inline u8& g_E19894 = global<u8>(game::exe::var::data::locked);
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
namespace exe {
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B63F10, game::exe::fn::cameraInput::lookAt, self, edx_, {a1, a2, a3, a4}); }
inline s32 Camera_SetFieldOfView(Word self, Word a1) { return callVia<s32>(k3_00B6FBB0, game::exe::fn::camera::setValue1C4, self, {a1}); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return callVia<s32>(k3_00B71490, game::exe::fn::render::setView, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_8* GameSettings_GetSingleton(Word self) { return callVia<Object_8*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 CameraMover_SetCameraNode(Word self, Word a1) { return callVia<s32>(k3_0042A920, game::exe::fn::camera::BSP_CameraMover_SetCameraNode, self, {a1}); }
inline s32 CameraMover_SetShake(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_0042C4C0, game::exe::fn::camera::BSP_CameraMover_SetShake, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 CameraMover_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042F650, game::exe::fn::ai::BSP_CameraMover_SetTarget, self, {a1}); }
inline Object_5* GlobalConfig_GetSingleton(Word self) { return callVia<Object_5*>(k3_00432650, game::exe::fn::score::settings, self); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, self, {a1}); }
inline s32 WeatherConfig_ApplyCameraShake(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::camera::BSP_WeatherConfig_ApplyCameraShake, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline char* ShakeList_Evaluate(Word self, Word a1, Word a2) { return callVia<char*>(k3_004569E0, game::exe::fn::script::BSP_ShakeList_Evaluate, self, {a1, a2}); }
inline float CameraTrack_FovAt(Word self, Word a1) { return callFloatVia(k3_0045A5A0, game::exe::fn::camera::BSP_CameraTrack_FovAt, self, {a1}); }
inline s32 Game_SubmitMainSceneRender() { return callVia<s32>(k3_0068A0D0, game::exe::fn::render::BSP_Game_SubmitMainSceneRender, 0); }
inline s32 TickRegistration_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00875890, game::exe::fn::step::construct, self, {a1, a2}); }
inline s32 SceneNode_Enable(Word self, Word a1) { return callVia<s32>(k3_00922F30, game::exe::fn::planes::enableNode, self, {a1}); }
inline EntityPose* EntityRegistryFindByName(Word self, Word a1) { return callVia<EntityPose*>(k3_00925180, game::exe::fn::other::BSP_EntityRegistryFindByName, self, {a1}); }
inline s32 SceneNode_Construct(Word self) { return callVia<s32>(k3_00925CE0, game::exe::fn::other::BSP_SceneNode_Construct, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
