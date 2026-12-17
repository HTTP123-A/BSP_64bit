// xrenderb61c70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb61c70e_types.h"

namespace game::xrenderb61c70e {
constexpr u32 kTable_AmbientLight = game::exe::var::rdata::rdata_D62F3C;   // table of functions
constexpr u32 kTable_CausticsTextureSource = game::exe::var::rdata::rdata_D64478;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_ProceduralFactory = game::exe::var::rdata::rdata_D64468;   // table of functions
constexpr u32 kTable_SingletonLifetimeClient = game::exe::var::rdata::rdata_D62B50;   // table of functions
namespace exe {
inline s32 LightingRecord_Initialize(Word self) { return callVia<s32>(k3_00B17840, game::exe::fn::scene::beginLight, self); }
inline s32 function_B179C0(Word self) { return callVia<s32>(k3_00B179C0, game::exe::fn::other::fn_B179C0, self); }
inline s32 Material_SetLightingRecord(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B179D0, game::exe::fn::scene::setLight, self, {a1, a2}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 SingletonLifetimeClient_Construct(Word self) { return callVia<s32>(k3_00B61B10, game::exe::fn::app::BSP_SingletonLifetimeClient_Construct_00b61b10, self); }
inline s32 SingletonLifetimeClient_Destruct(Word self) { return callVia<s32>(k3_00B61BB0, game::exe::fn::app::BSP_SingletonLifetimeClient_Destruct_00b61bb0, self); }
inline u32 PlaneSet_GetCount(Word self) { return callVia<u32>(k3_00B65080, game::exe::fn::planes::BSP_PlaneSet_GetCount, self); }
inline s32 Node_GetNotificationContext(Word self) { return callVia<s32>(k3_00B6D810, game::exe::fn::hud::BSP_Node_GetNotificationContext, self); }
inline s32 Node_RenderChildren(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B6D990, game::exe::fn::scene::drawChildren, self, {a1, a2, a3, a4}); }
inline Object_16* Camera_GetPlane(Word self, Word a1) { return callVia<Object_16*>(k3_00B6FDC0, game::exe::fn::planes::BSP_Camera_GetPlane, self, {a1}); }
inline s32 Camera_GetViewProjectionMatrix(Word self) { return callVia<s32>(k3_00B70490, game::exe::fn::planes::viewOfCamera, self); }
inline PlaneSet* Camera_GetFrustum(Word self) { return callVia<PlaneSet*>(k3_00B70710, game::exe::fn::scene::cameraPlanes, self); }
inline u32 MeshObject_GetCount58(Word self) { return callVia<u32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline Object_5* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_5*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return callVia<u32>(k3_00B74650, game::exe::fn::menu::hasGeometry, self); }
inline s32 NativeGeneratedModel_Render(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B748E0, game::exe::fn::hotScene::drawMeshNode, self, {a1, a2, a3, a4}); }
inline s32 Model_SetTextureSlotAll_Provisional(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B850F0, game::exe::fn::render::BSP_Model_SetTextureSlotAll_Provisional, self, edx_, {a1}); }
inline s32 QuadTreeNode_ClipRange(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B917D0, game::exe::fn::other::BSP_QuadTreeNode_ClipRange, self, {a1, a2, a3, a4}); }
inline s32 StructuredReader_ReadLightingRecord(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B93390, game::exe::fn::scene::readLight, self, edx_); }
inline Stream* RawInflateStream_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Stream*>(k3_00BBC1D0, game::exe::fn::files::BSP_RawInflateStream_Construct, self, {a1, a2, a3, a4}); }
inline float StructuredNode_ReadFloat(Word self) { return callFloatVia(k3_00BE99D0, game::exe::fn::scene::fileReadFloat, self); }
inline s32 StructuredNode_ReadDwordSlot38(Word self) { return callVia<s32>(k3_00BE99F0, game::exe::fn::scene::fileReadCount, self); }
inline s32 Stream_ConvertToMemory(Word self) { return callVia<s32>(k3_00BEF750, game::exe::fn::scene::toMemory, self); }
inline s32 Stream_CopyRangeToMemory(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BEF840, game::exe::fn::files::BSP_Stream_CopyRangeToMemory, self, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 TextureSource_Construct(Word self) { return callVia<s32>(k3_00C30470, game::exe::fn::ocean::startSource, self); }
inline s32 Sphere_TransformAffine(Word self, Word a1, Word a2) { return callVia<s32>(k3_007C1180, game::exe::fn::planes::sphereInView, self, {a1, a2}); }
}
}
