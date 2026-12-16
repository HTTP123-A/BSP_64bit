// xeffectsbc51f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsbc51f0e_types.h"

namespace game::xeffectsbc51f0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_CloudPlaneModel = 0xD648E0;   // table of functions
constexpr u32 kTable_CloudRenderModel = 0xD64878;   // table of functions
constexpr u32 kTable_LightningModel = 0xD64958;   // table of functions
constexpr u32 kText_cloud_mvfm = 0xD5EBD8;   // "cloud.mvfm"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_7>& g_F8D394 = global<Ref<Object_7>>(0xF8D394);
inline float& g_1090904 = global<float>(0x1090904);
inline float& g_1090908 = global<float>(0x1090908);
inline s32& g_1090970 = global<s32>(0x1090970);
inline s32& g_1090974 = global<s32>(0x1090974);
inline s32& g_1090978 = global<s32>(0x1090978);
inline s32& g_109097C = global<s32>(0x109097C);
inline s32& g_1090980 = global<s32>(0x1090980);
inline s32& g_1090984 = global<s32>(0x1090984);
inline s32& g_1090988 = global<s32>(0x1090988);
inline s32& g_109098C = global<s32>(0x109098C);
inline s32& g_1090990 = global<s32>(0x1090990);
inline s32& g_1090994 = global<s32>(0x1090994);
inline s32& g_1090998 = global<s32>(0x1090998);
inline s32& g_109099C = global<s32>(0x109099C);
inline s32& g_10909A0 = global<s32>(0x10909A0);
inline s32& g_10909A4 = global<s32>(0x10909A4);
inline s32& g_10909A8 = global<s32>(0x10909A8);
inline s32& g_10909AC = global<s32>(0x10909AC);
inline LightningModelPool& g_1090A68 = global<LightningModelPool>(0x1090A68);
namespace exe {
inline Material* Material_AllocateRawSlot() { return call<Material*>(0xB18780, 0); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return call<s32>(0xB18A40, self, {a1, a2}); }
inline Material* Material_CloneConstruct(Word self, Word a1) { return call<Material*>(0xB18B60, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32 NativeParticleGeometry_SetBounds(Word self, Word a1) { return call<s32>(0xB72650, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return call<s32>(0xB74390, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return call<s32>(0xB85B80, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 function_BBE2D0(Word self) { return callVia<s32>(k3_00BBE2D0, 0xBBE2D0, self); }
inline s32 CloudInstance_Construct(Word self) { return callVia<s32>(k3_00BBE7D0, 0xBBE7D0, self); }
inline float Raw_LoadF32_2C(Word self) { return callFloat(0xBC3010, self); }
inline s32 NativeTaggedBCBD_ReadDword68(Word self) { return call<s32>(0xBC3080, self); }
inline s32 NativeTaggedBCBD_ReadDword20(Word self) { return call<s32>(0xBC3100, self); }
inline s32 CloudRenderModelPool_Free(Word self, Word a1) { return callVia<s32>(k3_00BC5070, 0xBC5070, self, {a1}); }
inline s32 CloudRenderModelPool_Allocate(Word self) { return call<s32>(0xBC53A0, self); }
inline s32 CloudPlaneModelPool_Free(Word self, Word a1) { return call<s32>(0xBC5BE0, self, {a1}); }
inline s32 CloudPlaneModelPool_Allocate(Word self) { return call<s32>(0xBC5F10, self); }
inline s32 LightningModelPool_Free(Word self, Word a1) { return callVia<s32>(k3_00BC6DF0, 0xBC6DF0, self, {a1}); }
inline s32 function_BC7BB0(Word self) { return callVia<s32>(k3_00BC7BB0, 0xBC7BB0, self); }
inline s32 CloudPlaneModel_ConstructBase(Word self) { return call<s32>(0xBC7DB0, self); }
inline s32 LightningModel_DestructBody(Word self) { return callVia<s32>(k3_00BC8380, 0xBC8380, self); }
inline s32 Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x4F9B30, self, edx_, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
