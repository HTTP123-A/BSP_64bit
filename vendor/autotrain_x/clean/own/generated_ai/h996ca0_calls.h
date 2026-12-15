#pragma once
#include "h996ca0_types.h"

namespace game::h996ca0 {
constexpr u32 kTable_EntityObserver = 0xCE3CF0;   // table of functions
constexpr u32 kText_pID = 0xD1EA94;   // "pID"
constexpr u32 kBotTargetCondition_SaveTargetRef = 0x9965D0;
namespace exe {
inline s32 EntityObserver_CopyConstructBase(Word self, Word a1) { return call<s32>(0x796BD0, self, {a1}); }
}
}
