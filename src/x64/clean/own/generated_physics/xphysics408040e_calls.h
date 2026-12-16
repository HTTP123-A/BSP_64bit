// xphysics408040e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysics408040e_types.h"

namespace game::xphysics408040e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline s32& g_109ED14 = global<s32>(game::exe::var::data::data_109ED14);
inline Ref<Ref<Object_2>>& g_109ED18 = global<Ref<Ref<Object_2>>>(game::exe::var::data::data_109ED18);
inline u32& g_109ED24 = global<u32>(game::exe::var::data::data_109ED24);
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Object_7* malloc(Word a1) { return call<Object_7*>(game::exe::fn::shared::malloc, 0, {a1}); }
}
}
