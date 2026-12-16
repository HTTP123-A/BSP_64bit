// xships977370e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships977370e_types.h"

namespace game::xships977370e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_submarinedepthdamage = 0xD1B588;   // "submarinedepthdamage"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline u8* STL_UnsignedByteMap_Subscript(Word self, Word a1) { return call<u8*>(0x77EDF0, self, {a1}); }
inline bool Unit_IsCurrentPlayerUnit(Word self) { return call<bool>(0x965810, self); }
inline s32 EntityWarning_ConstructWithId(Word self, Word a1, Word a2) { return callVia<s32>(k3_00974150, 0x974150, self, {a1, a2}); }
inline s32 WarningManager_Report(Word self, Word a1) { return call<s32>(0x9763E0, self, {a1}); }
}
}
