// xeffectsb4d270e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb4d270e_types.h"

namespace game::xeffectsb4d270e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_PostEffect20Owner = 0xD61EC0;   // table of functions
constexpr u32 kTable_PostEffectOwner = 0xD61EC8;   // table of functions
constexpr u32 kText_PostEffectSysCam = 0xD61ED0;   // "PostEffectSysCam - "
constexpr u32 kText_PostEffectSysObj = 0xD61EE4;   // "PostEffectSysObj"
constexpr u32 kText_oldfilm_dust_mshd = 0xD620AC;   // "oldfilm_dust.mshd"
constexpr u32 kText_pf44uf42cc_mvfm = 0xD61F0C;   // "pf44uf42cc.mvfm"
constexpr u32 kText_pf44uf42uf41_mvfm = 0xD61EF8;   // "pf44uf42uf41.mvfm"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_18>& g_F8D394 = global<Ref<Object_18>>(0xF8D394);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return call<s32>(0xB18A40, self, {a1, a2}); }
inline Object_14* FrameTargets_GetColorSurface(Word self, Word a1) { return call<Object_14*>(0xB1F6D0, self, {a1}); }
inline Viewport* Viewport_Construct(Word self) { return callVia<Viewport*>(k3_00B1F850, 0xB1F850, self); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, 0xB1F940, self, {a1}); }
inline s32 FrameTargets_Construct(Word self) { return callVia<s32>(k3_00B1FBB0, 0xB1FBB0, self); }
inline s32 D3D9Surface_SetSampleCount(Word self, Word a1) { return call<s32>(0xB3CE20, self, {a1}); }
inline Material* PostEffect_GetMaterial(Word self) { return call<Material*>(0xB4CBF0, self); }
inline float GaussianDistribution(Word a1, Word a2, Word a3) { return callFloat(0xB4CEA0, 0, {a1, a2, a3}); }
inline PostEffect24h* PostEffect24h_Construct(Word self, Word a1, Word a2, Word a3) { return call<PostEffect24h*>(0xB4E840, self, {a1, a2, a3}); }
inline s32 RenderEntry_Initialize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0xB51A20, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline PostEffectDrawRecord* PostEffectDrawRecord_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<PostEffectDrawRecord*>(k3_00B51BD0, 0xB51BD0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline Viewport* Camera_GetViewport(Word self) { return call<Viewport*>(0xB6FDE0, self); }
inline Camera* CameraPool_AllocateStaticRawSlot() { return call<Camera*>(0xB71930, 0); }
inline s32 Camera_SetViewport(Word self, Word a1) { return call<s32>(0xB71990, self, {a1}); }
inline Camera* Camera_Construct(Word self, Word a1) { return call<Camera*>(0xB71A80, self, {a1}); }
inline Object_19* Geometry_GetVertexStream(Word self, Word a1) { return call<Object_19*>(0xB73260, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Geometry*>(0xB74640, self, {a1}); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return call<GeneratedModel*>(0xB74EB0, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return call<GeneratedModel*>(0xB75030, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<s32>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
