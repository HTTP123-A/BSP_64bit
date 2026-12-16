#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9a86f0_types.h"

namespace game::h9a86f0 {
inline u16& g_F876B8 = global<u16>(0xF876B8);
namespace exe {
inline s32 BotStateDogfightManeuver_ArmFromAim(Word self) { return callVia<s32>(k3_009A8560, 0x9A8560, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, 0x7B9140, self, {a1}); }
inline bool Unit_PilotTargetIs(Word self, Word a1) { return callVia<bool>(k3_007BBC10, 0x7BBC10, self, {a1}); }
}
}
