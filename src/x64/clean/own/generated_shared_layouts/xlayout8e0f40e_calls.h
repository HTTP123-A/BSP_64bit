// xlayout8e0f40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout8e0f40e_types.h"

namespace game::xlayout8e0f40e {
constexpr u32 kFunction___except_handler3 = game::exe::fn::other::except_handler3;
constexpr u32 kImport_RaiseException = game::exe::var::import::kernel32_RaiseException;   // import
constexpr u32 kTable_SessionMessage55 = game::exe::var::rdata::rdata_D16124;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_PointerList_Destroy(Word self) { return callVia<s32>(k3_008DB580, game::exe::fn::other::STL_PointerList_Destroy_008db580, self); }
}
}
