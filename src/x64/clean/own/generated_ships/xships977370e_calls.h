// xships977370e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships977370e_types.h"

namespace game::xships977370e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kText_submarinedepthdamage = game::exe::var::text::submarinedepthdamage;   // "submarinedepthdamage"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline u8* STL_UnsignedByteMap_Subscript(Word self, Word a1) { return callVia<u8*>(k3_0077EDF0, game::exe::fn::role::toBeShown, self, {a1}); }
inline bool Unit_IsCurrentPlayerUnit(Word self) { return callVia<bool>(k3_00965810, game::exe::fn::other::BSP_Unit_IsCurrentPlayerUnit, self); }
inline s32 EntityWarning_ConstructWithId(Word self, Word a1, Word a2) { return callVia<s32>(k3_00974150, game::exe::fn::other::BSP_EntityWarning_ConstructWithId, self, {a1, a2}); }
inline s32 WarningManager_Report(Word self, Word a1) { return callVia<s32>(k3_009763E0, game::exe::fn::mission::reportWarning, self, {a1}); }
}
}
