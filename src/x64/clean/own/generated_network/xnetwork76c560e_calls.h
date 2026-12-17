// xnetwork76c560e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76c560e_types.h"

namespace game::xnetwork76c560e {
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D03070;   // table of functions
constexpr u32 kTable_SessionMessage23 = game::exe::var::rdata::rdata_D030E8;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_Session_ = game::exe::var::rdata::rdata_D030D4;   // table of functions
constexpr u32 kText_UNLOCK_CLASS_received_Player_d_unlock_cl = game::exe::var::text::UNLOCK_CLASS_received_Player_d_unlock_cl;   // "UNLOCK CLASS received: Player %d unlock class %d"
constexpr u32 kText_multi_msg_s_from_tick_d_is_dropped_in_ga = game::exe::var::text::multi_msg_s_from_tick_d_is_dropped_in_ga;   // " multi msg (%s) from tick (%d) is dropped in gamestate (%d) just because"
inline s32* const table_E0AB68 = &global<s32>(game::exe::var::data::data_E0AB68);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_11>& g_E198B4 = global<Ref<Object_11>>(game::exe::var::menus::network);
namespace exe {
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
inline s32 Game_SetLocalPlayerSlot(Word self, Word a1) { return callVia<s32>(k3_004B4740, game::exe::fn::other::BSP_Game_SetLocalPlayerSlot, self, {a1}); }
inline s32 Game_BindParticipantRecordToSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BB630, game::exe::fn::other::BSP_Game_BindParticipantRecordToSlot, self, {a1, a2}); }
inline s32 Game_RestoreMissionParticipantRecord(Word self, Word a1) { return callVia<s32>(k3_004BB660, game::exe::fn::script::BSP_Game_RestoreMissionParticipantRecord, self, {a1}); }
inline s32 MultiGameLobby_OnLocalSlotChanged(Word self) { return callVia<s32>(k3_005D9D60, game::exe::fn::network::BSP_MultiGameLobby_OnLocalSlotChanged, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_SetPlayerReady(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0076CA40, game::exe::fn::network::BSP_Session_SetPlayerReady, self, {a1, a2, a3}); }
inline s32 Session_SetSlotAiEnabled(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076CB90, game::exe::fn::network::BSP_Session_SetSlotAiEnabled, self, {a1, a2}); }
inline s32 Session_SetSlotAiSkillLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076CC40, game::exe::fn::network::BSP_Session_SetSlotAiSkillLevel, self, {a1, a2}); }
inline s32 Session_DispatchQueuedMessage(Word edx_, Word a1) { return callRegistersVia<s32>(k3_00780670, game::exe::fn::network::BSP_Session_DispatchQueuedMessage, 0, edx_, {a1}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
inline s32 SessionTransport_KickPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784B10, game::exe::fn::network::BSP_SessionTransport_KickPeer, self, {a1, a2}); }
}
}
