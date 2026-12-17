#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "planner_defend_debug_draw_stripped_types.h"

namespace game::ai_planner_defend_debug_draw_stripped {
inline float& g_F8A9C0 = global<float>(game::exe::var::data::data_F8A9C0);
inline float& g_F8A9C4 = global<float>(game::exe::var::data::data_F8A9C4);
inline float& g_F8A9C8 = global<float>(game::exe::var::data::data_F8A9C8);
inline float& g_F8A9CC = global<float>(game::exe::var::data::data_F8A9CC);
inline u8& g_F8A9D0 = global<u8>(game::exe::var::data::data_F8A9D0);
namespace exe {
inline float AiPlanner_StrategicGain(Word self, Word edx_, Word a1, Word a2) { return callFloatRegistersVia(k3_00A243D0, game::exe::fn::ai::BSP_AiPlanner_StrategicGain, self, edx_, {a1, a2}); }
inline s32 AiGroup_CollectMembersInWorldSet(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A2DEF0, game::exe::fn::other::BSP_AiGroup_CollectMembersInWorldSet, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline Object_6* function_4C1630() { return callVia<Object_6*>(k3_004C1630, game::exe::fn::other::fn_4C1630, 0); }
}
}
