#pragma once
#include "h9ade00_types.h"

namespace game::h9ade00 {
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
namespace exe {
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return call<s32>(game::exe::fn::ai::BSP_BotApproachTargetRef_Update, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(game::exe::fn::entity::refreshWorld, self); }
inline bool WeaponController_HasDropKamikazeOrdnance(Word self, Word a1) { return call<bool>(game::exe::fn::armedPlane::carriesPilotedBomb, self, {a1}); }
}
}
