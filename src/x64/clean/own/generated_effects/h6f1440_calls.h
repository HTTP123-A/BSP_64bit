#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6f1440_types.h"

namespace game::h6f1440 {
constexpr u32 kTable_FogCloudModel = 0xCFAD10;   // table of functions
constexpr u32 kText_Tej = 0xCFADB8;   // "Tej"
constexpr u32 kText_alphachannel_mshd = 0xCFAD90;   // "alphachannel.mshd"
constexpr u32 kText_cloud_dds = 0xCFAD84;   // "cloud.dds"
constexpr u32 kText_simplecolor_mvfm = 0xCFADA4;   // "simplecolor.mvfm"
inline Ref<Game>& g_game = global<Ref<Game>>(0xE188A8);
inline Ref<Device>& g_device = global<Ref<Device>>(0xF8D394);
namespace exe {
inline Material* Material_AllocateRawSlot() { return call<Material*>(0xB18780, 0); }
inline Material* Material_ConstructWithEffect(Word self, Word a1) { return callVia<Material*>(k3_00B18900, 0xB18900, self, {a1}); }
inline void Material_SetTextureSlot(Word self, Word a1, Word a2) { call(0xB189F0, self, {a1, a2}); }
inline void Node_PropagateRootRegistration(Word self, Word a1) { call(0xB6D890, self, {a1}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return call<DrawSection*>(0xB732C0, self, {a1}); }
inline Geometry* MeshObject_AllocationContextEntry() { return call<Geometry*>(0xB73B60, 0); }
inline void Geometry_SetIndexStream(Word self, Word a1) { call(0xB73B70, self, {a1}); }
inline void Geometry_SetVertexStream(Word self, Word a1, Word a2) { call(0xB73BB0, self, {a1, a2}); }
inline void MeshObject_ClearDrawSectionOwners(Word self) { call(0xB73C10, self); }
inline void Geometry_AppendDrawSection(Word self, Word a1) { call(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline void GeneratedModel_Construct(Word self, Word a1) { call(0xB75030, self, {a1}); }
inline void GeneratedModel_SetGeometry(Word self, Word a1, Word a2, float a3, float a4) { call(0xB75170, self, {a1, a2, a3, a4}); }
inline DrawSection* DrawSection_Construct(Word self) { return call<DrawSection*>(0xB857F0, self); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return call<DrawSection*>(0xB85EE0, 0); }
inline void DrawSection_SetMaterial(Word self, Word a1) { call(0xB864C0, self, {a1}); }
inline void NativeString_AssignText(Word self, Word text) { callVia<u32>(k3_0041E870, 0x41E870, self, {text}); }
inline FogCloudModel* FogCloudModelPool_AllocateSlot(Word self) { return call<FogCloudModel*>(0x6F0960, self); }
}
}
