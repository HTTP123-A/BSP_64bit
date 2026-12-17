// xeffects8581e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects8581e0_types.h"

namespace game::xeffects8581e0 {
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_D0D31C;   // table of functions
constexpr u32 kTable_Vt00D0D314 = game::exe::var::rdata::rdata_D0D314;   // table of functions
inline float& g_E0B588 = global<float>(game::exe::var::torpedoYawSearch);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 Camera_ProjectWorldToScreenXY(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0043A870, game::exe::fn::camera::BSP_Camera_ProjectWorldToScreenXY, self, edx_, {a1, a2}); }
template <class... A> s32 DiagnosticPrintf(A... a) { return callVia<s32>(k3_004C7070, game::exe::fn::other::BSP_DiagnosticPrintf, 0, {Word(a)...}); }
inline bool Gun_IsArtilleryKind(Word self) { return callVia<bool>(k3_005459B0, game::exe::fn::gun::isArtillery, self); }
inline Vec3* Math_HeadingToDirectionXZ(Word self, Word a1) { return callVia<Vec3*>(k3_007BA2E0, game::exe::fn::other::BSP_Math_HeadingToDirectionXZ, self, {a1}); }
inline bool TurningGun_CanReachAngles(Word self, Word ebx_, Word a1, Word a2) { return callWith<bool>(game::exe::fn::weapons::BSP_TurningGun_CanReachAngles, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline float TurningGun_FilterHeadingToTraverse(Word self, Word ebx_, Word a1, Word a2) { return callWithFloat(game::exe::fn::weapons::BSP_TurningGun_FilterHeadingToTraverse, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline bool Gun_SolveGravityArc(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<bool>(k3_00955630, game::exe::fn::weapons::BSP_Gun_SolveGravityArc, self, edx_, {a1, a2, a3, a4}); }
}
}
