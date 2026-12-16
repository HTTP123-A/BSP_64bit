// xnetworka42960e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka42960e_types.h"

namespace game::xnetworka42960e {
constexpr u32 kTable_SessionMessage = 0xD03278;   // table of functions
constexpr u32 kTable_XLiveTaskStubPair = 0xD24764;   // table of functions
namespace exe {
inline s32 XLiveStatsBlock_FillFromGame(Word self) { return callVia<s32>(k3_00993220, 0x993220, self); }
inline bool function_A48F00() { return call<bool>(0xA48F00, 0); }
inline s32 XLiveVoice_Shutdown(Word self) { return callVia<s32>(k3_00A49270, 0xA49270, self); }
inline s32 XLiveSystem_PublishUserProperty10000030(Word a1) { return callVia<s32>(k3_00A4A850, 0xA4A850, 0, {a1}); }
inline s32 XLiveSession_SetUserProperties(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_00A4A890, 0xA4A890, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
}
}
