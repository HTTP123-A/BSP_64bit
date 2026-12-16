// xcamera_and_input432750e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input432750e_types.h"

namespace game::xcamera_and_input432750e {
constexpr u32 kTable_CameraMover = 0xCE3B28;   // table of functions
constexpr u32 kTable_CameraMover_ = 0xCE3B0C;   // table of functions
constexpr u32 kTable_CameraMover__ = 0xCE3B04;   // table of functions
constexpr u32 kTable_CameraMover___ = 0xCE3AEC;   // table of functions
constexpr u32 kText_CameraLookat_01 = 0xCE4D94;   // "CameraLookat 01"
constexpr u32 kText_CameraPosition_01 = 0xCE4DA4;   // "CameraPosition 01"
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(0xE188A8);
inline u8& g_E19894 = global<u8>(0xE19894);
inline s32& g_E198C4 = global<s32>(0xE198C4);
namespace exe {
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB63F10, self, edx_, {a1, a2, a3, a4}); }
inline s32 Camera_SetFieldOfView(Word self, Word a1) { return call<s32>(0xB6FBB0, self, {a1}); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return call<s32>(0xB71490, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_8* GameSettings_GetSingleton(Word self) { return call<Object_8*>(0x424C40, self); }
inline s32 CameraMover_SetCameraNode(Word self, Word a1) { return callVia<s32>(k3_0042A920, 0x42A920, self, {a1}); }
inline s32 CameraMover_SetShake(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_0042C4C0, 0x42C4C0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 CameraMover_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042F650, 0x42F650, self, {a1}); }
inline Object_5* GlobalConfig_GetSingleton(Word self) { return call<Object_5*>(0x432650, self); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, 0x444BE0, self, {a1}); }
inline s32 WeatherConfig_ApplyCameraShake(Word self, Word ebx_, Word a1) { return callWith<s32>(0x445790, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline char* ShakeList_Evaluate(Word self, Word a1, Word a2) { return callVia<char*>(k3_004569E0, 0x4569E0, self, {a1, a2}); }
inline float CameraTrack_FovAt(Word self, Word a1) { return callFloat(0x45A5A0, self, {a1}); }
inline s32 Game_SubmitMainSceneRender() { return call<s32>(0x68A0D0, 0); }
inline s32 TickRegistration_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00875890, 0x875890, self, {a1, a2}); }
inline s32 SceneNode_Enable(Word self, Word a1) { return callVia<s32>(k3_00922F30, 0x922F30, self, {a1}); }
inline EntityPose* EntityRegistryFindByName(Word self, Word a1) { return callVia<EntityPose*>(k3_00925180, 0x925180, self, {a1}); }
inline s32 SceneNode_Construct(Word self) { return call<s32>(0x925CE0, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
