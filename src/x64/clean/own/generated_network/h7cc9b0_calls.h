#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7cc9b0_types.h"

namespace game::h7cc9b0 {

namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 Transform_SetIdentity(Word self, Word a1) { return callVia<s32>(k3_0075B500, 0x75B500, self, {a1}); }
inline Object_2* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_2*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
