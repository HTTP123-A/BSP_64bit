// xeffectsba9a70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsba9a70e_types.h"

namespace game::xeffectsba9a70e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_Node = game::exe::var::rdata::rdata_D63FA0;   // table of functions
constexpr u32 kTable_TracerParameterCurve = game::exe::var::rdata::rdata_D63FFC;   // table of functions
constexpr u32 kText_BoneData0 = game::exe::var::text::BoneData0;   // "BoneData0"
constexpr u32 kText_BoneData1 = game::exe::var::text::BoneData1;   // "BoneData1"
constexpr u32 kText_SkinedWaterTracer = game::exe::var::text::SkinedWaterTracer;   // "SkinedWaterTracer"
constexpr u32 kText_cParams0 = game::exe::var::text::cParams0;   // "cParams0"
constexpr u32 kText_cZScale0 = game::exe::var::text::cZScale0;   // "cZScale0"
constexpr u32 kText_cZScale1 = game::exe::var::text::cZScale1;   // "cZScale1"
constexpr u32 kText_static = game::exe::var::text::static_;   // "static"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<s32>& g_F8D394 = global<Ref<s32>>(game::exe::var::mission::renderer);
namespace exe {
inline Object_16* Effect_GetName(Word self) { return callVia<Object_16*>(k3_00B172D0, game::exe::fn::render::effectName, self); }
inline Material* Material_AllocateRawSlot() { return callVia<Material*>(k3_00B18780, game::exe::fn::material::take, 0); }
inline Material* Material_ConstructWithEffect(Word self, Word a1) { return callVia<Material*>(k3_00B18900, game::exe::fn::render::BSP_Material_ConstructWithEffect, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18A40, game::exe::fn::menu::setOwner, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline Object_19* Geometry_GetVertexStream(Word self, Word a1) { return callVia<Object_19*>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return callVia<s32>(k3_00B74390, game::exe::fn::render::modelBounds, self, {a1}); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return callVia<s32>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 Model_Destroy(Word self) { return callVia<s32>(k3_00B750C0, game::exe::fn::effects::endModel, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 TaggedLeaf_ReadDword0014(Word self) { return callVia<s32>(k3_00B9A4B0, game::exe::fn::other::BSP_TaggedLeaf_ReadDword0014_00b9a4b0, self); }
inline s32 NativeTracerPool_ReturnRawSlot(Word self, Word a1) { return callVia<s32>(k3_00BABF70, game::exe::fn::effects::BSP_NativeTracerPool_ReturnRawSlot, self, {a1}); }
inline s32 TracerParameterCurve_ReserveRecords(Word self, Word a1) { return callVia<s32>(k3_00BABFE0, game::exe::fn::effects::BSP_TracerParameterCurve_ReserveRecords, self, {a1}); }
inline s32 NativeTracerPoints_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BAC070, game::exe::fn::effects::BSP_NativeTracerPoints_Reserve, self, {a1}); }
inline s32 NativeTracerPoints_Resize(Word self, Word a1) { return callVia<s32>(k3_00BAC310, game::exe::fn::effects::BSP_NativeTracerPoints_Resize, self, {a1}); }
inline s32 NativeTracerPointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00BAC370, game::exe::fn::effects::BSP_NativeTracerPointers_Resize, self, {a1}); }
inline s32 NativeTracerPool_AllocateRawSlot(Word self) { return callVia<s32>(k3_00BAC4A0, game::exe::fn::effects::BSP_NativeTracerPool_AllocateRawSlot, self); }
inline s32 TracerParameterCurve_ResizeRecords(Word self, Word a1) { return callVia<s32>(k3_00BAC5E0, game::exe::fn::effects::BSP_TracerParameterCurve_ResizeRecords, self, {a1}); }
inline s32 NativeTracer_Destroy(Word self) { return callVia<s32>(k3_00BAC970, game::exe::fn::effects::BSP_NativeTracer_Destroy, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
}
}
