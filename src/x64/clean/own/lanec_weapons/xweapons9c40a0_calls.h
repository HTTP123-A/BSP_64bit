// xweapons9c40a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons9c40a0_types.h"

namespace game::xweapons9c40a0 {
constexpr u32 kText_retreat = game::exe::var::text::retreat;   // "retreat"
constexpr u32 kText_strafe = game::exe::var::text::strafe;   // "strafe"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline float& g_F8A5E0 = global<float>(game::exe::var::data::data_F8A5E0);
inline float& g_F8A5E4 = global<float>(game::exe::var::data::data_F8A5E4);
inline float& g_F8A5E8 = global<float>(game::exe::var::data::data_F8A5E8);
inline float& g_F8A5EC = global<float>(game::exe::var::data::data_F8A5EC);
inline u32& g_F8A5F0 = global<u32>(game::exe::var::data::data_F8A5F0);
inline float& g_F8A5F4 = global<float>(game::exe::var::data::data_F8A5F4);
inline float& g_F8A5F8 = global<float>(game::exe::var::data::data_F8A5F8);
inline float& g_F8A5FC = global<float>(game::exe::var::data::data_F8A5FC);
inline float& g_F8A600 = global<float>(game::exe::var::data::data_F8A600);
inline u8& g_F8A604 = global<u8>(game::exe::var::data::data_F8A604);
inline float& g_F8A608 = global<float>(game::exe::var::data::data_F8A608);
inline float& g_F8A60C = global<float>(game::exe::var::data::data_F8A60C);
inline float& g_F8A610 = global<float>(game::exe::var::data::data_F8A610);
inline float& g_F8A614 = global<float>(game::exe::var::data::data_F8A614);
inline u8& g_F8A618 = global<u8>(game::exe::var::data::data_F8A618);
inline float& g_F8A61C = global<float>(game::exe::var::data::data_F8A61C);
inline float& g_F8A620 = global<float>(game::exe::var::data::data_F8A620);
inline float& g_F8A624 = global<float>(game::exe::var::data::data_F8A624);
inline float& g_F8A628 = global<float>(game::exe::var::data::data_F8A628);
inline u32& g_F8A62C = global<u32>(game::exe::var::data::data_F8A62C);
inline float& g_F8A630 = global<float>(game::exe::var::data::data_F8A630);
inline float& g_F8A634 = global<float>(game::exe::var::data::data_F8A634);
inline float& g_F8A638 = global<float>(game::exe::var::data::data_F8A638);
inline float& g_F8A63C = global<float>(game::exe::var::data::data_F8A63C);
inline u32& g_F8A640 = global<u32>(game::exe::var::data::data_F8A640);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, self); }
inline s32 function_99B6E0() { return callVia<s32>(k3_0099B6E0, game::exe::fn::AI::fn_99B6E0, 0); }
inline s32 BotStateFollow_Exit(Word self) { return callVia<s32>(k3_009BDE40, game::exe::fn::other::BSP_BotStateFollow_Exit, self); }
inline float BotDiveBomb_AimHeading(Word self) { return callFloatVia(k3_009C4F80, game::exe::fn::weapons::BSP_BotDiveBomb_AimHeading, self); }
inline s32 PilotBot_CommandPitchToPoint_Provisional(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9ED0, game::exe::fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional, self, {a1, a2}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline Object_4* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_4*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Object_23* GameTuning_GetSingleton(Word self) { return callVia<Object_23*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline Unit* Unit_RequestOrdnanceRelease(Word self) { return callVia<Unit*>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_007F0280, game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_4* DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<Object_4*>(k3_0085F990, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline Object_4* DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<Object_4*>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
}
}
