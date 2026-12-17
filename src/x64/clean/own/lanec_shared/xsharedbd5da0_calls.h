// xsharedbd5da0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedbd5da0_types.h"

namespace game::xsharedbd5da0 {
constexpr u32 kTable_PlayerProfile = game::exe::var::rdata::rdata_CE3784;   // table of functions
constexpr u32 kTable_StdioFileStream = game::exe::var::rdata::rdata_D68340;   // table of functions
namespace exe {
inline s32 LuaObjectVector_PopBack(Word self) { return callVia<s32>(k3_00BD7130, game::exe::fn::script::BSP_LuaObjectVector_PopBack, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF8081(Word a1) { return call<s32>(game::exe::fn::mission::closeFile, 0, {a1}); }
}
}
