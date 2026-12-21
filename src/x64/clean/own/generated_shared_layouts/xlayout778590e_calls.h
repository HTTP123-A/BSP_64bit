// xlayout778590e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout778590e_types.h"

namespace game::xlayout778590e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CED548;   // table of functions
constexpr u32 kTable_SessionMessage75 = game::exe::vtable::RoleMessage;   // table of functions
constexpr u32 kTable_SessionMessage79 = game::exe::var::rdata::rdata_D02CCC;   // table of functions
constexpr u32 kTable_SessionMessage97 = game::exe::var::rdata::rdata_D02D1C;   // table of functions
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_9>& g_F89A54 = global<Ref<Object_9>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_9>& g_F89AA8 = global<Ref<Object_9>>(game::exe::var::data::secondUnitTable);
namespace exe {

}
}
