// xlayout6bd920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout6bd920e_types.h"

namespace game::xlayout6bd920e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CF8638;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CF864C;   // table of functions
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_7>& g_F89A54 = global<Ref<Object_7>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_6>& g_F89AA8 = global<Ref<Object_6>>(game::exe::var::data::secondUnitTable);
namespace exe {

}
}
