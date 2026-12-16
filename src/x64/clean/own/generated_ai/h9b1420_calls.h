#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9b1420_types.h"

namespace game::h9b1420 {
inline u16& g_F876B8 = global<u16>(0xF876B8);
namespace exe {
inline float BotApproachLand_MinSpeed(Word self) { return callFloatVia(k3_009B1300, 0x9B1300, self); }
inline void landingSpeedLimit(Word command) { callWith<s32>(0x12519E0, {{&Cpu::eax, command}}, {}); }        // a patch of the mod (JETLAND): keeps all registers
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Geometry_AsinClamped(Word a1) { return callFloat(0x42CF10, 0, {a1}); }
inline Object_6* GameTuning_GetSingleton(Word self) { return call<Object_6*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline float AirOpsHolder_ApproachSetback(Word self) { return callFloatVia(k3_006BA620, 0x6BA620, self); }
inline s32 Plane_ArmDirectionHoldHeadingScaled(Word self, Word a1, Word a2) { return callVia<s32>(k3_007C07A0, 0x7C07A0, self, {a1, a2}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
}
}
