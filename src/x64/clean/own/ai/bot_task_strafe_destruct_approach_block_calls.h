#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_task_strafe_destruct_approach_block_types.h"

namespace game::ai_bot_task_strafe_destruct_approach_block {

namespace exe {
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline void LandSharedState_Destroy(Word self) { callVia<void>(k3_007B45F0, game::exe::fn::other::BSP_LandSharedState_Destroy, self, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return callVia<s32>(k3_007B65E0, game::exe::fn::other::BSP_LandMoveToState_Destroy, self); }
}
}
