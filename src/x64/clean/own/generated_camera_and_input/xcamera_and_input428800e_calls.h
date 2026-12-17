// xcamera_and_input428800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input428800e_types.h"

namespace game::xcamera_and_input428800e {
constexpr u32 kTable_CG = game::exe::vtable::Parser;   // table of functions
constexpr u32 kTable_ResourceItem = game::exe::var::rdata::rdata_D632DC;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_Camera = game::exe::var::text::Camera;   // "Camera"
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(game::exe::var::theGame);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(game::exe::var::inputDevices);
inline s32& g_1090288 = global<s32>(game::exe::var::data::data_1090288);
inline Object_2& g_1090294 = global<Object_2>(game::exe::var::data::data_1090294);
inline s32& g_10902A0 = global<s32>(game::exe::var::data::data_10902A0);
namespace exe {
inline s32 InputBackend_RemoveActiveDevice_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A90EE0, game::exe::fn::camera::BSP_InputBackend_RemoveActiveDevice_Provisional, self, {a1}); }
inline s32 InputBackend_ActivateDeviceSlot_Provisional(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A91620, game::exe::fn::inputDevices::takeInUse, self, {a1, a2}); }
inline s32 InputActions_RetargetMouseBindings_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A92840, game::exe::fn::ai::BSP_InputActions_RetargetMouseBindings_Provision, self, {a1}); }
inline Camera* CameraPool_AllocateStaticRawSlot() { return callVia<Camera*>(k3_00B71930, game::exe::fn::render::takeCamera, 0); }
inline s32 Camera_Construct(Word self, Word a1) { return callVia<s32>(k3_00B71A80, game::exe::fn::render::startCamera, self, {a1}); }
inline s32 ResourceItem_DestroyReferenceBase(Word self) { return callVia<s32>(k3_00B86890, game::exe::fn::physics::endResource, self); }
inline s32 ResourceItem_ConstructReferenceBase(Word self) { return callVia<s32>(k3_00B868B0, game::exe::fn::physics::startResource, self); }
inline s32 ReadNativeCameraItem(Word self, Word a1) { return callVia<s32>(k3_00B8B0B0, game::exe::fn::camera::BSP_ReadNativeCameraItem_00b8b0b0, self, {a1}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, self); }
inline s32 InputBackend_DeleteDeviceClass_Provisional(Word self, Word a1) { return callVia<s32>(k3_00BEBF30, game::exe::fn::weapons::BSP_InputBackend_DeleteDeviceClass_Provisional, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_427FE0(Word self) { return callVia<s32>(k3_00427FE0, game::exe::fn::other::fn_427FE0, self); }
inline s32 SceneEntity_StopBlastEffect(Word self) { return callVia<s32>(k3_00480BF0, game::exe::fn::soldier::stops, self); }
inline s32 SceneEntity_ForwardBlastNotify(Word self, Word a1) { return callVia<s32>(k3_00480C20, game::exe::fn::soldier::tellGroup, self, {a1}); }
inline s32 Soldier_StartAnimation(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004B0F80, game::exe::fn::soldier::plays, self, {a1, a2, a3}); }
inline InputActions* InputManager_GetSingleton(Word self) { return callVia<InputActions*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline float Aabb_PointDistanceSquared(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_0085BF90, game::exe::fn::other::BSP_Aabb_PointDistanceSquared, self, edx_, {a1}); }
}
}
