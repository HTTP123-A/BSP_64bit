#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9b1420_types.h"

namespace game::h9b1420 {
inline u16& g_F876B8 = global<u16>(game::exe::var::pictureParity);
namespace exe {
inline float BotApproachLand_MinSpeed(Word self) { return callFloatVia(k3_009B1300, game::exe::fn::other::BSP_BotApproachLand_MinSpeed, self); }
inline void landingSpeedLimit(Word command) { callWith<s32>(0x12519E0, {{&Cpu::eax, command}}, {}); }        // a patch of the mod (JETLAND): keeps all registers
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Geometry_AsinClamped(Word a1) { return callFloatVia(k3_0042CF10, game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {a1}); }
inline Object_6* GameTuning_GetSingleton(Word self) { return callVia<Object_6*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline float AirOpsHolder_ApproachSetback(Word self) { return callFloatVia(k3_006BA620, game::exe::fn::planes::setback, self); }
inline s32 Plane_ArmDirectionHoldHeadingScaled(Word self, Word a1, Word a2) { return callVia<s32>(k3_007C07A0, game::exe::fn::planes::BSP_Plane_ArmDirectionHoldHeadingScaled, self, {a1, a2}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
}
}
