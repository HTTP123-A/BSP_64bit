// xeffectsbc51f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsbc51f0e_types.h"

namespace game::xeffectsbc51f0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_CloudPlaneModel = game::exe::var::rdata::rdata_D648E0;   // table of functions
constexpr u32 kTable_CloudRenderModel = game::exe::var::rdata::rdata_D64878;   // table of functions
constexpr u32 kTable_LightningModel = game::exe::var::rdata::rdata_D64958;   // table of functions
constexpr u32 kText_cloud_mvfm = game::exe::var::text::cloud_mvfm;   // "cloud.mvfm"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_7>& g_F8D394 = global<Ref<Object_7>>(game::exe::var::mission::renderer);
inline float& g_1090904 = global<float>(game::exe::var::effects::blurRadiusValue);
inline float& g_1090908 = global<float>(game::exe::var::effects::densityValue);
inline s32& g_1090970 = global<s32>(game::exe::var::data::data_1090970);
inline s32& g_1090974 = global<s32>(game::exe::var::data::data_1090974);
inline s32& g_1090978 = global<s32>(game::exe::var::data::data_1090978);
inline s32& g_109097C = global<s32>(game::exe::var::data::data_109097C);
inline s32& g_1090980 = global<s32>(game::exe::var::data::data_1090980);
inline s32& g_1090984 = global<s32>(game::exe::var::data::data_1090984);
inline s32& g_1090988 = global<s32>(game::exe::var::data::data_1090988);
inline s32& g_109098C = global<s32>(game::exe::var::data::data_109098C);
inline s32& g_1090990 = global<s32>(game::exe::var::data::data_1090990);
inline s32& g_1090994 = global<s32>(game::exe::var::data::data_1090994);
inline s32& g_1090998 = global<s32>(game::exe::var::data::data_1090998);
inline s32& g_109099C = global<s32>(game::exe::var::data::data_109099C);
inline s32& g_10909A0 = global<s32>(game::exe::var::data::data_10909A0);
inline s32& g_10909A4 = global<s32>(game::exe::var::data::data_10909A4);
inline s32& g_10909A8 = global<s32>(game::exe::var::data::data_10909A8);
inline s32& g_10909AC = global<s32>(game::exe::var::data::data_10909AC);
inline LightningModelPool& g_1090A68 = global<LightningModelPool>(game::exe::var::data::data_1090A68);
namespace exe {
inline Material* Material_AllocateRawSlot() { return callVia<Material*>(k3_00B18780, game::exe::fn::material::take, 0); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18A40, game::exe::fn::menu::setOwner, self, {a1, a2}); }
inline Material* Material_CloneConstruct(Word self, Word a1) { return callVia<Material*>(k3_00B18B60, game::exe::fn::material::copyConstruct, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline s32 NativeParticleGeometry_SetBounds(Word self, Word a1) { return callVia<s32>(k3_00B72650, game::exe::fn::effects::BSP_NativeParticleGeometry_SetBounds, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return callVia<s32>(k3_00B74390, game::exe::fn::render::modelBounds, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return callVia<s32>(k3_00B85B80, game::exe::fn::render::addStream, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 function_BBE2D0(Word self) { return callVia<s32>(k3_00BBE2D0, game::exe::fn::effects::fn_BBE2D0, self); }
inline s32 CloudInstance_Construct(Word self) { return callVia<s32>(k3_00BBE7D0, game::exe::fn::ocean::BSP_CloudInstance_Construct, self); }
inline float Raw_LoadF32_2C(Word self) { return callFloatVia(k3_00BC3010, game::exe::fn::other::BSP_Raw_LoadF32_2C_00bc3010, self); }
inline s32 NativeTaggedBCBD_ReadDword68(Word self) { return callVia<s32>(k3_00BC3080, game::exe::fn::other::BSP_NativeTaggedBCBD_ReadDword68_00bc3080, self); }
inline s32 NativeTaggedBCBD_ReadDword20(Word self) { return callVia<s32>(k3_00BC3100, game::exe::fn::other::BSP_NativeTaggedBCBD_ReadDword20_00bc3100, self); }
inline s32 CloudRenderModelPool_Free(Word self, Word a1) { return callVia<s32>(k3_00BC5070, game::exe::fn::render::BSP_CloudRenderModelPool_Free, self, {a1}); }
inline s32 CloudRenderModelPool_Allocate(Word self) { return callVia<s32>(k3_00BC53A0, game::exe::fn::render::BSP_CloudRenderModelPool_Allocate, self); }
inline s32 CloudPlaneModelPool_Free(Word self, Word a1) { return callVia<s32>(k3_00BC5BE0, game::exe::fn::models::BSP_CloudPlaneModelPool_Free, self, {a1}); }
inline s32 CloudPlaneModelPool_Allocate(Word self) { return callVia<s32>(k3_00BC5F10, game::exe::fn::models::BSP_CloudPlaneModelPool_Allocate, self); }
inline s32 LightningModelPool_Free(Word self, Word a1) { return callVia<s32>(k3_00BC6DF0, game::exe::fn::render::BSP_LightningModelPool_Free, self, {a1}); }
inline s32 function_BC7BB0(Word self) { return callVia<s32>(k3_00BC7BB0, game::exe::fn::effects::fn_BC7BB0, self); }
inline s32 CloudPlaneModel_ConstructBase(Word self) { return callVia<s32>(k3_00BC7DB0, game::exe::fn::models::BSP_CloudPlaneModel_ConstructBase, self); }
inline s32 LightningModel_DestructBody(Word self) { return callVia<s32>(k3_00BC8380, game::exe::fn::render::BSP_LightningModel_DestructBody, self); }
inline s32 Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
}
}
