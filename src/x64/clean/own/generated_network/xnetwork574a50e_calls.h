// xnetwork574a50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork574a50e_types.h"

namespace game::xnetwork574a50e {
constexpr u32 kTable_MultiLobbyOptionRegistry = game::exe::var::rdata::rdata_CEF164;   // table of functions
constexpr u32 kText_Connection_Group = game::exe::var::text::Connection_Group;   // "Connection_Group"
constexpr u32 kText_FE_unknown_mapname = game::exe::var::text::FE_unknown_mapname;   // "FE.unknown_mapname"
constexpr u32 kText_mode_Text = game::exe::var::text::mode_Text;   // "mode_Text"
constexpr u32 kText_players_Text = game::exe::var::text::players_Text;   // "players_Text"
constexpr u32 kText_server_Text = game::exe::var::text::server_Text;   // "server_Text"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CEF1AC;   // " %"
inline s32& g_E086C0 = global<s32>(game::exe::var::data::data_E086C0);
inline Ref<Object_33>& g_E188A8 = global<Ref<Object_33>>(game::exe::var::theGame);
inline float& g_E19484 = global<float>(game::exe::var::data::data_E19484);
inline float& g_E19488 = global<float>(game::exe::var::data::data_E19488);
inline float& g_E1948C = global<float>(game::exe::var::data::data_E1948C);
inline float& g_E19490 = global<float>(game::exe::var::data::data_E19490);
inline u8& g_E19494 = global<u8>(game::exe::var::data::data_E19494);
inline float& g_E19498 = global<float>(game::exe::var::data::data_E19498);
inline float& g_E1949C = global<float>(game::exe::var::data::data_E1949C);
inline float& g_E194A0 = global<float>(game::exe::var::data::data_E194A0);
inline float& g_E194A4 = global<float>(game::exe::var::data::data_E194A4);
inline u8& g_E194A8 = global<u8>(game::exe::var::data::data_E194A8);
inline Ref<Object_45>& g_E198AC = global<Ref<Object_45>>(game::exe::var::menus::main);
inline Ref<Object_53>& g_F8A2FC = global<Ref<Object_53>>(game::exe::var::networkSession);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline Object_46* NativeString_CopyConstruct(Word self, Word a1) { return callVia<Object_46*>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline String* NativeString_FromInt(Word self, Word a1) { return callVia<String*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return callVia<s32>(k3_00436630, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline s32 function_4F02E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004F02E0, game::exe::fn::other::fn_4F02E0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_566370(Word self, Word a1) { return callVia<s32>(k3_00566370, game::exe::fn::network::fn_566370, self, {a1}); }
inline SessionRecord* function_5663B0(Word self, Word a1) { return callVia<SessionRecord*>(k3_005663B0, game::exe::fn::network::fn_5663B0, self, {a1}); }
inline s32 GuiColour_StaticRed() { return callVia<s32>(k3_00568220, game::exe::fn::hud::BSP_GuiColour_StaticRed, 0); }
inline s32 GuiIcon_SetUvRect(Word self, Word a1) { return callVia<s32>(k3_00568290, game::exe::fn::hud::BSP_GuiIcon_SetUvRect, self, {a1}); }
inline bool SessionRecord_HasRequiredContent(Word self) { return callVia<bool>(k3_00568490, game::exe::fn::network::BSP_SessionRecord_HasRequiredContent, self); }
inline bool function_568F00(Word self, Word a1) { return callVia<bool>(k3_00568F00, game::exe::fn::network::fn_568F00, self, {a1}); }
inline Object_47* function_569FF0(Word self) { return callVia<Object_47*>(k3_00569FF0, game::exe::fn::network::fn_569FF0, self); }
inline Object_7* function_56A2F0() { return callVia<Object_7*>(k3_0056A2F0, game::exe::fn::other::fn_56A2F0, 0); }
inline Object_11* function_56A5A0() { return callVia<Object_11*>(k3_0056A5A0, game::exe::fn::other::fn_56A5A0, 0); }
inline Object_27* function_56A620() { return callVia<Object_27*>(k3_0056A620, game::exe::fn::other::fn_56A620, 0); }
inline Object_28* function_56A670() { return callVia<Object_28*>(k3_0056A670, game::exe::fn::other::fn_56A670, 0); }
inline Object_29* function_56A6C0() { return callVia<Object_29*>(k3_0056A6C0, game::exe::fn::other::fn_56A6C0, 0); }
inline Object_30* function_56A710() { return callVia<Object_30*>(k3_0056A710, game::exe::fn::other::fn_56A710, 0); }
inline s32 function_56AB80(Word self, Word a1) { return callVia<s32>(k3_0056AB80, game::exe::fn::network::fn_56AB80, self, {a1}); }
inline s32 function_56AC70(Word self, Word a1) { return callVia<s32>(k3_0056AC70, game::exe::fn::network::fn_56AC70, self, {a1}); }
inline s32 function_56ACA0(Word self, Word a1) { return callVia<s32>(k3_0056ACA0, game::exe::fn::network::fn_56ACA0, self, {a1}); }
inline Object_42* function_56B8C0(Word self, Word a1, Word a2) { return callVia<Object_42*>(k3_0056B8C0, game::exe::fn::network::fn_56B8C0, self, {a1, a2}); }
inline Object_43* function_56B930(Word self, Word a1, Word a2) { return callVia<Object_43*>(k3_0056B930, game::exe::fn::network::fn_56B930, self, {a1, a2}); }
inline s32 SessionRecord_Construct(Word self) { return callVia<s32>(k3_00571E50, game::exe::fn::network::BSP_SessionRecord_Construct, self); }
inline s32 SessionBrowserRow_Create(Word a1, Word a2) { return callVia<s32>(k3_00571EA0, game::exe::fn::network::BSP_SessionBrowserRow_Create, 0, {a1, a2}); }
inline s32 function_572270(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00572270, game::exe::fn::other::fn_572270, self, {a1, a2, a3, a4, a5}); }
inline s32 function_572400(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00572400, game::exe::fn::other::fn_572400, self, {a1, a2, a3, a4, a5}); }
inline s32 TMPL_SessionRecordHeap_MakeHeap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_005730E0, game::exe::fn::network::TMPL_SessionRecordHeap_MakeHeap_005730e0, self, edx_, {a1, a2, a3}); }
inline s32 SessionRecordVector_Erase(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00573220, game::exe::fn::network::BSP_SessionRecordVector_Erase, self, {a1, a2, a3}); }
inline s32* function_5732C0(Word self, Word a1) { return callVia<s32*>(k3_005732C0, game::exe::fn::network::fn_5732C0, self, {a1}); }
inline s32 function_573340(Word self, Word a1) { return callVia<s32>(k3_00573340, game::exe::fn::other::fn_573340, self, {a1}); }
inline s32 function_573410(Word self, Word a1) { return callVia<s32>(k3_00573410, game::exe::fn::network::fn_573410, self, {a1}); }
inline s32 function_5735B0(Word self, Word a1) { return callVia<s32>(k3_005735B0, game::exe::fn::other::fn_5735B0, self, {a1}); }
inline s32 TMPL_SessionRecord_UnguardedPartition(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_005736A0, game::exe::fn::network::TMPL_SessionRecord_UnguardedPartition_005736a0, self, edx_, {a1, a2}); }
inline s32 TMPL_SessionRecord_InsertionSort(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_005738C0, game::exe::fn::network::TMPL_SessionRecord_InsertionSort_005738c0, self, edx_, {a1}); }
inline s32 TMPL_SessionRecordHeap_SortHeap(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00573FD0, game::exe::fn::network::TMPL_SessionRecordHeap_SortHeap_00573fd0, self, edx_, {a1}); }
inline s32 SessionRecordVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00574550, game::exe::fn::network::BSP_SessionRecordVector_InsertN, self, {a1, a2, a3, a4}); }
inline s32 TMPL_SessionRecord_IntroSortLoop(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00574A50, game::exe::fn::network::TMPL_SessionRecord_IntroSortLoop_00574a50, self, edx_, {a1, a2}); }
inline String* function_574BA0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<String*>(k3_00574BA0, game::exe::fn::network::fn_574BA0, self, {a1, a2, a3, a4}); }
inline s32 function_575940(Word self, Word a1) { return callVia<s32>(k3_00575940, game::exe::fn::network::fn_575940, self, {a1}); }
inline s32 function_5759B0(Word self, Word a1) { return callVia<s32>(k3_005759B0, game::exe::fn::network::fn_5759B0, self, {a1}); }
inline Object_16* function_575A60(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_16*>(k3_00575A60, game::exe::fn::other::fn_575A60, self, {a1, a2, a3, a4}); }
inline Object_20* function_575C20(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_20*>(k3_00575C20, game::exe::fn::other::fn_575C20, self, {a1, a2, a3, a4}); }
inline Object_5* function_575E80(Word self, Word a1) { return callVia<Object_5*>(k3_00575E80, game::exe::fn::network::fn_575E80, self, {a1}); }
inline Object_19* function_575FD0(Word self, Word a1) { return callVia<Object_19*>(k3_00575FD0, game::exe::fn::network::fn_575FD0, self, {a1}); }
inline Object_32* MultiLobbyOptionRegistry_GetSingleton(Word self) { return callVia<Object_32*>(k3_00576B10, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, self); }
}
}
