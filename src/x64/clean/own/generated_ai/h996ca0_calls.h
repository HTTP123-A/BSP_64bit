#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h996ca0_types.h"

namespace game::h996ca0 {
constexpr u32 kTable_EntityObserver = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kText_pID = game::exe::var::text::pID;   // "pID"
constexpr u32 kBotTargetCondition_SaveTargetRef = game::exe::fn::ai::BSP_BotTargetCondition_SaveTargetRef;
namespace exe {
inline s32 EntityObserver_CopyConstructBase(Word self, Word a1) { return callVia<s32>(k3_00796BD0, game::exe::fn::other::BSP_EntityObserver_CopyConstructBase, self, {a1}); }
}
}
