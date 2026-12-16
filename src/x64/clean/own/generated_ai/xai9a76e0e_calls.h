// xai9a76e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a76e0e_types.h"

namespace game::xai9a76e0e {
constexpr u32 kTable_BotStateDogfightManeuver = 0xD1F960;   // table of functions
inline u16& g_F876B8 = global<u16>(0xF876B8);
namespace exe {
inline s32 BotTaskDogfight_SetTarget(Word self, Word a1) { return callVia<s32>(k3_009A7650, 0x9A7650, self, {a1}); }
inline bool BotStateDogfightManeuver_IsThreatened(Word self, Word a1) { return call<bool>(0x9A85B0, self, {a1}); }
inline s32 PilotBot_CommandHeadingToPoint(Word self, Word a1) { return callVia<s32>(k3_009F9E40, 0x9F9E40, self, {a1}); }
inline s32 PilotBot_CommandPitchToPoint_Provisional(Word self, Word a1, Word a2) { return call<s32>(0x9F9ED0, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline BotTaskDogfight* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<BotTaskDogfight*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return call<s32>(0x414E10, self); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline BotTaskDogfight* GameTuning_GetSingleton(Word self) { return call<BotTaskDogfight*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline s32 PilotPlan_SetDirectThrottle(Word self, Word a1) { return callVia<s32>(k3_007B4ED0, 0x7B4ED0, self, {a1}); }
inline s32 LandMoveToState_Destroy(Word self) { return call<s32>(0x7B65E0, self); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, 0x7B9140, self, {a1}); }
inline bool Unit_PilotTargetIs(Word self, Word a1) { return callVia<bool>(k3_007BBC10, 0x7BBC10, self, {a1}); }
}
}
