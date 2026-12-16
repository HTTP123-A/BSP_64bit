// xcamera_and_input428800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input428800e_types.h"

namespace game::xcamera_and_input428800e {
constexpr u32 kTable_CG = 0xCFD7D0;   // table of functions
constexpr u32 kTable_ResourceItem = 0xD632DC;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_Camera = 0xD633D4;   // "Camera"
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(0xE188A8);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(0xF8BBF4);
inline s32& g_1090288 = global<s32>(0x1090288);
inline Object_2& g_1090294 = global<Object_2>(0x1090294);
inline s32& g_10902A0 = global<s32>(0x10902A0);
namespace exe {
inline s32 InputBackend_RemoveActiveDevice_Provisional(Word self, Word a1) { return call<s32>(0xA90EE0, self, {a1}); }
inline s32 InputBackend_ActivateDeviceSlot_Provisional(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A91620, 0xA91620, self, {a1, a2}); }
inline s32 InputActions_RetargetMouseBindings_Provisional(Word self, Word a1) { return call<s32>(0xA92840, self, {a1}); }
inline Camera* CameraPool_AllocateStaticRawSlot() { return call<Camera*>(0xB71930, 0); }
inline s32 Camera_Construct(Word self, Word a1) { return call<s32>(0xB71A80, self, {a1}); }
inline s32 ResourceItem_DestroyReferenceBase(Word self) { return call<s32>(0xB86890, self); }
inline s32 ResourceItem_ConstructReferenceBase(Word self) { return call<s32>(0xB868B0, self); }
inline s32 ReadNativeCameraItem(Word self, Word a1) { return callVia<s32>(k3_00B8B0B0, 0xB8B0B0, self, {a1}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, 0xBD2FC0, self); }
inline s32 InputBackend_DeleteDeviceClass_Provisional(Word self, Word a1) { return call<s32>(0xBEBF30, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_427FE0(Word self) { return call<s32>(0x427FE0, self); }
inline s32 SceneEntity_StopBlastEffect(Word self) { return callVia<s32>(k3_00480BF0, 0x480BF0, self); }
inline s32 SceneEntity_ForwardBlastNotify(Word self, Word a1) { return callVia<s32>(k3_00480C20, 0x480C20, self, {a1}); }
inline s32 Soldier_StartAnimation(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4B0F80, self, {a1, a2, a3}); }
inline InputActions* InputManager_GetSingleton(Word self) { return call<InputActions*>(0x4BEC00, self); }
inline float Aabb_PointDistanceSquared(Word self, Word edx_, Word a1) { return callFloatRegisters(0x85BF90, self, edx_, {a1}); }
}
}
