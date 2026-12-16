// xnetworka478a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka478a0e_types.h"

namespace game::xnetworka478a0e {

namespace exe {
inline s32 function_A43D40() { return callVia<s32>(k3_00A43D40, game::exe::fn::other::fn_A43D40, 0); }
inline s32 XLiveSystem_LeaveSession(Word self) { return callVia<s32>(k3_00A46D60, game::exe::fn::network::BSP_XLiveSystem_LeaveSession, self); }
inline s32 XLiveSystem_AddLocalPlayerRecord(Word self) { return callVia<s32>(k3_00A47130, game::exe::fn::network::BSP_XLiveSystem_AddLocalPlayerRecord, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 OnlinePlayerInfo_Assign(Word self, Word a1) { return callVia<s32>(k3_006883B0, game::exe::fn::other::BSP_OnlinePlayerInfo_Assign, self, {a1}); }
}
}
