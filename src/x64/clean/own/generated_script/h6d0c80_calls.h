#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6d0c80_types.h"

namespace game::h6d0c80 {

namespace exe {
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return call<s32>(0x77E830, self); }
inline s32 WeaponDirectorBase_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_008363E0, 0x8363E0, self, {a1, a2}); }
inline bool Unit_InstantiateClassDevices(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_0095A880, 0x95A880, self, {a1, a2, a3}); }
}
}
