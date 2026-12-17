// xmenu4fc8c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4fc8c0e_types.h"

namespace game::xmenu4fc8c0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_TacticalLibraryPreviewModel = game::exe::var::rdata::previewVtable;   // table of functions
constexpr u32 kText_FE_easy = game::exe::var::text::FE_easy;   // "FE.easy"
constexpr u32 kText_FE_hard = game::exe::var::text::FE_hard;   // "FE.hard"
constexpr u32 kText_FE_main_difficulty_title = game::exe::var::text::FE_main_difficulty_title;   // "FE.main_difficulty_title"
constexpr u32 kText_FE_normal = game::exe::var::text::FE_normal;   // "FE.normal"
constexpr u32 kText_FE_play = game::exe::var::text::FE_play;   // "FE.play"
constexpr u32 kText_FE_taclib_unlocks_title = game::exe::var::text::FE_taclib_unlocks_title;   // "FE.taclib_unlocks_title"
constexpr u32 kText_MenuItem_Text = game::exe::var::text::MenuItem_Text;   // "MenuItem_Text"
constexpr u32 kText_NumUnits_Text = game::exe::var::text::NumUnits_Text;   // "NumUnits_Text"
constexpr u32 kText_globals_2dview = game::exe::var::text::globals_2dview;   // "globals.2dview"
constexpr u32 kText_globals_3dview = game::exe::var::text::globals_3dview;   // "globals.3dview"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_change = game::exe::var::text::globals_change;   // "globals.change"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = game::exe::var::text::globals_scroll_menu;   // "globals.scroll_menu"
constexpr u32 kText_globals_select = game::exe::var::text::globals_select;   // "globals.select"
constexpr u32 kText_s = game::exe::var::rdata::rdata_CEB484;   // "%s"
inline s32* const table_E084F0 = &global<s32>(game::exe::var::data::data_E084F0);
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline Ref<MoviePlayer>& g_E18D48 = global<Ref<MoviePlayer>>(game::exe::var::moviePlayer);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline Ref<Object_3>& g_E198AC = global<Ref<Object_3>>(game::exe::var::menus::main);
namespace exe {
inline s32 SoundStream_RequestFadeIn(Word self) { return callVia<s32>(k3_00A85C20, game::exe::fn::files::BSP_SoundStream_RequestFadeIn, self); }
inline s32 SoundStream_Start(Word self, Word a1) { return callVia<s32>(k3_00A867B0, game::exe::fn::files::BSP_SoundStream_Start, self, {a1}); }
inline Object_10* STL_inst(Word self, Word a1) { return callVia<Object_10*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline Object_2* function_A9CA00(Word self) { return callVia<Object_2*>(k3_00A9CA00, game::exe::fn::other::fn_A9CA00, self); }
inline s32 GuiListbox_ScrollBy(Word self, Word a1) { return callVia<s32>(k3_00A9CC50, game::exe::fn::hud::BSP_GuiListbox_ScrollBy, self, {a1}); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CF30, game::exe::fn::render::BSP_GuiListbox_ResetHighlight, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 AwardIndexList_DestroyActualStorage(Word self) { return callVia<s32>(k3_00487110, game::exe::fn::other::BSP_AwardIndexList_DestroyActualStorage, self); }
inline s32 MoviePlayer_Stop(Word self) { return callVia<s32>(k3_004F8AC0, game::exe::fn::other::BSP_MoviePlayer_Stop, self); }
inline s32 TacticalLibrary_FindEntryById(Word self, Word a1) { return callVia<s32>(k3_004FB090, game::exe::fn::other::BSP_TacticalLibrary_FindEntryById, self, {a1}); }
inline s32 VehicleClassLua_GetNameOrNoUnlock(Word a1, Word a2) { return callVia<s32>(k3_004FDA50, game::exe::fn::script::BSP_VehicleClassLua_GetNameOrNoUnlock, 0, {a1, a2}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
}
}
