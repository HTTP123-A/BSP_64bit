// xnetwork5cb8b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5cb8b0e_types.h"

namespace game::xnetwork5cb8b0e {
constexpr u32 kTable_MultiChatScreen = game::exe::var::rdata::rdata_CF19C0;   // table of functions
constexpr u32 kTable_MultiChatScreen_ = game::exe::var::rdata::rdata_CF1998;   // table of functions
constexpr u32 kText_Chat = game::exe::var::text::Chat;   // "_Chat"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CF1A80;   // ": "
inline u8& g_E12F34 = global<u8>(game::exe::var::data::textCursorOff);
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
namespace exe {
inline s32 TextListenerBase_Destroy(Word self) { return callVia<s32>(k3_00A97140, game::exe::fn::hud::BSP_TextListenerBase_Destroy, self); }
inline s32 TextListenerBase_Construct(Word self) { return callVia<s32>(k3_00A97260, game::exe::fn::hud::BSP_TextListenerBase_Construct, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetCursorMode(Word self, Word a1) { return callVia<s32>(k3_00AB95F0, game::exe::fn::guiText::setCursorMode, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 GlobalConfig_GetSingleton(Word self) { return callVia<s32>(k3_00432650, game::exe::fn::score::settings, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline Object_10* function_5CEE20() { return callVia<Object_10*>(k3_005CEE20, game::exe::fn::other::fn_5CEE20, 0); }
inline Object_11* function_5CEE40() { return callVia<Object_11*>(k3_005CEE40, game::exe::fn::other::fn_5CEE40, 0); }
inline s32 STL_ChatOverlayList_DestroyNodeValue(Word self) { return callVia<s32>(k3_005CF0F0, game::exe::fn::other::STL_ChatOverlayList_DestroyNodeValue, self); }
inline s32 STL_ChatHistoryList_DestroyNodeValue(Word self) { return callVia<s32>(k3_005CF180, game::exe::fn::other::STL_ChatHistoryList_DestroyNodeValue, self); }
inline s32 function_5CF910(Word self) { return callVia<s32>(k3_005CF910, game::exe::fn::network::fn_5CF910, self); }
inline s32 function_5CF950(Word self) { return callVia<s32>(k3_005CF950, game::exe::fn::network::fn_5CF950, self); }
inline s32 MultiChatScreen_ClearLogs(Word self) { return callVia<s32>(k3_005CFB80, game::exe::fn::other::BSP_MultiChatScreen_ClearLogs, self); }
inline s32 GuiText_FitRangeToOneLine(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0067D940, game::exe::fn::hud::BSP_GuiText_FitRangeToOneLine, self, edx_, {a1, a2}); }
inline s32 Session_SendChat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00772170, game::exe::fn::network::BSP_Session_SendChat, self, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
