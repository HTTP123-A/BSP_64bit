#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9aa410_types.h"

namespace game::h9aa410 {
constexpr u32 kText_inattackrange = game::exe::var::text::inattackrange;   // "inattackrange"
constexpr u32 kText_squadName = game::exe::var::text::squadName;   // "squadName"
constexpr u32 kText_targetLock = game::exe::var::text::targetLock;   // "_targetLock"
constexpr u32 kText_targetfindangle = game::exe::var::text::targetfindangle;   // "targetfindangle"
constexpr u32 kText_targetfindweight = game::exe::var::text::targetfindweight;   // "targetfindweight"
constexpr u32 kText_washittimer = game::exe::var::text::washittimer;   // "washittimer"
namespace exe {
inline s32 BotApproachTargetRef_Save(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009FACC0, game::exe::fn::ai::BSP_BotApproachTargetRef_Save, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD5010, game::exe::fn::files::BSP_ArchiveWriterRef_Open, self, {a1, a2, a3}); }
}
}
