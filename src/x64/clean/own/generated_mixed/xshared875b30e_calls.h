// xshared875b30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared875b30e_types.h"

namespace game::xshared875b30e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_CommandControllerBase = 0xCFD99C;   // table of functions
constexpr u32 kTable_DamageableSection = 0xD0DF04;   // table of functions
constexpr u32 kTable_MissionLua = 0xD0E6F4;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 TickSubList_UnlinkNode(Word self, Word a1) { return callVia<s32>(k3_00874E60, 0x874E60, self, {a1}); }
inline Object_2* PendingRegistry_Get(Word self) { return call<Object_2*>(0x875280, self); }
inline s32 variant_clear(Word self) { return callVia<s32>(k3_00886920, 0x886920, self); }
}
}
