// xscene70bee0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene70bee0e_types.h"

namespace game::xscene70bee0e {
constexpr u32 kTable_CG = game::exe::vtable::Parser;   // table of functions
constexpr u32 kTable_GameResource = game::exe::var::rdata::rdata_CFD8CC;   // table of functions
constexpr u32 kText_Iq = game::exe::var::text::Iq;   // "`Iq"
constexpr u32 kText_num_0 = game::exe::var::text::num_0;   // "num_0"
constexpr u32 kText_shipnumber = game::exe::var::text::shipnumber;   // "shipnumber"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline Object_9* Effect_GetName(Word self) { return callVia<Object_9*>(k3_00B172D0, game::exe::fn::render::effectName, self); }
inline Object_11* LogicalTextureBase_GetNameAddress(Word self) { return callVia<Object_11*>(k3_00B33E40, game::exe::fn::render::BSP_LogicalTextureBase_GetNameAddress, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 NativeParticleGeometry_SetBounds(Word self, Word a1) { return callVia<s32>(k3_00B72650, game::exe::fn::effects::BSP_NativeParticleGeometry_SetBounds, self, {a1}); }
inline u32 MeshObject_GetCount58(Word self) { return callVia<u32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline MeshElement* MeshObject_GetElement(Word self, Word a1) { return callVia<MeshElement*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return callVia<s32>(k3_00B74390, game::exe::fn::render::modelBounds, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return callVia<u32>(k3_00B74650, game::exe::fn::menu::hasGeometry, self); }
inline s32 ResourceManager_LoadAndCache(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::effects::loadResource, self, {a1, a2}); }   // not K3: wrapped by clean/frame_parts.h
inline bool ResourceManager_RegisterTypeParser(Word self, Word a1) { return callVia<bool>(k3_00B80A50, game::exe::fn::scene::registerParser, self, {a1}); }
inline s32 MeshElement_SetBounds(Word self, Word a1) { return callVia<s32>(k3_00B855B0, game::exe::fn::models::BSP_MeshElement_SetBounds, self, {a1}); }
inline s32 ResourceItem_DestroyReferenceBase(Word self) { return callVia<s32>(k3_00B86890, game::exe::fn::physics::endResource, self); }
inline s32 Resource_Destroy(Word self) { return callVia<s32>(k3_00B88430, game::exe::fn::files::BSP_Resource_Destroy, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline u32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return callVia<u32>(k3_004B3FC0, game::exe::fn::other::STL_UnsignedByteSequence_Compare_004b3fc0, 0, {a1, a2, a3}); }
inline ResourceManager* ResourceManager_GetSingleton(Word self) { return callVia<ResourceManager*>(k3_004C1400, game::exe::fn::effects::resources, self); }
inline s32 FlagParams_Assign(Word self, Word a1) { return callVia<s32>(k3_0070BC50, game::exe::fn::other::BSP_FlagParams_Assign, self, {a1}); }
inline s32 FlagModel_BuildGeometry(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::models::BSP_FlagModel_BuildGeometry, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 DrawSection_SetNumbering(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00711510, game::exe::fn::render::BSP_DrawSection_SetNumbering, self, edx_, {a1}); }
inline s32 SceneNode_SetNumberingRecursive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00711A20, game::exe::fn::other::BSP_SceneNode_SetNumberingRecursive, self, edx_); }
inline s32 GeomMeshResourceParser_GetSingleton(Word self) { return callVia<s32>(k3_00716FE0, game::exe::fn::models::BSP_GeomMeshResourceParser_GetSingleton, self); }
inline s32 ConvexObjectResourceParser_GetSingleton(Word self) { return callVia<s32>(k3_007170B0, game::exe::fn::files::BSP_ConvexObjectResourceParser_GetSingleton, self); }
inline s32 NoteResourceParser_GetSingleton(Word self) { return callVia<s32>(k3_00717180, game::exe::fn::files::BSP_NoteResourceParser_GetSingleton, self); }
inline s32 ZoneDescResourceParser_GetSingleton(Word self) { return callVia<s32>(k3_00717250, game::exe::fn::files::BSP_ZoneDescResourceParser_GetSingleton, self); }
inline s32 AuxResourceParser_GetSingleton(Word self) { return callVia<s32>(k3_00717320, game::exe::fn::files::BSP_AuxResourceParser_GetSingleton, self); }
inline s32 GameResourceFactory_GetSingleton(Word self) { return callVia<s32>(k3_007175D0, game::exe::fn::files::BSP_GameResourceFactory_GetSingleton, self); }
inline bool GameResource_ContainsNamedPointGroup(Word self, Word a1, Word a2) { return callVia<bool>(k3_00717F20, game::exe::fn::files::BSP_GameResource_ContainsNamedPointGroup, self, {a1, a2}); }
inline s32 GameResource_FindLastNamedPointGroup(Word self, Word a1, Word a2) { return callVia<s32>(k3_00718000, game::exe::fn::files::BSP_GameResource_FindLastNamedPointGroup, self, {a1, a2}); }
}
}
