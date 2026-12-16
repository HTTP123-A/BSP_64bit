#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h996ca0_types.h"

namespace game::h996ca0 {
constexpr u32 kTable_EntityObserver = 0xCE3CF0;   // table of functions
constexpr u32 kText_pID = 0xD1EA94;   // "pID"
constexpr u32 kBotTargetCondition_SaveTargetRef = 0x9965D0;
namespace exe {
inline s32 EntityObserver_CopyConstructBase(Word self, Word a1) { return callVia<s32>(k3_00796BD0, 0x796BD0, self, {a1}); }
}
}
