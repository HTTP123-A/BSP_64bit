// xai411940e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai411940e_types.h"

namespace game::xai411940e {
constexpr u32 kTable_BotStateRegistry = 0xCE37DC;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline BotStatePairs* BotStatePairs_Allocate(Word self) { return call<BotStatePairs*>(0x410400, self); }
inline s32 BotStatePairs_CopyForward(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00410C00, 0x410C00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_411860() { return callVia<s32>(k3_00411860, 0x411860, 0); }
inline s32 NativeLegacyLogicError_Copy(Word self, Word a1) { return callVia<s32>(k3_004118D0, 0x4118D0, self, {a1}); }
inline s32 BotStateVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00411BB0, 0x411BB0, self, {a1}); }
inline s32 BotStateVector_PushBack(Word self, Word a1) { return call<s32>(0x411D90, self, {a1}); }
}
}
