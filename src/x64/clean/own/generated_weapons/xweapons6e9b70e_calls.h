// xweapons6e9b70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e9b70e_types.h"

namespace game::xweapons6e9b70e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_BulletClassCache = game::exe::var::rdata::rdata_CFA42C;   // table of functions
inline Ref<Object_1>& g_E199A8 = global<Ref<Object_1>>(game::exe::var::data::data_E199A8);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline s32 BulletClassCache_Resize(Word self, Word a1) { return callVia<s32>(k3_006E86F0, game::exe::fn::shotClass::resizeCache, self, {a1}); }
inline Object_1* BulletClassCache_Get(Word self) { return callVia<Object_1*>(k3_006E9B70, game::exe::fn::shotClass::cache, self); }
inline s32 BulletClass_Destruct(Word self) { return callVia<s32>(k3_006E9E80, game::exe::fn::weapons::BSP_BulletClass_Destruct, self); }
}
}
