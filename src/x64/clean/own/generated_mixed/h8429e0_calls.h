#pragma once
#include "h8429e0_types.h"

namespace game::h8429e0 {

namespace exe {
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return call<s32>(0x77E830, self); }
inline s32 WeaponDirectorBase_Construct(Word self, Word a1, Word a2) { return call<s32>(0x8363E0, self, {a1, a2}); }
inline bool Unit_InstantiateClassDevices(Word self, Word a1, Word a2, Word a3) { return call<bool>(0x95A880, self, {a1, a2, a3}); }
}
}
