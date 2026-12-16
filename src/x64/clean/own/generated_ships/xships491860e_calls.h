// xships491860e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships491860e_types.h"

namespace game::xships491860e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 STL_Tree_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_00488630, game::exe::fn::other::STL_Tree_Find_00488630, self, {a1, a2}); }
inline s32 LandingTroop_OnShipLeft(Word self) { return callVia<s32>(k3_0048C190, game::exe::fn::planes::BSP_LandingTroop_OnShipLeft, self); }
inline Object_3* function_48F930(Word self, Word a1, Word a2) { return callVia<Object_3*>(k3_0048F930, game::exe::fn::shared::fn_48F930, self, {a1, a2}); }
inline s32 function_48F9A0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048F9A0, game::exe::fn::other::fn_48F9A0, self, {a1, a2, a3}); }
}
}
