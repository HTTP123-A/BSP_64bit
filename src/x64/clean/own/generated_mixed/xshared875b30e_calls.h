// xshared875b30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared875b30e_types.h"

namespace game::xshared875b30e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_CommandControllerBase = game::exe::var::rdata::rdata_CFD99C;   // table of functions
constexpr u32 kTable_DamageableSection = game::exe::var::rdata::rdata_D0DF04;   // table of functions
constexpr u32 kTable_MissionLua = game::exe::var::rdata::rdata_D0E6F4;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 TickSubList_UnlinkNode(Word self, Word a1) { return callVia<s32>(k3_00874E60, game::exe::fn::other::BSP_TickSubList_UnlinkNode, self, {a1}); }
inline Object_2* PendingRegistry_Get(Word self) { return callVia<Object_2*>(k3_00875280, game::exe::fn::shared::lockOfTree, self); }
inline s32 variant_clear(Word self) { return callVia<s32>(k3_00886920, game::exe::fn::other::variant_clear_00886920, self); }
}
}
