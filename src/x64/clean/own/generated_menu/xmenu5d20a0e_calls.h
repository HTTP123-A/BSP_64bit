// xmenu5d20a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5d20a0e_types.h"

namespace game::xmenu5d20a0e {
constexpr u32 kFunction_4322C0 = game::exe::fn::shared::fn_4322C0;
constexpr u32 kFunction_FrontEnd_ReadActions_4C_4D_4A = game::exe::fn::other::BSP_FrontEnd_ReadActions_4C_4D_4A;
constexpr u32 kFunction_NativeStringVector_DestroyStorage = game::exe::fn::other::BSP_NativeStringVector_DestroyStorage;
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_BriefingScreen_ = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_MultiErrorScreen = game::exe::var::rdata::rdata_CF1BC0;   // table of functions
constexpr u32 kText_Accept_Text = game::exe::var::text::Accept_Text;   // "Accept_Text"
constexpr u32 kText_FE_multi_cablelost_live = game::exe::var::text::FE_multi_cablelost_live;   // "FE.multi_cablelost_live"
constexpr u32 kText_FE_multi_conlost = game::exe::var::text::FE_multi_conlost;   // "FE.multi_conlost"
constexpr u32 kText_FE_multi_connerr = game::exe::var::text::FE_multi_connerr;   // "FE.multi_connerr"
constexpr u32 kText_FE_multi_connerr_dlcfail = game::exe::var::text::FE_multi_connerr_dlcfail;   // "FE.multi_connerr_dlcfail|."
constexpr u32 kText_FE_multi_connerr_full = game::exe::var::text::FE_multi_connerr_full;   // "FE.multi_connerr_full"
constexpr u32 kText_FE_multi_connerr_publicfull = game::exe::var::text::FE_multi_connerr_publicfull;   // "FE.multi_connerr_publicfull"
constexpr u32 kText_FE_multi_connerr_ranknotfit = game::exe::var::text::FE_multi_connerr_ranknotfit;   // "FE.multi_connerr_ranknotfit"
constexpr u32 kText_FE_multi_sessoff = game::exe::var::text::FE_multi_sessoff;   // "FE.multi_sessoff"
constexpr u32 kText_FE_multi_terminated = game::exe::var::text::FE_multi_terminated;   // "FE.multi_terminated"
constexpr u32 kText_FE_pc_multi_liveerror = game::exe::var::text::FE_pc_multi_liveerror;   // "FE_pc.multi_liveerror"
constexpr u32 kText_FE_pc_multi_liveerrorduplicate = game::exe::var::text::FE_pc_multi_liveerrorduplicate;   // "FE_pc.multi_liveerrorduplicate"
constexpr u32 kText_MessageLower_Text = game::exe::var::text::MessageLower_Text;   // "MessageLower_Text"
constexpr u32 kText_Message_Text = game::exe::var::text::Message_Text;   // "Message_Text"
constexpr u32 kText_MultiError = game::exe::var::text::MultiError;   // "_MultiError"
constexpr u32 kText_No_Text = game::exe::var::text::No_Text;   // "No_Text"
constexpr u32 kText_Options_Listbox = game::exe::var::text::Options_Listbox;   // "Options_Listbox"
constexpr u32 kText_P = game::exe::var::rdata::rdata_CF1BE0;   // "P/]"
constexpr u32 kText_Yes_Text = game::exe::var::text::Yes_Text;   // "Yes_Text"
constexpr u32 kText_dialog_BG_FrameBox = game::exe::var::text::dialog_BG_FrameBox;   // "dialog_BG_FrameBox"
constexpr u32 kText_globals_accept = game::exe::var::text::globals_accept;   // "globals.accept"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_dialog_accept = game::exe::var::text::globals_dialog_accept;   // "globals.dialog_accept"
constexpr u32 kText_globals_dialog_back = game::exe::var::text::globals_dialog_back;   // "globals.dialog_back"
constexpr u32 kText_globals_dialog_marketplace_pc = game::exe::var::text::globals_dialog_marketplace_pc;   // "globals.dialog_marketplace_pc"
constexpr u32 kText_globals_dialog_no = game::exe::var::text::globals_dialog_no;   // "globals.dialog_no"
constexpr u32 kText_globals_dialog_yes = game::exe::var::text::globals_dialog_yes;   // "globals.dialog_yes"
constexpr u32 kText_globals_marketplace_pc = game::exe::var::text::globals_marketplace_pc;   // "globals.marketplace_pc"
constexpr u32 kText_globals_no = game::exe::var::text::globals_no;   // "globals.no"
constexpr u32 kText_globals_yes = game::exe::var::text::globals_yes;   // "globals.yes"
constexpr u32 kText_ingame_multi_gameclosed_xbox = game::exe::var::text::ingame_multi_gameclosed_xbox;   // "ingame.multi_gameclosed_xbox"
constexpr u32 kText_ingame_multi_kicked = game::exe::var::text::ingame_multi_kicked;   // "ingame.multi_kicked"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CF1BF4;   // "@/]"
inline s32& g_E08898 = global<s32>(game::exe::var::menu::errorExitValue);
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline Ref<FrontEndScreen>& g_E1930C = global<Ref<FrontEndScreen>>(game::exe::var::helpBar);
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
inline Ref<Object_19>& g_F8A2FC = global<Ref<Object_19>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline GuiWidget* function_A4D446(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<GuiWidget*>(k3_00A4D446, game::exe::fn::menu::fn_A4D446, 0, {a1, a2, a3, a4, a5}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_SetInputFilter(Word self, Word a1) { return callVia<s32>(k3_00A9AC70, game::exe::fn::camera::BSP_GuiListbox_SetInputFilter, self, {a1}); }
inline s32 GuiListbox_ClearItems(Word self) { return callVia<s32>(k3_00A9BF90, game::exe::fn::hud::BSP_GuiListbox_ClearItems, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline s32 GuiManager_ResetScreens(Word self) { return callVia<s32>(k3_00AA0F70, game::exe::fn::guiManager::resetScreens, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline float* GuiWidget_GetSize(Word self) { return callVia<float*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline s32 GuiWidget_SetLocalX(Word self, Word a1) { return callVia<s32>(k3_00AA78D0, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, self, {a1}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SubmitUtf16(Word self, Word a1) { return callVia<s32>(k3_00AB6AB0, game::exe::fn::hud::BSP_GuiText_SubmitUtf16, self, {a1}); }
inline s32 TextContext_ClearGlyphChildren(Word self) { return callVia<s32>(k3_00AB80C0, game::exe::fn::menu::removeButtons, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 STL_inst(Word self) { return callVia<s32>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline Object_11* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<Object_11*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 WideString_Destruct(Word self) { return callVia<s32>(k3_00436430, game::exe::fn::other::BSP_WideString_Destruct, self); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return callVia<s32>(k3_004C5E60, game::exe::fn::other::BSP_WideString_ConstructFromCString, self, {a1}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline u8* Game_TogglePauseMenu(Word self) { return callVia<u8*>(k3_004DB030, game::exe::fn::hud::BSP_Game_TogglePauseMenu, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline String* NativeString_ConstructByte(Word self, Word a1) { return callVia<String*>(k3_00531030, game::exe::fn::other::BSP_NativeString_ConstructByte, self, {a1}); }
inline s32 TextContext_SetGlyphReference(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00531130, game::exe::fn::hud::BSP_TextContext_SetGlyphReference, self, {a1, a2, a3}); }
inline s32 WideString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_005CF570, game::exe::fn::other::BSP_WideString_Concat, self, {a1, a2}); }
inline s32 MultiErrorScreen_Dismiss() { return callVia<s32>(k3_005D2010, game::exe::fn::other::BSP_MultiErrorScreen_Dismiss, 0); }
inline s32 MultiErrorScreen_LayoutButtons(Word self) { return callVia<s32>(k3_005D20A0, game::exe::fn::other::BSP_MultiErrorScreen_LayoutButtons, self); }
inline s32 MultiErrorScreen_ShowMessage(Word self) { return callVia<s32>(k3_005D24F0, game::exe::fn::multiErrorScreen::showMessage, self); }
inline GuiWidget* Session_SetMode(Word self, Word a1) { return callVia<GuiWidget*>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
}
}
