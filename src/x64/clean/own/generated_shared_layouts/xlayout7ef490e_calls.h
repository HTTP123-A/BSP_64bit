// xlayout7ef490e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout7ef490e_types.h"

namespace game::xlayout7ef490e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D08740;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_D086F4;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_D02FA8;   // table of functions
constexpr u32 kTable_SessionMessage___ = game::exe::var::rdata::rdata_D09410;   // table of functions
constexpr u32 kTable_SessionMessage____ = game::exe::var::rdata::rdata_CFDB90;   // table of functions
constexpr u32 kTable_SessionMessage_____ = game::exe::var::rdata::rdata_CFF354;   // table of functions
constexpr u32 kTable_WeaponDirectorStateMessage = game::exe::vtable::DirectorStateMessage;   // table of functions
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
