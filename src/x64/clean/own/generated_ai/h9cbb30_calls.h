#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9cbb30_types.h"

namespace game::h9cbb30 {

namespace exe {
inline s32 PilotBot_PrependActiveTask(Word self, Word a1) { return callVia<s32>(k3_00999F50, game::exe::fn::planes::BSP_PilotBot_PrependActiveTask, self, {a1}); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, game::exe::fn::ai::BSP_BotTask_CommandedHeading, self); }
inline s32 BotTask_MakeTightTurn(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_009BC030, game::exe::fn::ai::BSP_BotTask_MakeTightTurn, self, edx_, {a1}); }
inline s32 BotTask_MakeFlikFlak(Word self, Word edx_) { return callRegistersVia<s32>(k3_009BC0A0, game::exe::fn::weapons::BSP_BotTask_MakeFlikFlak, self, edx_); }
inline float BotApproachStrafe_HorizontalDistanceToAim(Word self) { return callFloatVia(k3_009CAD00, game::exe::fn::other::BSP_BotApproachStrafe_HorizontalDistanceToAim, self); }
inline s32 BotStateStrafeGoAway_ReplanPitch(Word self) { return callVia<s32>(k3_009CB650, game::exe::fn::other::BSP_BotStateStrafeGoAway_ReplanPitch, self); }
inline s32 BotStateStrafeGoAway_ReplanBank(Word self) { return callVia<s32>(k3_009CB780, game::exe::fn::other::BSP_BotStateStrafeGoAway_ReplanBank, self); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline Object_7* GameTuning_GetSingleton(Word self) { return callVia<Object_7*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 BotCondition_PointOffNose_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B5D30, game::exe::fn::other::BSP_BotCondition_PointOffNose_Construct, self, {a1, a2, a3, a4}); }
inline s32 BotCondition_PointDistance_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B5E20, game::exe::fn::other::BSP_BotCondition_PointDistance_Construct, self, {a1, a2, a3}); }
}
}
