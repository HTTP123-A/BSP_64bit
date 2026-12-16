// xeffectsba9a70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsba9a70e_types.h"

namespace game::xeffectsba9a70e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_Node = 0xD63FA0;   // table of functions
constexpr u32 kTable_TracerParameterCurve = 0xD63FFC;   // table of functions
constexpr u32 kText_BoneData0 = 0xD6402C;   // "BoneData0"
constexpr u32 kText_BoneData1 = 0xD64020;   // "BoneData1"
constexpr u32 kText_SkinedWaterTracer = 0xD64050;   // "SkinedWaterTracer"
constexpr u32 kText_cParams0 = 0xD64038;   // "cParams0"
constexpr u32 kText_cZScale0 = 0xD64014;   // "cZScale0"
constexpr u32 kText_cZScale1 = 0xD64008;   // "cZScale1"
constexpr u32 kText_static = 0xD64044;   // "static"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<s32>& g_F8D394 = global<Ref<s32>>(0xF8D394);
namespace exe {
inline Object_16* Effect_GetName(Word self) { return callVia<Object_16*>(k3_00B172D0, 0xB172D0, self); }
inline Material* Material_AllocateRawSlot() { return call<Material*>(0xB18780, 0); }
inline Material* Material_ConstructWithEffect(Word self, Word a1) { return callVia<Material*>(k3_00B18900, 0xB18900, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return call<s32>(0xB18A40, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline Object_19* Geometry_GetVertexStream(Word self, Word a1) { return call<Object_19*>(0xB73260, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return call<s32>(0xB74390, self, {a1}); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return call<s32>(0xB75030, self, {a1}); }
inline s32 Model_Destroy(Word self) { return call<s32>(0xB750C0, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 TaggedLeaf_ReadDword0014(Word self) { return call<s32>(0xB9A4B0, self); }
inline s32 NativeTracerPool_ReturnRawSlot(Word self, Word a1) { return call<s32>(0xBABF70, self, {a1}); }
inline s32 TracerParameterCurve_ReserveRecords(Word self, Word a1) { return call<s32>(0xBABFE0, self, {a1}); }
inline s32 NativeTracerPoints_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BAC070, 0xBAC070, self, {a1}); }
inline s32 NativeTracerPoints_Resize(Word self, Word a1) { return callVia<s32>(k3_00BAC310, 0xBAC310, self, {a1}); }
inline s32 NativeTracerPointers_Resize(Word self, Word a1) { return call<s32>(0xBAC370, self, {a1}); }
inline s32 NativeTracerPool_AllocateRawSlot(Word self) { return call<s32>(0xBAC4A0, self); }
inline s32 TracerParameterCurve_ResizeRecords(Word self, Word a1) { return call<s32>(0xBAC5E0, self, {a1}); }
inline s32 NativeTracer_Destroy(Word self) { return callVia<s32>(k3_00BAC970, 0xBAC970, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
}
}
