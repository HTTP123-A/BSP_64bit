#pragma once
#include "../lanec_shared_layouts/xlayout419930_calls.h"

namespace game::xlayout419930::exe {
inline Object_27* function_9F5860(Word self) { return callVia<Object_27*>(k3_009F5860, game::exe::fn::AI::fn_9F5860, self); }
inline bool AutoTarget_OwnerCanEngageKind(Word a1, Word a2) { return callVia<bool>(k3_009F59F0, game::exe::fn::ai::BSP_AutoTarget_OwnerCanEngageKind, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline bool Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<bool>(k3_0071C4F0, game::exe::fn::planes::isOutsideMap, self, {a1}); }
inline bool Unit_CommandBlocksAutoAction(Word self, Word a1) { return callVia<bool>(k3_00811F50, game::exe::fn::border::leavesOnItsOwn, self, {a1}); }
}
