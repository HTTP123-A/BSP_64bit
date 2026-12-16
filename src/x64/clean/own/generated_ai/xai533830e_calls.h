// xai533830e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai533830e_types.h"

namespace game::xai533830e {
constexpr u32 kText_FormationGuikvad = 0xCED5B8;   // "FormationGuikvad"
constexpr u32 kText_MeshQuad = 0xCED5AC;   // "MeshQuad"
constexpr u32 kText_cCirclePosition = 0xCED564;   // "cCirclePosition"
constexpr u32 kText_cCircleRadiusSquared = 0xCED574;   // "cCircleRadiusSquared"
constexpr u32 kText_formation_gui_mshd = 0xCED58C;   // "formation_gui.mshd"
constexpr u32 kText_pf43_mvfm = 0xCED5A0;   // "pf43.mvfm"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline Ref<Object_10>& g_E188D8 = global<Ref<Object_10>>(0xE188D8);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline Ref<InGameInterface>& g_F8BBF4 = global<Ref<InGameInterface>>(0xF8BBF4);
inline Ref<Object_42>& g_F8D394 = global<Ref<Object_42>>(0xF8D394);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiManager_SetCursorPosition(Word self, Word a1, Word a2) { return call<s32>(0xAA1FA0, self, {a1, a2}); }
inline Object_26* Material_GetDiffuseColor(Word self, Word a1) { return call<Object_26*>(0xB179F0, self, {a1}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B00, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline GeneratedModel* MeshObject_AllocationContextEntry() { return call<GeneratedModel*>(0xB73B60, 0); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return call<GeneratedModel*>(0xB74EB0, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return call<GeneratedModel*>(0xB75030, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<s32>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
template <class... A> s32 HudFormationScreen_IssueMoveToMarker(Word self, A... a) { return callVia<s32>(k3_00535B20, 0x535B20, self, {Word(a)...}); }
inline s32 InGameInterface_SetShipInputContexts() { return callVia<s32>(k3_00689FA0, 0x689FA0, 0); }
inline s32 InGameInterface_SetSubmarineInputContexts() { return callVia<s32>(k3_00689FC0, 0x689FC0, 0); }
inline s32 InGameInterface_SetTorpedoBoatInputContexts() { return call<s32>(0x689FE0, 0); }
inline s32 InGameInterface_LeaveUnitRequestLevel(Word self) { return callVia<s32>(k3_0068AB30, 0x68AB30, self); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, 0x68AB80, self, {a1, a2}); }
inline Object_15* UnitGroup_MemberRecordAt(Word self, Word a1) { return callVia<Object_15*>(k3_0070D070, 0x70D070, self, {a1}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
}
}
