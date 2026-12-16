// xsceneae1a10y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneae1a10y_types.h"

namespace game::xsceneae1a10y {
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(0xF8C210);
namespace exe {
inline float FoliageSystem_GetScalar0C(Word self) { return callFloat(0xAD5720, self); }
inline s32 Aabb_ClassifyPlaneSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AE05E0, 0xAE05E0, self, edx_, {a1, a2}); }
inline s32 FoliageEntryNode_DrawBox(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AE0A50, 0xAE0A50, self, {a1, a2}); }
inline s32 BushCell_CullAndEmitLod(Word self, Word a1, Word a2) { return call<s32>(0xAE1A10, self, {a1, a2}); }
inline s32 FoliageCell_ClassifyPlane(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xAE2FE0, self, {a1, a2, a3, a4, a5}); }
inline s32 FoliageCell_CullAndEmit(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00AE47E0, 0xAE47E0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 LogicalVertex_GetPhysical(Word self) { return call<s32>(0xB48D00, self); }
inline Object_11* D3D9LogicalVertexStream_ConstructShared(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_11*>(k3_00B4A9B0, 0xB4A9B0, self, {a1, a2, a3, a4}); }
inline D3D9LogicalVertexStream* LogicalVertexStream_AllocateCpuSlot() { return call<D3D9LogicalVertexStream*>(0xB4B370, 0); }
inline s32 PlaneSet_GetCount(Word self) { return call<s32>(0xB65080, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline Object_14* Camera_GetPlane(Word self, Word a1) { return call<Object_14*>(0xB6FDC0, self, {a1}); }
inline PlaneSet* Camera_GetFrustum(Word self) { return call<PlaneSet*>(0xB70710, self); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline s32 DrawSection_SetInstanceCount(Word self, Word a1) { return call<s32>(0xB85590, self, {a1}); }
inline DrawSection* DrawSection_Construct(Word self) { return call<DrawSection*>(0xB857F0, self); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return call<s32>(0xB85B80, self, {a1}); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return call<DrawSection*>(0xB85EE0, 0); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_SetVertexLayout(Word self, Word a1) { return call<s32>(0xB86650, self, {a1}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
}
}
