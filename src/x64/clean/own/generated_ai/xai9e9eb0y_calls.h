// xai9e9eb0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9e9eb0y_types.h"

namespace game::xai9e9eb0y {
constexpr u32 kImport_GetCurrentProcess = game::exe::var::import::kernel32_GetCurrentProcess;   // import
constexpr u32 kImport_TerminateProcess = game::exe::var::import::kernel32_TerminateProcess;   // import
namespace exe {
inline s32 ShipAi_SetDesiredHeading(Word self, Word a1) { return callVia<s32>(k3_009E0040, game::exe::fn::shipAi::setDesiredHeading, self, {a1}); }
inline float ShipAiSubAttack_RangeToTarget(Word self) { return callFloatVia(k3_009E4A60, game::exe::fn::ships::BSP_ShipAiSubAttack_RangeToTarget, self); }
inline s32 SubmarineUnit_SetDepthLevelFromFlag(Word self) { return callVia<s32>(k3_009E4C70, game::exe::fn::ships::BSP_SubmarineUnit_SetDepthLevelFromFlag, self); }
inline s32 ShipAiSubAttack_RaisePeriscope(Word self, Word a1) { return callVia<s32>(k3_009E4D90, game::exe::fn::ships::BSP_ShipAiSubAttack_RaisePeriscope, self, {a1}); }
inline s32 ShipAiSubAttack_UpdatePeriscopeDepth(Word self) { return callVia<s32>(k3_009E4EE0, game::exe::fn::ships::BSP_ShipAiSubAttack_UpdatePeriscopeDepth, self); }
inline s32 ShipAiSubAttack_CollectTubes(Word self) { return callVia<s32>(k3_009E97B0, game::exe::fn::ships::BSP_ShipAiSubAttack_CollectTubes, self); }
inline s32 ShipAiSubAttack_RefreshTubeReadiness(Word self) { return callVia<s32>(k3_009E9DE0, game::exe::fn::ships::BSP_ShipAiSubAttack_RefreshTubeReadiness, self); }
inline s32 ShipAiSubAttack_RedrawFireBand(Word self) { return callVia<s32>(k3_009E9E50, game::exe::fn::render::BSP_ShipAiSubAttack_RedrawFireBand, self); }
inline s32 XLiveIpc_RunLoop(Word self) { return callVia<s32>(k3_00A4BE50, game::exe::fn::network::BSP_XLiveIpc_RunLoop, self); }
inline ShipAiSubAttack* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<ShipAiSubAttack*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_HeadingAngle(Word self) { return callFloatVia(k3_00414EB0, game::exe::fn::other::BSP_Geometry_HeadingAngle, self); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00419510, game::exe::fn::other::BSP_Vector3f_Normalize, self, edx_); }
inline Vec3* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_00427C90, game::exe::fn::other::BSP_Vector3f_SubtractTo, self, {a1, a2}); }
inline Vector3f* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vector3f*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 SubmarineUnit_SetDepthLevel(Word self, Word a1) { return callVia<s32>(k3_008528B0, game::exe::fn::shipAi::setDepthLevel, self, {a1}); }
}
}
