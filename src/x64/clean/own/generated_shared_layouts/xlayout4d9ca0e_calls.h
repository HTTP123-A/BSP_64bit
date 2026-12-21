// xlayout4d9ca0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout4d9ca0e_types.h"

namespace game::xlayout4d9ca0e {
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_CEB138;   // table of functions
constexpr u32 kTable_SessionMessage87 = game::exe::var::planes::landedMessage;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_E08874 = global<s32>(game::exe::var::menu::menuState);
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(game::exe::var::theGame);
inline Ref<Object_8>& g_E198AC = global<Ref<Object_8>>(game::exe::var::menus::main);
inline Ref<Object_6>& g_E198B4 = global<Ref<Object_6>>(game::exe::var::menus::network);
inline Ref<Object_7>& g_E198B8 = global<Ref<Object_7>>(game::exe::var::menus::options);
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
namespace exe {

}
}
