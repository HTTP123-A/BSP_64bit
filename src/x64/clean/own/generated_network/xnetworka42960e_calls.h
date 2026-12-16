// xnetworka42960e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka42960e_types.h"

namespace game::xnetworka42960e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D03278;   // table of functions
constexpr u32 kTable_XLiveTaskStubPair = game::exe::var::rdata::rdata_D24764;   // table of functions
namespace exe {
inline s32 XLiveStatsBlock_FillFromGame(Word self) { return callVia<s32>(k3_00993220, game::exe::fn::network::BSP_XLiveStatsBlock_FillFromGame, self); }
inline bool function_A48F00() { return callVia<bool>(k3_00A48F00, game::exe::fn::network::fn_A48F00, 0); }
inline s32 XLiveVoice_Shutdown(Word self) { return callVia<s32>(k3_00A49270, game::exe::fn::sound::BSP_XLiveVoice_Shutdown, self); }
inline s32 XLiveSystem_PublishUserProperty10000030(Word a1) { return callVia<s32>(k3_00A4A850, game::exe::fn::network::BSP_XLiveSystem_PublishUserProperty10000030, 0, {a1}); }
inline s32 XLiveSession_SetUserProperties(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_00A4A890, game::exe::fn::network::BSP_XLiveSession_SetUserProperties, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
}
}
