// xeffects8581e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xeffects8581e0_types.h"

namespace game::xeffects8581e0 {
constexpr u32 kTable_CG = 0xD0D31C;   // table of functions
constexpr u32 kTable_Vt00D0D314 = 0xD0D314;   // table of functions
inline float& g_E0B588 = global<float>(0xE0B588);
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D30, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return call<s32>(0x428D70, self, {a1}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429090, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 Camera_ProjectWorldToScreenXY(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x43A870, self, edx_, {a1, a2}); }
template <class... A> s32 DiagnosticPrintf(A... a) { return call<s32>(0x4C7070, 0, {Word(a)...}); }
inline bool Gun_IsArtilleryKind(Word self) { return call<bool>(0x5459B0, self); }
inline Vec3* Math_HeadingToDirectionXZ(Word self, Word a1) { return call<Vec3*>(0x7BA2E0, self, {a1}); }
inline bool TurningGun_CanReachAngles(Word self, Word ebx_, Word a1, Word a2) { return callWith<bool>(0x85A8B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline float TurningGun_FilterHeadingToTraverse(Word self, Word ebx_, Word a1, Word a2) { return callWithFloat(0x85AB50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegisters<s32>(0x85F990, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline bool Gun_SolveGravityArc(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<bool>(0x955630, self, edx_, {a1, a2, a3, a4}); }
}
}
