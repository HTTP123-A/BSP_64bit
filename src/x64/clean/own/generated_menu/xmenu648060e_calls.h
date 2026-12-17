// xmenu648060e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu648060e_types.h"

namespace game::xmenu648060e {
constexpr u32 kFunction_RefCountedHandle_InitializeSlot = game::exe::fn::app::BSP_RefCountedHandle_InitializeSlot;
constexpr u32 kFunction_RefCountedHandle_Release = game::exe::fn::other::BSP_RefCountedHandle_Release;
constexpr u32 kTable_HudPeriscopeScreen = game::exe::vtable::HudPeriscopeScreen;   // table of functions
constexpr u32 kTable_HudPeriscopeScreen_ = game::exe::vtable::HudPeriscopeScreen2;   // table of functions
constexpr u32 kTable_LandStateObserverVector = game::exe::var::rdata::rdata_CF5C94;   // table of functions
constexpr u32 kTable_Unknown = game::exe::var::rdata::rdata_CF5E30;   // table of functions
constexpr u32 kText_Periscope_Model = game::exe::var::text::Periscope_Model;   // "Periscope_Model"
constexpr u32 kText_Tavcso_Model = game::exe::var::text::Tavcso_Model;   // "Tavcso_Model"
constexpr u32 kText_fe = game::exe::var::text::fe;   // "fe/"
constexpr u32 kText_gui = game::exe::var::text::gui;   // "gui/"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_E188D8 = global<s32>(game::exe::var::playerObject);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(game::exe::var::view);
inline Ref<AwardTable>& g_E19900 = global<Ref<AwardTable>>(game::exe::var::mission::awards);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline Object_25* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<Object_25*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline InGameHudTicker* GuiTimedEntry_GetOrCreate(Word self, Word ebx_, Word a1) { return callWith<InGameHudTicker*>(game::exe::fn::hud::BSP_GuiTimedEntry_GetOrCreate, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 GUI_SetStateTexture(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB44B0, game::exe::fn::render::BSP_GUI_SetStateTexture, self, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 InGameHudTicker_SetRange(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AC2F20, game::exe::fn::hud::BSP_InGameHudTicker_SetRange, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 String_ReplaceSubstrings(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CAD40, game::exe::fn::other::BSP_String_ReplaceSubstrings, self, {a1, a2, a3}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 Game_SetViewFov(Word self, Word a1, Word a2) { return callVia<s32>(k3_004DC940, game::exe::fn::session::setUnitView, self, {a1, a2}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 HudScreen2E_SetViewCentre(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005454B0, game::exe::fn::weaponGroups::centre, self, {a1, a2, a3}); }
inline s32 HudWeaponGroupScreen_Release(Word self) { return callVia<s32>(k3_005470C0, game::exe::fn::weaponGroups::release, self); }
inline s32 InGameHudRootScreen_GetSelectedListUnit(Word self) { return callVia<s32>(k3_00644A60, game::exe::fn::hud::BSP_InGameHudRootScreen_GetSelectedListUnit, self); }
inline s32 InGameHudRoot_SetControlledUnit(Word self, Word a1) { return callVia<s32>(k3_00645600, game::exe::fn::hud::BSP_InGameHudRoot_SetControlledUnit, self, {a1}); }
inline s32 InGameHudRootScreen_ClampSelection(Word self) { return callVia<s32>(k3_00645710, game::exe::fn::hud::BSP_InGameHudRootScreen_ClampSelection, self); }
inline s32 NativeStringPair_DestroyStorage(Word self) { return callVia<s32>(k3_00645FC0, game::exe::fn::other::BSP_NativeStringPair_DestroyStorage_00645FC0, self); }
inline s32 InGameHudRoot_PushControlledUnitInterface() { return callVia<s32>(k3_00647040, game::exe::fn::hud::BSP_InGameHudRoot_PushControlledUnitInterface, 0); }
inline s32 STL_Vector_Erase(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00647CA0, game::exe::fn::other::STL_Vector_Erase_00647CA0, self, {a1, a2, a3}); }
inline s32 InGameHudRootScreen_RebuildUnitLists(Word self) { return callVia<s32>(k3_00648290, game::exe::fn::hud::BSP_InGameHudRootScreen_RebuildUnitLists, self); }
inline s32 function_648A20(Word self, Word a1) { return callVia<s32>(k3_00648A20, game::exe::fn::other::fn_648A20, self, {a1}); }
inline s32 HudPeriscopeScreen_AttachUnit(Word self) { return callVia<s32>(k3_00650210, game::exe::fn::ships::BSP_HudPeriscopeScreen_AttachUnit, self); }
inline s32 HudPeriscopeScreen_DetachUnit(Word self) { return callVia<s32>(k3_006506E0, game::exe::fn::periscope::releaseUnit, self); }
inline s32 HudUnitView_EnsureSubmarineCamera(Word self) { return callVia<s32>(k3_00651370, game::exe::fn::ships::BSP_HudUnitView_EnsureSubmarineCamera, self); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline String* AwardTable_CopyRecordBuffer14(Word self, Word a1, Word a2) { return callVia<String*>(k3_006B9F70, game::exe::fn::other::BSP_AwardTable_CopyRecordBuffer14, self, {a1, a2}); }
inline String* AwardTable_CopyRecordBuffer00(Word self, Word a1, Word a2) { return callVia<String*>(k3_006B9FD0, game::exe::fn::other::BSP_AwardTable_CopyRecordBuffer00, self, {a1, a2}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
}
}
