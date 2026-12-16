#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9aa410_types.h"

namespace game::h9aa410 {
constexpr u32 kText_inattackrange = 0xD1F878;   // "inattackrange"
constexpr u32 kText_squadName = 0xD1F888;   // "squadName"
constexpr u32 kText_targetLock = 0xD1F624;   // "_targetLock"
constexpr u32 kText_targetfindangle = 0xD1F868;   // "targetfindangle"
constexpr u32 kText_targetfindweight = 0xD1F854;   // "targetfindweight"
constexpr u32 kText_washittimer = 0xD1F848;   // "washittimer"
namespace exe {
inline s32 BotApproachTargetRef_Save(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009FACC0, 0x9FACC0, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD5010, self, {a1, a2, a3}); }
}
}
