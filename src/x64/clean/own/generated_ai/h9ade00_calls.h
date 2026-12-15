#pragma once
#include "h9ade00_types.h"

namespace game::h9ade00 {
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
namespace exe {
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return call<s32>(0x9FADA0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline bool WeaponController_HasDropKamikazeOrdnance(Word self, Word a1) { return call<bool>(0x7B93E0, self, {a1}); }
}
}
