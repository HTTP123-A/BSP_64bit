// xai533830e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai533830e_types.h"

namespace game::xai533830e {
constexpr u32 kText_FormationGuikvad = game::exe::var::text::FormationGuikvad;   // "FormationGuikvad"
constexpr u32 kText_MeshQuad = game::exe::var::text::MeshQuad;   // "MeshQuad"
constexpr u32 kText_cCirclePosition = game::exe::var::text::cCirclePosition;   // "cCirclePosition"
constexpr u32 kText_cCircleRadiusSquared = game::exe::var::text::cCircleRadiusSquared;   // "cCircleRadiusSquared"
constexpr u32 kText_formation_gui_mshd = game::exe::var::text::formation_gui_mshd;   // "formation_gui.mshd"
constexpr u32 kText_pf43_mvfm = game::exe::var::text::pf43_mvfm;   // "pf43.mvfm"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline Ref<Object_10>& g_E188D8 = global<Ref<Object_10>>(game::exe::var::playerObject);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline Ref<InGameInterface>& g_F8BBF4 = global<Ref<InGameInterface>>(game::exe::var::inputDevices);
inline Ref<Object_42>& g_F8D394 = global<Ref<Object_42>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiManager_SetCursorPosition(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA1FA0, game::exe::fn::hud::BSP_GuiManager_SetCursorPosition, self, {a1, a2}); }
inline Object_26* Material_GetDiffuseColor(Word self, Word a1) { return callVia<Object_26*>(k3_00B179F0, game::exe::fn::menu::materialColour, self, {a1}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B00, game::exe::fn::material::registerFloat2Parameter, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline GeneratedModel* MeshObject_AllocationContextEntry() { return callVia<GeneratedModel*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return callVia<GeneratedModel*>(k3_00B74EB0, game::exe::fn::menu::allocateNode, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return callVia<GeneratedModel*>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
template <class... A> s32 HudFormationScreen_IssueMoveToMarker(Word self, A... a) { return callVia<s32>(k3_00535B20, game::exe::fn::ai::BSP_HudFormationScreen_IssueMoveToMarker, self, {Word(a)...}); }
inline s32 InGameInterface_SetShipInputContexts() { return callVia<s32>(k3_00689FA0, game::exe::fn::ships::BSP_InGameInterface_SetShipInputContexts, 0); }
inline s32 InGameInterface_SetSubmarineInputContexts() { return callVia<s32>(k3_00689FC0, game::exe::fn::ships::BSP_InGameInterface_SetSubmarineInputContexts, 0); }
inline s32 InGameInterface_SetTorpedoBoatInputContexts() { return callVia<s32>(k3_00689FE0, game::exe::fn::weapons::BSP_InGameInterface_SetTorpedoBoatInputContexts, 0); }
inline s32 InGameInterface_LeaveUnitRequestLevel(Word self) { return callVia<s32>(k3_0068AB30, game::exe::fn::hud::stopBeforeLeaving, self); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, game::exe::fn::hud::collapseOverlays, self, {a1, a2}); }
inline Object_15* UnitGroup_MemberRecordAt(Word self, Word a1) { return callVia<Object_15*>(k3_0070D070, game::exe::fn::unitGroup::memberRecordAt, self, {a1}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
}
}
