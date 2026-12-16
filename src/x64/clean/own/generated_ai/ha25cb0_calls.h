#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha25cb0_types.h"

namespace game::ha25cb0 {
inline float& g_F8A9C0 = global<float>(0xF8A9C0);
inline float& g_F8A9C4 = global<float>(0xF8A9C4);
inline float& g_F8A9C8 = global<float>(0xF8A9C8);
inline float& g_F8A9CC = global<float>(0xF8A9CC);
inline u8& g_F8A9D0 = global<u8>(0xF8A9D0);
namespace exe {
inline float AiPlanner_StrategicGain(Word self, Word edx_, Word a1, Word a2) { return callFloatRegistersVia(k3_00A243D0, 0xA243D0, self, edx_, {a1, a2}); }
inline s32 AiGroup_CollectMembersInWorldSet(Word self, Word a1, Word a2) { return call<s32>(0xA2DEF0, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline Object_6* function_4C1630() { return call<Object_6*>(0x4C1630, 0); }
}
}
