#pragma once
#include "../lanec_shared_layouts/xlayout468cd0_calls.h"

namespace game::xlayout468cd0::exe {
inline s32 BotTaskLevelBomb_RegisterStateNames(Word self) { return callVia<s32>(k3_009B42D0, game::exe::fn::weapons::BSP_BotTaskLevelBomb_RegisterStateNames, self); }
inline s32 BotApproachLevelBomb_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B44F0, game::exe::fn::weapons::BSP_BotApproachLevelBomb_ConstructBase, self, {a1, a2}); }
inline s32 BotStateLevelBombAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009B49B0, game::exe::fn::weapons::BSP_BotStateLevelBombAttackRun_Construct, self, {a1}); }
inline s32 BotStateLevelBombMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009B6C10, game::exe::fn::weapons::BSP_BotStateLevelBombMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
}
