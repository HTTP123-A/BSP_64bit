// xnetwork76ba80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76ba80e_types.h"

namespace game::xnetwork76ba80e {
constexpr u32 kTable_Session = 0xD0300C;   // table of functions
constexpr u32 kTable_SessionMessage11 = 0xD0314C;   // table of functions
constexpr u32 kTable_SessionMessage23 = 0xD030E8;   // table of functions
constexpr u32 kTable_SessionMessage28 = 0xD030AC;   // table of functions
constexpr u32 kTable_SessionMessage40 = 0xD03264;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_6>& g_F89A54 = global<Ref<Object_6>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_5>& g_F89AA8 = global<Ref<Object_5>>(0xF89AA8);
namespace exe {
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionTransport_TickCountdown(Word self, Word a1) { return callVia<s32>(k3_00782840, 0x782840, self, {a1}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
inline s32 SessionTransport_BroadcastMessage(Word self, Word a1) { return callVia<s32>(k3_00784830, 0x784830, self, {a1}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, 0x7848F0, self); }
inline s32 PlayerRecord_StampVoiceTime(Word self, Word a1) { return callVia<s32>(k3_007F7490, 0x7F7490, self, {a1}); }
}
}
