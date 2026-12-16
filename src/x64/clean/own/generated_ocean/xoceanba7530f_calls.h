// xoceanba7530f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xoceanba7530f_types.h"

namespace game::xoceanba7530f {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_OceanHeightScale = 0xD63E68;   // "OceanHeightScale"
constexpr u32 kText_OceanHeightScaleCam = 0xD63E94;   // "OceanHeightScaleCam"
constexpr u32 kText_OceanHeightmapgen = 0xD63F1C;   // "OceanHeightmapgen"
constexpr u32 kText_OceanHeigtmapGen = 0xD63F5C;   // "OceanHeigtmapGen"
constexpr u32 kText_OceanNormalGen = 0xD63EC0;   // "OceanNormalGen"
constexpr u32 kText_OceanNormalgenCamera = 0xD63EF0;   // "OceanNormalgenCamera"
constexpr u32 kText_cCorner0 = 0xD63A14;   // "cCorner0"
constexpr u32 kText_cCorner1 = 0xD63A08;   // "cCorner1"
constexpr u32 kText_cCorner2 = 0xD639FC;   // "cCorner2"
constexpr u32 kText_cCorner3 = 0xD639F0;   // "cCorner3"
constexpr u32 kText_cEyePos = 0xD63F30;   // "cEyePos"
constexpr u32 kText_cInvMapSize = 0xD63ED0;   // "cInvMapSize"
constexpr u32 kText_cLayerScale = 0xD63F38;   // "cLayerScale"
constexpr u32 kText_cWaveScale = 0xD639E4;   // "cWaveScale"
constexpr u32 kText_oceanHeightScalescene = 0xD63EA8;   // "oceanHeightScalescene"
constexpr u32 kText_oceanheightmapgen_mshd = 0xD63F44;   // "oceanheightmapgen.mshd"
constexpr u32 kText_oceanheightmapgen_mvfm = 0xD5EF48;   // "oceanheightmapgen.mvfm"
constexpr u32 kText_oceanheightmapscene = 0xD63F70;   // "oceanheightmapscene"
constexpr u32 kText_oceanheightscale_mshd = 0xD63E7C;   // "oceanheightscale.mshd"
constexpr u32 kText_oceannormalgen_mshd = 0xD63EDC;   // "oceannormalgen.mshd"
constexpr u32 kText_oceannormalgenscene = 0xD63F08;   // "oceannormalgenscene"
constexpr u32 kText_oceannormalmapgen_mvfm = 0xD5EF20;   // "oceannormalmapgen.mvfm"
constexpr u32 kText_wave_damp_camera = 0xD63E44;   // "wave_damp_camera"
constexpr u32 kText_wave_damp_scene = 0xD63E58;   // "wave_damp_scene"
inline s32& g_E14454 = global<s32>(0xE14454);
inline Ref<Object_18>& g_F8D394 = global<Ref<Object_18>>(0xF8D394);
namespace exe {
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return call<s32>(0xB18A40, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AE0, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B00, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline Viewport* Viewport_Construct(Word self) { return callVia<Viewport*>(k3_00B1F850, 0xB1F850, self); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, 0xB1F940, self, {a1}); }
inline s32 FrameTargets_SetColorSurface(Word self, Word a1, Word a2) { return call<s32>(0xB1FAB0, self, {a1, a2}); }
inline FrameTargets* FrameTargets_Construct(Word self) { return callVia<FrameTargets*>(k3_00B1FBB0, 0xB1FBB0, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return call<s32>(0xB6FDF0, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, 0xB6FE50, self, {a1}); }
inline s32 CameraPool_AllocateStaticRawSlot() { return call<s32>(0xB71930, 0); }
inline s32 Camera_SetViewport(Word self, Word a1) { return call<s32>(0xB71990, self, {a1}); }
inline Camera* Camera_Construct(Word self, Word a1) { return call<Camera*>(0xB71A80, self, {a1}); }
inline s32 NativeScene_Construct(Word self, Word a1) { return call<s32>(0xB724E0, self, {a1}); }
inline s32 MeshObject_AllocationContextEntry() { return call<s32>(0xB73B60, 0); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 NativeModelPool_AllocateCanonicalSlot() { return call<s32>(0xB74EB0, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return call<GeneratedModel*>(0xB75030, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
