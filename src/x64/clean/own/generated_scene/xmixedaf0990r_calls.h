// xmixedaf0990r_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmixedaf0990r_types.h"

namespace game::xmixedaf0990r {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_GraphicsSingleton = 0xD5D7E8;   // table of functions
constexpr u32 kTable_GraphicsSingleton_ = 0xD5D7F4;   // table of functions
constexpr u32 kTable_GraphicsSingleton__ = 0xD5D7F0;   // table of functions
inline Ref<Object_1>& g_F8C278 = global<Ref<Object_1>>(0xF8C278);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
}
}
