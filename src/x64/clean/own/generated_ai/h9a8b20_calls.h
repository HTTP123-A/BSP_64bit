#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9a8b20_types.h"

namespace game::h9a8b20 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 BotStateDogfightManeuver_Expire(Word self) { return callVia<s32>(k3_009A86F0, 0x9A86F0, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return call<GameTuning*>(0x42E740, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline u8 Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<u8>(k3_0071C4F0, 0x71C4F0, self, {a1}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
}
}
