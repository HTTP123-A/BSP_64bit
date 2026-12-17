// xnetwork5789c0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5789c0f_types.h"

namespace game::xnetwork5789c0f {
constexpr u32 kText_Connection_Group = game::exe::var::text::Connection_Group;   // "Connection_Group"
constexpr u32 kText_mode_Text = game::exe::var::text::mode_Text;   // "mode_Text"
constexpr u32 kText_players_Text = game::exe::var::text::players_Text;   // "players_Text"
constexpr u32 kText_server_Text = game::exe::var::text::server_Text;   // "server_Text"
inline Ref<Object_18>& g_E188A8 = global<Ref<Object_18>>(game::exe::var::theGame);
inline u8& g_E1947C = global<u8>(game::exe::var::data::data_E1947C);
inline u8& g_E1947D = global<u8>(game::exe::var::data::data_E1947D);
inline u8& g_E19480 = global<u8>(game::exe::var::data::data_E19480);
inline u8& g_E19481 = global<u8>(game::exe::var::data::data_E19481);
inline float& g_E19498 = global<float>(game::exe::var::data::data_E19498);
inline float& g_E1949C = global<float>(game::exe::var::data::data_E1949C);
inline float& g_E194A0 = global<float>(game::exe::var::data::data_E194A0);
inline float& g_E194A4 = global<float>(game::exe::var::data::data_E194A4);
inline u8& g_E194A8 = global<u8>(game::exe::var::data::data_E194A8);
inline Ref<Object_21>& g_F8A2FC = global<Ref<Object_21>>(game::exe::var::networkSession);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline GuiWidget* STL_inst_A9BE00(Word self, Word a1) { return callVia<GuiWidget*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline Object_20* GuiWidget_GetSize(Word self) { return callVia<Object_20*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 STL_inst(Word self) { return callVia<s32>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline String* NativeString_FromInt(Word self, Word a1) { return callVia<String*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 SessionRecord_Reset(Word self) { return callVia<s32>(k3_005707A0, game::exe::fn::network::BSP_SessionRecord_Reset, self); }
inline s32 SessionBrowserRow_Create(Word a1, Word a2) { return callVia<s32>(k3_00571EA0, game::exe::fn::network::BSP_SessionBrowserRow_Create, 0, {a1, a2}); }
inline s32 SessionRecord_Swap(Word self, Word edx_) { return callRegistersVia<s32>(k3_005725A0, game::exe::fn::network::BSP_SessionRecord_Swap, self, edx_); }
inline s32* function_5732C0(Word self, Word a1) { return callVia<s32*>(k3_005732C0, game::exe::fn::network::fn_5732C0, self, {a1}); }
inline s32 function_573490(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00573490, game::exe::fn::network::fn_573490, self, {a1, a2, a3, a4, a5}); }
inline s32 function_573C90(Word self) { return callVia<s32>(k3_00573C90, game::exe::fn::network::fn_573C90, self); }
inline s32 TMPL_SessionRecord_IntroSortLoop(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00574A50, game::exe::fn::network::TMPL_SessionRecord_IntroSortLoop_00574a50, self, edx_, {a1, a2}); }
inline s32 function_575150(Word self, Word a1) { return callVia<s32>(k3_00575150, game::exe::fn::other::fn_575150, self, {a1}); }
inline s32 function_575E80(Word self, Word a1) { return callVia<s32>(k3_00575E80, game::exe::fn::network::fn_575E80, self, {a1}); }
inline s32 MultiLobbyOptionRegistry_GetSingleton(Word self) { return callVia<s32>(k3_00576B10, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, self); }
inline bool MultiSessionBrowserScreen_RecordPassesFilters(Word self, Word a1) { return callVia<bool>(k3_00576BE0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_RecordPassesFilter, self, {a1}); }
inline s32 MultiSessionBrowserScreen_RefreshRowDetails(Word self) { return callVia<s32>(k3_00577650, game::exe::fn::network::BSP_MultiSessionBrowserScreen_RefreshRowDetails, self); }
inline s32 SessionBrowserRow_SetConnectionIcons(Word self, Word edx_) { return callRegistersVia<s32>(k3_00578320, game::exe::fn::hud::BSP_SessionBrowserRow_SetConnectionIcons, self, edx_); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
}
}
