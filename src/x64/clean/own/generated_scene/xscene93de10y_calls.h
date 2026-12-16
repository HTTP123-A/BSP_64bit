// xscene93de10y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene93de10y_types.h"

namespace game::xscene93de10y {
constexpr u32 kTable_ObserverHandle = 0xCE74FC;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
constexpr u32 kText_MeshQuad = 0xCED5AC;   // "MeshQuad"
constexpr u32 kText_ambient = 0xD1AFA4;   // "ambient"
constexpr u32 kText_cAspectRatio = 0xD19804;   // "cAspectRatio"
constexpr u32 kText_cBaseSize = 0xD19820;   // "cBaseSize"
constexpr u32 kText_cShadowFade = 0xCF0100;   // "cShadowFade"
constexpr u32 kText_cSmoothMapZoomLevel = 0xD19770;   // "cSmoothMapZoomLevel"
constexpr u32 kText_cStaticShot_Size_OffsetX_OffsetY = 0xD0E634;   // "cStaticShot_Size_OffsetX_OffsetY"
constexpr u32 kText_cZoomLerp = 0xD19814;   // "cZoomLerp"
constexpr u32 kText_id = 0xCF16BC;   // "id"
constexpr u32 kText_message = 0xCE49A4;   // "message"
constexpr u32 kText_pf43uf42_mvfm = 0xD1982C;   // "pf43uf42.mvfm"
constexpr u32 kText_reporter = 0xD1AF98;   // "reporter"
constexpr u32 kText_shortcut = 0xCF0DF8;   // "shortcut"
constexpr u32 kText_state = 0xCE7324;   // "state"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
constexpr u32 kText_validityRefTime = 0xD1AFAC;   // "validityRefTime"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(0xE188A8);
inline Ref<Object_21>& g_F8D394 = global<Ref<Object_21>>(0xF8D394);
namespace exe {
inline s32 Material_SetAlphaRef(Word self, Word a1) { return callVia<s32>(k3_00B17310, 0xB17310, self, {a1}); }
inline Object_13* Material_GetDiffuseColor(Word self, Word a1) { return call<Object_13*>(0xB179F0, self, {a1}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AE0, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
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
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<s32>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
}
}
