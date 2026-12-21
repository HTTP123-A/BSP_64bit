// xlayout564f60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout564f60e_types.h"

namespace game::xlayout564f60e {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_FE_error_while_reading_leaderboard = game::exe::var::text::FE_error_while_reading_leaderboard;   // "FE.error_while_reading_leaderboard"
constexpr u32 kText_FE_leaderboards_cantaccess = game::exe::var::text::FE_leaderboards_cantaccess;   // "FE.leaderboards_cantaccess"
constexpr u32 kText_FE_multi_createdroprate = game::exe::var::text::FE_multi_createdroprate;   // "FE.multi_createdroprate"
constexpr u32 kText_FE_multi_createrankmax = game::exe::var::text::FE_multi_createrankmax;   // "FE.multi_createrankmax"
constexpr u32 kText_FE_multi_createrankmin = game::exe::var::text::FE_multi_createrankmin;   // "FE.multi_createrankmin"
constexpr u32 kText_FE_pc_multi_liveerrorduplicate = game::exe::var::text::FE_pc_multi_liveerrorduplicate;   // "FE_pc.multi_liveerrorduplicate"
constexpr u32 kText_FE_toggle_filter = game::exe::var::text::FE_toggle_filter;   // "FE.toggle_filter"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = game::exe::var::text::globals_scroll_menu;   // "globals.scroll_menu"
constexpr u32 kText_globals_showgamercard = game::exe::var::text::globals_showgamercard;   // "globals.showgamercard"
inline s32* const table_E086B4 = &global<s32>(game::exe::var::data::data_E086B4);
inline s32& g_E086C0 = global<s32>(game::exe::var::data::data_E086C0);
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E19430 = global<s32>(game::exe::var::data::filter);
inline Ref<Object_6>& g_E19468 = global<Ref<Object_6>>(game::exe::var::data::data_E19468);
inline s32& g_E1946C = global<s32>(game::exe::var::data::data_E1946C);
inline Ref<Object_8>& g_E19698 = global<Ref<Object_8>>(game::exe::var::menu::pleaseWait);
inline Ref<Object_24>& g_F8A2FC = global<Ref<Object_24>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
}
}
