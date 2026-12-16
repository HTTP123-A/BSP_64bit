// xshared9b34b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared9b34b0e_types.h"

namespace game::xshared9b34b0e {
constexpr u32 kTable_AutoTargetBase = 0xD21B40;   // table of functions
constexpr u32 kTable_BotApproachMoveOnPath = 0xD20838;   // table of functions
constexpr u32 kTable_BotApproachMoveTo = 0xD209CC;   // table of functions
constexpr u32 kTable_CG = 0xD21B50;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_F8AAFC = global<s32>(0xF8AAFC);
inline s32& g_F8BFD8 = global<s32>(0xF8BFD8);
inline s32& g_F8BFE4 = global<s32>(0xF8BFE4);
inline s32& g_F8C278 = global<s32>(0xF8C278);
namespace exe {
inline s32 BotTaskLand_DestructBody(Word self) { return callVia<s32>(k3_009B3F50, 0x9B3F50, self); }
inline s32 function_AA85B0(Word self, Word a1) { return callVia<s32>(k3_00AA85B0, 0xAA85B0, self, {a1}); }
inline s32 NamedPointerList_Destroy(Word self) { return callVia<s32>(k3_00AFEE90, 0xAFEE90, self); }
inline s32 NamedPointerListArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00AFF0B0, 0xAFF0B0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
}
}
