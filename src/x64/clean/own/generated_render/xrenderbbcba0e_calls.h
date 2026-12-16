// xrenderbbcba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderbbcba0e_types.h"

namespace game::xrenderbbcba0e {
constexpr u32 kFunction_439750 = 0x439750;
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_Profiler = 0xD6867C;   // table of functions
constexpr u32 kTable_SkyBox = 0xD64618;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_A_tga = 0xD6469C;   // "_A.tga"
constexpr u32 kText_B_tga = 0xD646A4;   // "_B.tga"
constexpr u32 kText_C_tga = 0xCEF0B0;   // "_C.tga"
constexpr u32 kText_cLuminance = 0xD64660;   // "cLuminance"
constexpr u32 kText_cOffset0 = 0xD64654;   // "cOffset0"
constexpr u32 kText_cOffset1 = 0xD64648;   // "cOffset1"
constexpr u32 kText_cOffset2 = 0xD6463C;   // "cOffset2"
constexpr u32 kText_cOffset3 = 0xD64630;   // "cOffset3"
constexpr u32 kText_cTextureSize = 0xD64620;   // "cTextureSize"
constexpr u32 kText_sky_skybox_mmod = 0xD646AC;   // "sky\skybox.mmod"
constexpr u32 kText_skyboxdummy_a = 0xD6468C;   // "skyboxdummy_a"
constexpr u32 kText_skyboxdummy_b = 0xD6467C;   // "skyboxdummy_b"
constexpr u32 kText_skyboxdummy_c = 0xD6466C;   // "skyboxdummy_c"
inline s32& g_0 = global<s32>(0x0);
inline s32& g_E15118 = global<s32>(0xE15118);
inline Ref<Object_18>& g_F8D394 = global<Ref<Object_18>>(0xF8D394);
inline s32& g_109DB50 = global<s32>(0x109DB50);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 LogicalTextureBase_GetNameAddress(Word self) { return call<s32>(0xB33E40, self); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<s32>(0xB646E0, self, edx_); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 NativeParticleGeometry_SetBounds(Word self, Word a1) { return call<s32>(0xB72650, self, {a1}); }
inline u32 MeshObject_GetCount58(Word self) { return call<u32>(0xB72B40, self); }
inline s32 RenderableBounds_Reset_Provisional(Word self) { return callVia<s32>(k3_00B72B50, 0xB72B50, self); }
inline Object_23* MeshObject_GetElement(Word self, Word a1) { return call<Object_23*>(0xB732C0, self, {a1}); }
inline RenderableBounds* GeneratedModel_GetGeometry(Word self, Word a1) { return call<RenderableBounds*>(0xB74640, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return call<u32>(0xB74650, self); }
inline Object_16* NativeResourceManager_LoadDefaultFactory(Word self, Word a1) { return callVia<Object_16*>(k3_00B80D70, 0xB80D70, self, {a1}); }
inline s32 RandomState_NextU32(Word self) { return call<s32>(0xBA2C20, self); }
inline SkyBox* SkyBox_Construct(Word self, Word a1, Word a2, Word a3) { return call<SkyBox*>(0xBBF8A0, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline RandomState* RandomThreads_GetState(Word self) { return call<RandomState*>(0xBD2ED0, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 vector_constructor_iterator(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00403560, 0x403560, 0, {a1, a2, a3, a4}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 ResourceManager_GetSingleton(Word self) { return call<s32>(0x4C1400, self); }
}
}
