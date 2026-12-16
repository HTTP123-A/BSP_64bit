// xweapons6e9b70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e9b70e_types.h"

namespace game::xweapons6e9b70e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_BulletClassCache = 0xCFA42C;   // table of functions
inline Ref<Object_1>& g_E199A8 = global<Ref<Object_1>>(0xE199A8);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline s32 BulletClassCache_Resize(Word self, Word a1) { return call<s32>(0x6E86F0, self, {a1}); }
inline Object_1* BulletClassCache_Get(Word self) { return callVia<Object_1*>(k3_006E9B70, 0x6E9B70, self); }
inline s32 BulletClass_Destruct(Word self) { return call<s32>(0x6E9E80, self); }
}
}
