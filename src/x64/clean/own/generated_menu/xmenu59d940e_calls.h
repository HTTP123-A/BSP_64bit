// xmenu59d940e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu59d940e_types.h"

namespace game::xmenu59d940e {
constexpr u32 kTable_HudMapLayer = game::exe::var::rdata::hudMapArrowWidgetVtable;   // table of functions
constexpr u32 kText_StoredQuad = game::exe::var::text::StoredQuad;   // "StoredQuad"
constexpr u32 kText_alphablend = game::exe::var::text::alphablend;   // "alphablend"
constexpr u32 kText_cAlpha = game::exe::var::text::cAlpha;   // "cAlpha"
constexpr u32 kText_map_cmd_building_mshd = game::exe::var::text::map_cmd_building_mshd;   // "map_cmd_building.mshd"
constexpr u32 kText_mapmodel = game::exe::var::text::mapmodel;   // "mapmodel"
constexpr u32 kText_pf43_mvfm = game::exe::var::text::pf43_mvfm;   // "pf43.mvfm"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline float& g_E08890 = global<float>(game::exe::var::data::mapOriginX);
inline float& g_E08894 = global<float>(game::exe::var::data::mapOriginY);
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline u32& g_E188D8 = global<u32>(game::exe::var::playerObject);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<Object_43>& g_F8D394 = global<Ref<Object_43>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<s32>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return callVia<GeneratedModel*>(k3_00B74EB0, game::exe::fn::menu::allocateNode, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return callVia<GeneratedModel*>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 UnitPickRows_GetValue(Word self, Word a1) { return callVia<s32>(k3_00521F10, game::exe::fn::unitPickRows::getValue, self, {a1}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline s32 function_535110(Word self) { return callVia<s32>(k3_00535110, game::exe::fn::other::fn_535110, self); }
inline Object_36* Material_CreateForEffectName(Word self) { return callVia<Object_36*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
inline s32 HudMapIconArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_0059E690, game::exe::fn::hud::BSP_HudMapIconArray_Reserve, self, {a1}); }
inline Material* GeneratedModel_FindMaterialByEffectName(Word self, Word edx_) { return callRegistersVia<Material*>(k3_005A07B0, game::exe::fn::render::BSP_GeneratedModel_FindMaterialByEffectName, self, edx_); }
inline Object_20* function_5A1800(Word self, Word a1, Word a2) { return callVia<Object_20*>(k3_005A1800, game::exe::fn::menu::fn_5A1800, self, {a1, a2}); }
inline s32 HudMapIcon_ReleaseWidgets(Word self, Word a1) { return callVia<s32>(k3_005A1C60, game::exe::fn::hud::BSP_HudMapIcon_ReleaseWidgets, self, {a1}); }
inline Object_17* HudMapScreen_FindUnitIcon(Word self, Word a1) { return callVia<Object_17*>(k3_005A22D0, game::exe::fn::hud::BSP_HudMapScreen_FindUnitIcon, self, {a1}); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return callVia<bool>(k3_007788B0, game::exe::fn::unit::isFormationFollower, self, {Word(a)...}); }
inline bool SzurkeNyil_ContainsUnit(Word self, Word a1) { return callVia<bool>(k3_008DDF90, game::exe::fn::hud::isTarget, self, {a1}); }
}
}
