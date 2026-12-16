#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7474e0_types.h"

namespace game::h7474e0 {

namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 UnitInstance_SetModelGroupState(Word self, Word a1) { return call<s32>(0x876EC0, self, {a1}); }
inline Object_2* VehicleClass_GetOrCreate(Word number, Word alsoMake) { return callRegisters<Object_2*>(0x964790, number, alsoMake); }
}
}
