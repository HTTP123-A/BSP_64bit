// xeffectsaf3440y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsaf3440y_types.h"

namespace game::xeffectsaf3440y {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_AnimFrac = 0xD5D928;   // "AnimFrac"
constexpr u32 kText_traceline_mshd = 0xD5D934;   // "traceline.mshd"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_4>& g_F8C284 = global<Ref<Object_4>>(0xF8C284);
inline Ref<Object_17>& g_F8D394 = global<Ref<Object_17>>(0xF8D394);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline Object_15* NativeCamera_ClassifySphere(Word self, Word a1) { return call<Object_15*>(0xB71530, self, {a1}); }
inline s32 NativeMesh_CreateRenderEntries(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB72F80, self, {a1, a2, a3, a4, a5}); }
inline s32 Geometry_GetVertexStream(Word self, Word a1) { return call<s32>(0xB73260, self, {a1}); }
inline Object_16* MeshObject_GetElement(Word self, Word a1) { return call<Object_16*>(0xB732C0, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return call<s32>(0xB85B80, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_SetVertexLayout(Word self, Word a1) { return call<s32>(0xB86650, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_15* DebugRenderFlags_GetSingleton(Word self) { return call<Object_15*>(0x51F520, self); }
inline Object_15* ModelEffectOptions_GetSingleton(Word self) { return call<Object_15*>(0x51F6B0, self); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
