// xships4ae990e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4ae990e_types.h"

namespace game::xships4ae990e {
constexpr u32 kTable_ShipPartClassRegistry = game::exe::var::rdata::rdata_CE6F6C;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_E187E8 = global<s32>(game::exe::var::data::data_E187E8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_4ABDA0(Word self) { return callVia<s32>(k3_004ABDA0, game::exe::fn::other::fn_4ABDA0, self); }
inline Object_3* function_4AC2F0() { return callVia<Object_3*>(k3_004AC2F0, game::exe::fn::other::fn_4AC2F0, 0); }
inline s32 function_4AD2A0() { return callVia<s32>(k3_004AD2A0, game::exe::fn::ships::fn_4AD2A0, 0); }
inline s32 function_4ADB80(Word self, Word a1) { return callVia<s32>(k3_004ADB80, game::exe::fn::other::fn_4ADB80, self, {a1}); }
inline s32 function_4AE3E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004AE3E0, game::exe::fn::other::fn_4AE3E0, self, {a1, a2, a3, a4, a5}); }
}
}
