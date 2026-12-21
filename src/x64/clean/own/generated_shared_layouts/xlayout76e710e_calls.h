// xlayout76e710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout76e710e_types.h"

namespace game::xlayout76e710e {
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D03034;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D03214;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_29>& g_E198C4 = global<Ref<Object_29>>(game::exe::var::view);
inline s32& g_F1AF2C = global<s32>(game::exe::var::data::data_F1AF2C);
inline Ref<Object_22>& g_F87198 = global<Ref<Object_22>>(game::exe::var::data::data_F87198);
inline Ref<Object_11>& g_F8A2FC = global<Ref<Object_11>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {

}
}
