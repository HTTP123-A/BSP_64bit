// xlayout767b90_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout767b90_types.h"

namespace game::xlayout767b90 {
constexpr u32 kFunction_76F7B0 = game::exe::fn::network::fn_76F7B0;
constexpr u32 kFunction_774CE0 = game::exe::fn::other::fn_774CE0;
constexpr u32 kTable_NetEntityCreateMessage = game::exe::var::rdata::rdata_D03720;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_4>& g_F89A54 = global<Ref<Object_4>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_3>& g_F89AA8 = global<Ref<Object_3>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
