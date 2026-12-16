// xnetwork76c560e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76c560e_types.h"

namespace game::xnetwork76c560e {
constexpr u32 kTable_Session = 0xD03070;   // table of functions
constexpr u32 kTable_SessionMessage23 = 0xD030E8;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_Session_ = 0xD030D4;   // table of functions
constexpr u32 kText_UNLOCK_CLASS_received_Player_d_unlock_cl = 0xD038DC;   // "UNLOCK CLASS received: Player %d unlock class %d"
constexpr u32 kText_multi_msg_s_from_tick_d_is_dropped_in_ga = 0xD03868;   // " multi msg (%s) from tick (%d) is dropped in gamestate (%d) just because"
inline s32* const table_E0AB68 = &global<s32>(0xE0AB68);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_11>& g_E198B4 = global<Ref<Object_11>>(0xE198B4);
namespace exe {
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
inline s32 Game_SetLocalPlayerSlot(Word self, Word a1) { return callVia<s32>(k3_004B4740, 0x4B4740, self, {a1}); }
inline s32 Game_BindParticipantRecordToSlot(Word self, Word a1, Word a2) { return call<s32>(0x4BB630, self, {a1, a2}); }
inline s32 Game_RestoreMissionParticipantRecord(Word self, Word a1) { return callVia<s32>(k3_004BB660, 0x4BB660, self, {a1}); }
inline s32 MultiGameLobby_OnLocalSlotChanged(Word self) { return callVia<s32>(k3_005D9D60, 0x5D9D60, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_SetPlayerReady(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0076CA40, 0x76CA40, self, {a1, a2, a3}); }
inline s32 Session_SetSlotAiEnabled(Word self, Word a1, Word a2) { return call<s32>(0x76CB90, self, {a1, a2}); }
inline s32 Session_SetSlotAiSkillLevel(Word self, Word a1, Word a2) { return call<s32>(0x76CC40, self, {a1, a2}); }
inline s32 Session_DispatchQueuedMessage(Word edx_, Word a1) { return callRegisters<s32>(0x780670, 0, edx_, {a1}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
inline s32 SessionTransport_KickPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784B10, 0x784B10, self, {a1, a2}); }
}
}
