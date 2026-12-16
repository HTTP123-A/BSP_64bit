// xai9e9eb0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9e9eb0y_types.h"

namespace game::xai9e9eb0y {
constexpr u32 kImport_GetCurrentProcess = 0xCE2228;   // import
constexpr u32 kImport_TerminateProcess = 0xCE2224;   // import
namespace exe {
inline s32 ShipAi_SetDesiredHeading(Word self, Word a1) { return call<s32>(0x9E0040, self, {a1}); }
inline float ShipAiSubAttack_RangeToTarget(Word self) { return callFloatVia(k3_009E4A60, 0x9E4A60, self); }
inline s32 SubmarineUnit_SetDepthLevelFromFlag(Word self) { return callVia<s32>(k3_009E4C70, 0x9E4C70, self); }
inline s32 ShipAiSubAttack_RaisePeriscope(Word self, Word a1) { return callVia<s32>(k3_009E4D90, 0x9E4D90, self, {a1}); }
inline s32 ShipAiSubAttack_UpdatePeriscopeDepth(Word self) { return callVia<s32>(k3_009E4EE0, 0x9E4EE0, self); }
inline s32 ShipAiSubAttack_CollectTubes(Word self) { return callVia<s32>(k3_009E97B0, 0x9E97B0, self); }
inline s32 ShipAiSubAttack_RefreshTubeReadiness(Word self) { return callVia<s32>(k3_009E9DE0, 0x9E9DE0, self); }
inline s32 ShipAiSubAttack_RedrawFireBand(Word self) { return callVia<s32>(k3_009E9E50, 0x9E9E50, self); }
inline s32 XLiveIpc_RunLoop(Word self) { return callVia<s32>(k3_00A4BE50, 0xA4BE50, self); }
inline ShipAiSubAttack* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<ShipAiSubAttack*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_HeadingAngle(Word self) { return callFloat(0x414EB0, self); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegisters<Vec3*>(0x419510, self, edx_); }
inline Vec3* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return call<Vec3*>(0x427C90, self, {a1, a2}); }
inline Vector3f* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vector3f*>(0x427EB0, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 SubmarineUnit_SetDepthLevel(Word self, Word a1) { return callVia<s32>(k3_008528B0, 0x8528B0, self, {a1}); }
}
}
