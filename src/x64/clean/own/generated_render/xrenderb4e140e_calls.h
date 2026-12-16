// xrenderb4e140e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb4e140e_types.h"

namespace game::xrenderb4e140e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_DistortionOwner = 0xD61F1C;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_LuminanceOwner = 0xD61FE0;   // table of functions
constexpr u32 kTable_RenderTextureSurfaceOwner = 0xD61EB8;   // table of functions
constexpr u32 kText_DistortCamera = 0xD61F30;   // "DistortCamera"
constexpr u32 kText_DistortScene = 0xD61F40;   // "DistortScene"
constexpr u32 kText_cBumpFadeFactor = 0xD61F9C;   // "cBumpFadeFactor"
constexpr u32 kText_cBumpHeight = 0xD61F64;   // "cBumpHeight"
constexpr u32 kText_cRefractionIndex = 0xD61F50;   // "cRefractionIndex"
constexpr u32 kText_cSampleOffset = 0xD61FBC;   // "cSampleOffset"
constexpr u32 kText_cSampleOffsets = 0xD5E40C;   // "cSampleOffsets"
constexpr u32 kText_cSampleWeights = 0xD61FAC;   // "cSampleWeights"
constexpr u32 kText_cSceneColorSampleOffset = 0xD5E430;   // "cSceneColorSampleOffset"
constexpr u32 kText_cTexelOffset = 0xD61F70;   // "cTexelOffset"
constexpr u32 kText_displace_bump_to_disp_mshd = 0xD61F80;   // "displace_bump_to_disp.mshd"
constexpr u32 kText_displace_damp_mshd = 0xD61FCC;   // "displace_damp.mshd"
constexpr u32 kText_dummy_passtrough_mshd = 0xD5E448;   // "dummy_passtrough.mshd"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(0xF8D394);
namespace exe {
inline s32 RenderEffectBase_Destroy_D5E140(Word self) { return callVia<s32>(k3_00B0F5E0, 0xB0F5E0, self); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B00, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline Viewport* Viewport_Construct(Word self) { return callVia<Viewport*>(k3_00B1F850, 0xB1F850, self); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, 0xB1F940, self, {a1}); }
inline s32 FrameTargets_Construct(Word self) { return callVia<s32>(k3_00B1FBB0, 0xB1FBB0, self); }
inline bool Renderer_CheckPostBlendRenderTarget(Word self, Word a1) { return call<bool>(0xB20160, self, {a1}); }
inline Object_12* ShadowTextureHolder_GetTexture(Word self) { return call<Object_12*>(0xB4CB10, self); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return call<s32>(0xB4CB20, self); }
inline s32 PostEffect_SetColor0Surface(Word self, Word a1) { return call<s32>(0xB4CB70, self, {a1}); }
inline Material* RenderChild_GetMaterial14(Word self) { return call<Material*>(0xB4CBA0, self); }
inline ShadowTextureHolder* RenderTextureSurfaceOwner_Construct_D61EB8(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<ShadowTextureHolder*>(0xB4E020, self, {a1, a2, a3, a4, a5, a6}); }
inline RenderChild* PostEffect20h_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<RenderChild*>(k3_00B4E470, 0xB4E470, self, {a1, a2, a3}); }
inline s32 DistortionRecords_Resize8(Word self, Word a1) { return call<s32>(0xB4EE20, self, {a1}); }
inline s32 DistortionOwner_ClearResources_D61F1C(Word self) { return callVia<s32>(k3_00B4EE70, 0xB4EE70, self); }
inline s32 TextureVector24_Reserve(Word self, Word a1) { return call<s32>(0xB51FC0, self, {a1}); }
inline s32 TextureVector12_Reserve(Word self, Word a1) { return call<s32>(0xB52040, self, {a1}); }
inline Object_5* Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<Object_5*>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 CameraPool_AllocateStaticRawSlot() { return call<s32>(0xB71930, 0); }
inline s32 Camera_SetViewport(Word self, Word a1) { return call<s32>(0xB71990, self, {a1}); }
inline Camera* Camera_Construct(Word self, Word a1) { return call<Camera*>(0xB71A80, self, {a1}); }
inline s32 NativeScene_Construct(Word self, Word a1) { return call<s32>(0xB724E0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
