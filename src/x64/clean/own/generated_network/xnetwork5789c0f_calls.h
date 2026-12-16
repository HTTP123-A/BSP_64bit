// xnetwork5789c0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5789c0f_types.h"

namespace game::xnetwork5789c0f {
constexpr u32 kText_Connection_Group = 0xCEF170;   // "Connection_Group"
constexpr u32 kText_mode_Text = 0xCEF194;   // "mode_Text"
constexpr u32 kText_players_Text = 0xCEF184;   // "players_Text"
constexpr u32 kText_server_Text = 0xCEF1A0;   // "server_Text"
inline Ref<Object_18>& g_E188A8 = global<Ref<Object_18>>(0xE188A8);
inline u8& g_E1947C = global<u8>(0xE1947C);
inline u8& g_E1947D = global<u8>(0xE1947D);
inline u8& g_E19480 = global<u8>(0xE19480);
inline u8& g_E19481 = global<u8>(0xE19481);
inline float& g_E19498 = global<float>(0xE19498);
inline float& g_E1949C = global<float>(0xE1949C);
inline float& g_E194A0 = global<float>(0xE194A0);
inline float& g_E194A4 = global<float>(0xE194A4);
inline u8& g_E194A8 = global<u8>(0xE194A8);
inline Ref<Object_21>& g_F8A2FC = global<Ref<Object_21>>(0xF8A2FC);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline GuiWidget* STL_inst_A9BE00(Word self, Word a1) { return call<GuiWidget*>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline Object_20* GuiWidget_GetSize(Word self) { return call<Object_20*>(0xAA6740, self); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xABB000, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 STL_inst(Word self) { return call<s32>(0x425E50, self); }
inline String* NativeString_FromInt(Word self, Word a1) { return call<String*>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 SessionRecord_Reset(Word self) { return callVia<s32>(k3_005707A0, 0x5707A0, self); }
inline s32 SessionBrowserRow_Create(Word a1, Word a2) { return call<s32>(0x571EA0, 0, {a1, a2}); }
inline s32 SessionRecord_Swap(Word self, Word edx_) { return callRegistersVia<s32>(k3_005725A0, 0x5725A0, self, edx_); }
inline s32* function_5732C0(Word self, Word a1) { return callVia<s32*>(k3_005732C0, 0x5732C0, self, {a1}); }
inline s32 function_573490(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00573490, 0x573490, self, {a1, a2, a3, a4, a5}); }
inline s32 function_573C90(Word self) { return callVia<s32>(k3_00573C90, 0x573C90, self); }
inline s32 TMPL_SessionRecord_IntroSortLoop(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x574A50, self, edx_, {a1, a2}); }
inline s32 function_575150(Word self, Word a1) { return call<s32>(0x575150, self, {a1}); }
inline s32 function_575E80(Word self, Word a1) { return callVia<s32>(k3_00575E80, 0x575E80, self, {a1}); }
inline s32 MultiLobbyOptionRegistry_GetSingleton(Word self) { return call<s32>(0x576B10, self); }
inline bool MultiSessionBrowserScreen_RecordPassesFilters(Word self, Word a1) { return call<bool>(0x576BE0, self, {a1}); }
inline s32 MultiSessionBrowserScreen_RefreshRowDetails(Word self) { return call<s32>(0x577650, self); }
inline s32 SessionBrowserRow_SetConnectionIcons(Word self, Word edx_) { return callRegistersVia<s32>(k3_00578320, 0x578320, self, edx_); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
}
}
