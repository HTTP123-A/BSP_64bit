// xlayout786be0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout786be0e_types.h"

namespace game::xlayout786be0e {
constexpr u32 kTable_NetPath = game::exe::var::rdata::rdata_D054B4;   // table of functions
constexpr u32 kTable_NetPath_ = game::exe::var::rdata::rdata_D054AC;   // table of functions
constexpr u32 kTable_NetPath__ = game::exe::var::rdata::rdata_D054A8;   // table of functions
constexpr u32 kTable_NetPath___ = game::exe::var::rdata::rdata_D054A0;   // table of functions
constexpr u32 kTable_NetPath____ = game::exe::var::rdata::rdata_D0546C;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D0377C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_P4 = game::exe::var::rdata::rdata_D054D0;   // "P4{"
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
constexpr u32 kText_s_d_d = game::exe::var::text::s_d_d_D0431C;   // ";%s;%d;%d"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
constexpr u32 kText_x = game::exe::var::scene::textX;   // " "{"
inline s32* const table_E0AB68 = &global<s32>(game::exe::var::data::data_E0AB68);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 BitCursor_WriteNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00429790, game::exe::fn::other::BSP_BitCursor_WriteNumericFloatArray, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return callVia<s32>(k3_00765000, game::exe::fn::other::BSP_NetEntityCreateMessage_Write, self, {a1}); }
inline Object_13* function_78B400(Word self, Word a1) { return callVia<Object_13*>(k3_0078B400, game::exe::fn::network::fn_78B400, self, {a1}); }
}
}
