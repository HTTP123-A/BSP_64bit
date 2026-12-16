// xnetwork76cd20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76cd20e_types.h"

namespace game::xnetwork76cd20e {
constexpr u32 kTable_SessionMessage77 = 0xD02CB8;   // table of functions
constexpr u32 kText_LOFING_myplayer_d_msgplayer_d = 0xD03910;   // "**LOFING: myplayer:%d  msgplayer:%d **"
constexpr u32 kText_MMultiPlayer_ServerSendSceneScoring = 0xD03938;   // "__MMultiPlayer::ServerSendSceneScoring()"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_16>& g_E198AC = global<Ref<Object_16>>(0xE198AC);
inline Ref<Object_6>& g_E198C4 = global<Ref<Object_6>>(0xE198C4);
inline Ref<Object_24>& g_F8A2FC = global<Ref<Object_24>>(0xF8A2FC);
namespace exe {
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadQword(Word self, Word a1) { return callVia<s32>(k3_00428E90, 0x428E90, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteQword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429180, 0x429180, self, {a1, a2}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, 0x429AC0, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return call<s32>(0x429F20, self, {a1}); }
template <class... A> s32 FormatString256(A... a) { return call<s32>(0x4B8490, 0, {Word(a)...}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, 0x4D7920, self, {a1}); }
inline s32 Game_ShowGameClosed(Word self, Word a1) { return callVia<s32>(k3_004D7D50, 0x4D7D50, self, {a1}); }
inline s32 HudCounters_ApplyCounterRecord(Word self, Word ebx_, Word a1) { return callWith<s32>(0x52CF60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, 0x7848F0, self); }
inline s32 SessionTransport_KickPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784B10, 0x784B10, self, {a1, a2}); }
inline s32 SmoothedRemainderTriplet_Update(Word self, Word a1, Word a2) { return callVia<s32>(k3_007862C0, 0x7862C0, self, {a1, a2}); }
inline s32 function_905370() { return call<s32>(0x905370, 0); }
inline s32 MissionScoreRecord_SendSync(Word self) { return call<s32>(0x90ABB0, self); }
}
}
