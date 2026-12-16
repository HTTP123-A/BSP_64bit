#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9cbb30_types.h"

namespace game::h9cbb30 {

namespace exe {
inline s32 PilotBot_PrependActiveTask(Word self, Word a1) { return call<s32>(0x999F50, self, {a1}); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, 0x9A1A20, self); }
inline s32 BotTask_MakeTightTurn(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_009BC030, 0x9BC030, self, edx_, {a1}); }
inline s32 BotTask_MakeFlikFlak(Word self, Word edx_) { return callRegistersVia<s32>(k3_009BC0A0, 0x9BC0A0, self, edx_); }
inline float BotApproachStrafe_HorizontalDistanceToAim(Word self) { return callFloat(0x9CAD00, self); }
inline s32 BotStateStrafeGoAway_ReplanPitch(Word self) { return callVia<s32>(k3_009CB650, 0x9CB650, self); }
inline s32 BotStateStrafeGoAway_ReplanBank(Word self) { return callVia<s32>(k3_009CB780, 0x9CB780, self); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, 0x9FABE0, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline Object_7* GameTuning_GetSingleton(Word self) { return call<Object_7*>(0x42E740, self); }
inline s32 BotCondition_PointOffNose_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B5D30, 0x7B5D30, self, {a1, a2, a3, a4}); }
inline s32 BotCondition_PointDistance_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B5E20, 0x7B5E20, self, {a1, a2, a3}); }
}
}
