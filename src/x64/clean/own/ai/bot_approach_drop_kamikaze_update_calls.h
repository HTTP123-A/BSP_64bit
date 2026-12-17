#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_approach_drop_kamikaze_update_types.h"

namespace game::ai_bot_approach_drop_kamikaze_update {
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
namespace exe {
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return callVia<s32>(k3_009FADA0, game::exe::fn::ai::BSP_BotApproachTargetRef_Update, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline bool WeaponController_HasDropKamikazeOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B93E0, game::exe::fn::armedPlane::carriesPilotedBomb, self, {a1}); }
}
}
