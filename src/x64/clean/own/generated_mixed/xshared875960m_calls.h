// xshared875960m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared875960m_types.h"

namespace game::xshared875960m {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
namespace exe {
inline s32 TickSubList_UnlinkNode(Word self, Word a1) { return callVia<s32>(k3_00874E60, 0x874E60, self, {a1}); }
inline Object_3* PendingRegistry_Get(Word self) { return call<Object_3*>(0x875280, self); }
}
}
