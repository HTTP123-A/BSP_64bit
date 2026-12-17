// xmenu610070f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu610070f_types.h"

namespace game::xmenu610070f {
constexpr u32 kText_FE_multi_lobby_normalai = game::exe::var::text::FE_multi_lobby_normalai;   // "FE.multi_lobby_normalai"
constexpr u32 kText_Player_clan_Text = game::exe::var::text::Player_clan_Text;   // "Player_clan_Text"
constexpr u32 kText_Player_name_Text = game::exe::var::text::Player_name_Text;   // "Player_name_Text"
constexpr u32 kText_Player_point_Text = game::exe::var::text::Player_point_Text;   // "Player_point_Text"
constexpr u32 kText_USN_Icon = game::exe::var::text::USN_Icon;   // "USN_Icon"
constexpr u32 kText_USN_Text = game::exe::var::text::USN_Text;   // "USN_Text"
constexpr u32 kText_USN_point_Text = game::exe::var::text::USN_point_Text;   // "USN_point_Text"
constexpr u32 kText_globals_newplayer = game::exe::var::text::globals_newplayer;   // "globals.newplayer"
constexpr u32 kText_ingame_score_jap = game::exe::var::text::ingame_score_jap;   // "ingame.score_jap"
constexpr u32 kText_ingame_score_usa = game::exe::var::text::ingame_score_usa;   // "ingame.score_usa"
inline s32* const table_E08940 = &global<s32>(game::exe::var::data::data_E08940);
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
namespace exe {
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_SelectRow(Word self, Word a1) { return callVia<s32>(k3_00A9C740, game::exe::fn::hud::BSP_GuiListbox_SelectRow, self, {a1}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 HudScoreRow_Destroy(Word self) { return callVia<s32>(k3_0060DE10, game::exe::fn::hud::BSP_HudScoreRow_Destroy, self); }
inline s32 STL_HudScoreRowVector_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::hud::STL_HudScoreRowVector_Erase, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_HudScoreRowVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_0060FFC0, game::exe::fn::hud::STL_HudScoreRowVector_PushBack, self, {a1}); }
}
}
