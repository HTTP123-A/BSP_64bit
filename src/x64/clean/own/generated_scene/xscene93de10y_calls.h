// xscene93de10y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene93de10y_types.h"

namespace game::xscene93de10y {
constexpr u32 kTable_ObserverHandle = game::exe::vtable::EntityWatcher;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
constexpr u32 kText_MeshQuad = game::exe::var::text::MeshQuad;   // "MeshQuad"
constexpr u32 kText_ambient = game::exe::var::text::ambient;   // "ambient"
constexpr u32 kText_cAspectRatio = game::exe::var::text::cAspectRatio;   // "cAspectRatio"
constexpr u32 kText_cBaseSize = game::exe::var::text::cBaseSize;   // "cBaseSize"
constexpr u32 kText_cShadowFade = game::exe::var::text::cShadowFade;   // "cShadowFade"
constexpr u32 kText_cSmoothMapZoomLevel = game::exe::var::text::cSmoothMapZoomLevel;   // "cSmoothMapZoomLevel"
constexpr u32 kText_cStaticShot_Size_OffsetX_OffsetY = game::exe::var::text::cStaticShot_Size_OffsetX_OffsetY;   // "cStaticShot_Size_OffsetX_OffsetY"
constexpr u32 kText_cZoomLerp = game::exe::var::text::cZoomLerp;   // "cZoomLerp"
constexpr u32 kText_id = game::exe::var::text::id;   // "id"
constexpr u32 kText_message = game::exe::var::text::message;   // "message"
constexpr u32 kText_pf43uf42_mvfm = game::exe::var::text::pf43uf42_mvfm;   // "pf43uf42.mvfm"
constexpr u32 kText_reporter = game::exe::var::text::reporter;   // "reporter"
constexpr u32 kText_shortcut = game::exe::var::text::shortcut;   // "shortcut"
constexpr u32 kText_state = game::exe::var::text::state;   // "state"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
constexpr u32 kText_validityRefTime = game::exe::var::text::validityRefTime;   // "validityRefTime"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(game::exe::var::theGame);
inline Ref<Object_21>& g_F8D394 = global<Ref<Object_21>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 Material_SetAlphaRef(Word self, Word a1) { return callVia<s32>(k3_00B17310, game::exe::fn::render::BSP_Material_SetAlphaRef, self, {a1}); }
inline Object_13* Material_GetDiffuseColor(Word self, Word a1) { return callVia<Object_13*>(k3_00B179F0, game::exe::fn::menu::materialColour, self, {a1}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AE0, game::exe::fn::effects::vectorOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 MeshObject_AllocationContextEntry() { return callVia<s32>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline s32 NativeModelPool_AllocateCanonicalSlot() { return callVia<s32>(k3_00B74EB0, game::exe::fn::menu::allocateNode, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return callVia<GeneratedModel*>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
}
}
