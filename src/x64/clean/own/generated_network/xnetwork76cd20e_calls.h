// xnetwork76cd20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76cd20e_types.h"

namespace game::xnetwork76cd20e {
constexpr u32 kTable_SessionMessage77 = game::exe::var::rdata::rdata_D02CB8;   // table of functions
constexpr u32 kText_LOFING_myplayer_d_msgplayer_d = game::exe::var::text::LOFING_myplayer_d_msgplayer_d;   // "**LOFING: myplayer:%d  msgplayer:%d **"
constexpr u32 kText_MMultiPlayer_ServerSendSceneScoring = game::exe::var::text::MMultiPlayer_ServerSendSceneScoring;   // "__MMultiPlayer::ServerSendSceneScoring()"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_16>& g_E198AC = global<Ref<Object_16>>(game::exe::var::menus::main);
inline Ref<Object_6>& g_E198C4 = global<Ref<Object_6>>(game::exe::var::view);
inline Ref<Object_24>& g_F8A2FC = global<Ref<Object_24>>(game::exe::var::networkSession);
namespace exe {
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadQword(Word self, Word a1) { return callVia<s32>(k3_00428E90, game::exe::fn::other::BSP_BitCursor_ReadQword, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteQword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429180, game::exe::fn::other::BSP_BitCursor_WriteQword, self, {a1, a2}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, game::exe::fn::other::BSP_BitCursor_WriteOwnedString, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429F20, game::exe::fn::other::BSP_BitCursor_ReadOwnedString, self, {a1}); }
template <class... A> s32 FormatString256(A... a) { return callVia<s32>(k3_004B8490, game::exe::fn::other::BSP_FormatString256, 0, {Word(a)...}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
inline s32 Game_ShowGameClosed(Word self, Word a1) { return callVia<s32>(k3_004D7D50, game::exe::fn::other::BSP_Game_ShowGameClosed, self, {a1}); }
inline s32 HudCounters_ApplyCounterRecord(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::hud::BSP_HudCounters_ApplyCounterRecord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, game::exe::fn::network::BSP_SessionTransport_FlushPeerBuffers, self); }
inline s32 SessionTransport_KickPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784B10, game::exe::fn::network::BSP_SessionTransport_KickPeer, self, {a1, a2}); }
inline s32 SmoothedRemainderTriplet_Update(Word self, Word a1, Word a2) { return callVia<s32>(k3_007862C0, game::exe::fn::other::BSP_SmoothedRemainderTriplet_Update, self, {a1, a2}); }
inline s32 function_905370() { return callVia<s32>(k3_00905370, game::exe::fn::network::fn_905370, 0); }
inline s32 MissionScoreRecord_SendSync(Word self) { return callVia<s32>(k3_0090ABB0, game::exe::fn::script::BSP_MissionScoreRecord_SendSync, self); }
}
}
