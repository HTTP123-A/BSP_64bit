// xnetwork4c5f10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork4c5f10e_types.h"

namespace game::xnetwork4c5f10e {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_After_GGame_deinit = game::exe::var::text::After_GGame_deinit;   // "After GGame::deinit"
constexpr u32 kText_ONLINE_Update_Stats_Write_Status_code_x = game::exe::var::text::ONLINE_Update_Stats_Write_Status_code_x;   // " - - ONLINE - - Update Stats Write Status code %x and %x"
constexpr u32 kText_ONLINE_WriteStats_kaput = game::exe::var::text::ONLINE_WriteStats_kaput;   // " - - ONLINE - - WriteStats kaput"
constexpr u32 kText_ONLINE_WriteStats_userleft_d = game::exe::var::text::ONLINE_WriteStats_userleft_d;   // " - - ONLINE - - WriteStats userleft %d"
constexpr u32 kText_bL = game::exe::var::text::bL;   // "`bL"
inline Ref<Object_17>& g_E18678 = global<Ref<Object_17>>(game::exe::var::data::data_E18678);
inline Ref<Object_18>& g_E1867C = global<Ref<Object_18>>(game::exe::var::data::data_E1867C);
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(game::exe::var::theGame);
inline Ref<Object_21>& g_E18DB0 = global<Ref<Object_21>>(game::exe::var::data::data_E18DB0);
inline Ref<Object_23>& g_E1930C = global<Ref<Object_23>>(game::exe::var::helpBar);
inline Ref<Object_22>& g_E19698 = global<Ref<Object_22>>(game::exe::var::menu::pleaseWait);
inline Ref<AwardRegistry>& g_E19900 = global<Ref<AwardRegistry>>(game::exe::var::mission::awards);
inline Ref<Object_9>& g_F8A2FC = global<Ref<Object_9>>(game::exe::var::networkSession);
inline Ref<Object_27>& g_F8A304 = global<Ref<Object_27>>(game::exe::var::data::onlineEntry);
namespace exe {
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 function_A4D422(Word a1) { return callVia<s32>(k3_00A4D422, game::exe::fn::network::fn_A4D422, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D42E, game::exe::fn::network::fn_A4D42E, 0, {a1, a2, a3}); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, game::exe::fn::shared::forgetSingleton, self, {a1}); }
inline s32 AllocationStats_LogStartupReport(Word a1) { return callVia<s32>(k3_00BE3FD0, game::exe::fn::other::BSP_AllocationStats_LogStartupReport, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteQword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429180, game::exe::fn::other::BSP_BitCursor_WriteQword, self, {a1, a2}); }
inline s32 GameClassRegistry_ClearGlobals() { return callVia<s32>(k3_004A9AC0, game::exe::fn::other::BSP_GameClassRegistry_ClearGlobals, 0); }
inline s32 OnlineStats_WriteSessionStats(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return callVia<s32>(k3_004C04C0, game::exe::fn::network::BSP_OnlineStats_WriteSessionStats, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 GameSingleton_00f87440_Destroy(Word self) { return callVia<s32>(k3_004C0E40, game::exe::fn::app::BSP_GameSingleton_00f87440_Destroy, self); }
inline s32 Singleton_Destroy(Word self) { return callVia<s32>(k3_004C0EF0, game::exe::fn::app::BSP_Singleton_Destroy_00f8753c, self); }
inline s32 function_4C0FD0(Word self) { return callVia<s32>(k3_004C0FD0, game::exe::fn::network::fn_4C0FD0, self); }
inline Object_5* function_4C1F50() { return callVia<Object_5*>(k3_004C1F50, game::exe::fn::other::fn_4C1F50, 0); }
inline s32 function_4C1F70(Word self) { return callVia<s32>(k3_004C1F70, game::exe::fn::other::fn_4C1F70, self); }
inline s32 function_4C4CC0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C4CC0, game::exe::fn::network::fn_4C4CC0, self, {a1, a2, a3}); }
inline s32 SessionMessageE4_Destruct(Word self) { return callVia<s32>(k3_004C5F10, game::exe::fn::network::BSP_SessionMessageE4_Destruct, self); }
inline s32 WideString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004C8DD0, game::exe::fn::menu::copyWide, self, {a1}); }
inline s32 LocalisedEntry_Assign(Word self, Word a1) { return callVia<s32>(k3_004C9220, game::exe::fn::other::BSP_LocalisedEntry_Assign, self, {a1}); }
inline SessionMessageE4* SessionMessageE4_BuildSessionManager(Word self, Word a1, Word a2) { return callVia<SessionMessageE4*>(k3_004C9780, game::exe::fn::network::BSP_SessionMessageE4_BuildSessionManager, self, {a1, a2}); }
inline s32 function_4CC7A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CC7A0, game::exe::fn::network::fn_4CC7A0, 0, {a1, a2, a3}); }
inline s32 AwardRegistry_DestroyActualStorage(Word self) { return callVia<s32>(k3_006B9380, game::exe::fn::other::BSP_AwardRegistry_DestroyActualStorage, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
}
}
