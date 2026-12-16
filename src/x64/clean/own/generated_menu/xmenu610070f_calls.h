// xmenu610070f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu610070f_types.h"

namespace game::xmenu610070f {
constexpr u32 kText_FE_multi_lobby_normalai = 0xCF4BFC;   // "FE.multi_lobby_normalai"
constexpr u32 kText_Player_clan_Text = 0xCF4BD4;   // "Player_clan_Text"
constexpr u32 kText_Player_name_Text = 0xCF4BE8;   // "Player_name_Text"
constexpr u32 kText_Player_point_Text = 0xCF4B24;   // "Player_point_Text"
constexpr u32 kText_USN_Icon = 0xCF4B0C;   // "USN_Icon"
constexpr u32 kText_USN_Text = 0xCF4C28;   // "USN_Text"
constexpr u32 kText_USN_point_Text = 0xCF4AFC;   // "USN_point_Text"
constexpr u32 kText_globals_newplayer = 0xCEF794;   // "globals.newplayer"
constexpr u32 kText_ingame_score_jap = 0xCF4BC0;   // "ingame.score_jap"
constexpr u32 kText_ingame_score_usa = 0xCF4C14;   // "ingame.score_usa"
inline s32* const table_E08940 = &global<s32>(0xE08940);
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
namespace exe {
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_SelectRow(Word self, Word a1) { return call<s32>(0xA9C740, self, {a1}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<s32>(0xBD1120, self, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 HudScoreRow_Destroy(Word self) { return call<s32>(0x60DE10, self); }
inline s32 STL_HudScoreRowVector_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x60F960, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_HudScoreRowVector_PushBack(Word self, Word a1) { return call<s32>(0x60FFC0, self, {a1}); }
}
}
