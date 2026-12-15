// xphysics408040e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysics408040e_types.h"

namespace game::xphysics408040e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline s32& g_109ED14 = global<s32>(0x109ED14);
inline Ref<Ref<Object_2>>& g_109ED18 = global<Ref<Ref<Object_2>>>(0x109ED18);
inline u32& g_109ED24 = global<u32>(0x109ED24);
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Object_7* malloc(Word a1) { return call<Object_7*>(0xBF9F1A, 0, {a1}); }
}
}
