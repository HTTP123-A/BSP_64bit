// xmenu51aa70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu51aa70e_types.h"

namespace game::xmenu51aa70e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_HudBinocularsScreen = game::exe::vtable::HudBinocularsScreen;   // table of functions
constexpr u32 kTable_HudBinocularsScreen_ = game::exe::vtable::HudBinocularsScreen2;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FE_briefing_grid = game::exe::var::text::FE_briefing_grid;   // "FE_briefing_grid"
constexpr u32 kText_FE_briefing_listbox = game::exe::var::text::FE_briefing_listbox;   // "FE_briefing_listbox"
constexpr u32 kText_GUI_binoculars = game::exe::var::text::GUI_binoculars;   // "GUI_binoculars"
constexpr u32 kText_MainListbox_Text = game::exe::var::text::MainListbox_Text;   // "MainListbox_Text"
constexpr u32 kText_Main_Listbox = game::exe::var::text::Main_Listbox;   // "Main_Listbox"
constexpr u32 kText_Tavcso_Model = game::exe::var::text::Tavcso_Model;   // "Tavcso_Model"
constexpr u32 kText_Text = game::exe::var::text::Text;   // "Text"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_E19AAC = global<s32>(game::exe::var::data::data_E19AAC);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline GuiListbox* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiListbox*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiListbox*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline Object_8* GuiWidget_FindChildByNameSuffix(Word self, Word a1) { return callVia<Object_8*>(k3_00AAA2B0, game::exe::fn::hud::BSP_GuiWidget_FindChildByNameSuffix, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 function_51A520(Word self) { return callVia<s32>(k3_0051A520, game::exe::fn::other::fn_51A520, self); }
inline s32 BriefingScreen_CountPages(Word self) { return callVia<s32>(k3_0051A590, game::exe::fn::other::BSP_BriefingScreen_CountPages, self); }
inline s32 function_51AEB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0051AEB0, game::exe::fn::other::fn_51AEB0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_51BA70() { return callVia<s32>(k3_0051BA70, game::exe::fn::menu::fn_51BA70, 0); }
inline s32 BriefingScreen_LoadObjectivePages(Word self) { return callVia<s32>(k3_0051DDA0, game::exe::fn::script::BSP_BriefingScreen_LoadObjectivePages, self); }
inline s32 HudBinoculars_ApplyFov(Word self) { return callVia<s32>(k3_0051E6E0, game::exe::fn::hud::BSP_HudBinoculars_ApplyFov, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 FrontEnd_ReadAction55(Word self) { return callVia<s32>(k3_00696450, game::exe::fn::other::BSP_FrontEnd_ReadAction55, self); }
inline s32 UnitDebugInspector_Construct(Word self) { return callVia<s32>(k3_006FB920, game::exe::fn::other::BSP_UnitDebugInspector_Construct, self); }
}
}
