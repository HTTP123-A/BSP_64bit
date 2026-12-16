// xweapons9c40a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons9c40a0_types.h"

namespace game::xweapons9c40a0 {
constexpr u32 kText_retreat = 0xCFB5D4;   // "retreat"
constexpr u32 kText_strafe = 0xCFB4D0;   // "strafe"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline float& g_F8A5E0 = global<float>(0xF8A5E0);
inline float& g_F8A5E4 = global<float>(0xF8A5E4);
inline float& g_F8A5E8 = global<float>(0xF8A5E8);
inline float& g_F8A5EC = global<float>(0xF8A5EC);
inline u32& g_F8A5F0 = global<u32>(0xF8A5F0);
inline float& g_F8A5F4 = global<float>(0xF8A5F4);
inline float& g_F8A5F8 = global<float>(0xF8A5F8);
inline float& g_F8A5FC = global<float>(0xF8A5FC);
inline float& g_F8A600 = global<float>(0xF8A600);
inline u8& g_F8A604 = global<u8>(0xF8A604);
inline float& g_F8A608 = global<float>(0xF8A608);
inline float& g_F8A60C = global<float>(0xF8A60C);
inline float& g_F8A610 = global<float>(0xF8A610);
inline float& g_F8A614 = global<float>(0xF8A614);
inline u8& g_F8A618 = global<u8>(0xF8A618);
inline float& g_F8A61C = global<float>(0xF8A61C);
inline float& g_F8A620 = global<float>(0xF8A620);
inline float& g_F8A624 = global<float>(0xF8A624);
inline float& g_F8A628 = global<float>(0xF8A628);
inline u32& g_F8A62C = global<u32>(0xF8A62C);
inline float& g_F8A630 = global<float>(0xF8A630);
inline float& g_F8A634 = global<float>(0xF8A634);
inline float& g_F8A638 = global<float>(0xF8A638);
inline float& g_F8A63C = global<float>(0xF8A63C);
inline u32& g_F8A640 = global<u32>(0xF8A640);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, 0x99B630, self); }
inline s32 function_99B6E0() { return call<s32>(0x99B6E0, 0); }
inline s32 BotStateFollow_Exit(Word self) { return callVia<s32>(k3_009BDE40, 0x9BDE40, self); }
inline float BotDiveBomb_AimHeading(Word self) { return callFloat(0x9C4F80, self); }
inline s32 PilotBot_CommandPitchToPoint_Provisional(Word self, Word a1, Word a2) { return call<s32>(0x9F9ED0, self, {a1, a2}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, 0x9FABE0, self, {a1, a2}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline Object_4* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_4*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_23* GameTuning_GetSingleton(Word self) { return call<Object_23*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline Unit* Unit_RequestOrdnanceRelease(Word self) { return callVia<Unit*>(k3_007BBBA0, 0x7BBBA0, self); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x7F0280, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_4* DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<Object_4*>(k3_0085F990, 0x85F990, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline Object_4* DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<Object_4*>(0x860BE0, self, edx_, {a1, a2, a3}); }
}
}
