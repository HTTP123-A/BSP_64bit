// xmixedaf0990r_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmixedaf0990r_types.h"

namespace game::xmixedaf0990r {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_GraphicsSingleton = game::exe::var::rdata::rdata_D5D7E8;   // table of functions
constexpr u32 kTable_GraphicsSingleton_ = game::exe::var::rdata::rdata_D5D7F4;   // table of functions
constexpr u32 kTable_GraphicsSingleton__ = game::exe::var::rdata::rdata_D5D7F0;   // table of functions
inline Ref<Object_1>& g_F8C278 = global<Ref<Object_1>>(game::exe::var::data::data_F8C278);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
}
}
