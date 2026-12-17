// xai7b3dd0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai7b3dd0_types.h"

namespace game::xai7b3dd0 {
constexpr u32 kTable_BotCondition = game::exe::var::rdata::rdata_D05870;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline float& g_F871F4 = global<float>(game::exe::var::data::data_F871F4);
inline float& g_F871F8 = global<float>(game::exe::var::data::data_F871F8);
inline float& g_F871FC = global<float>(game::exe::var::data::data_F871FC);
inline float& g_F87200 = global<float>(game::exe::var::data::data_F87200);
inline u32& g_F87204 = global<u32>(game::exe::var::data::data_F87204);
inline float& g_F87208 = global<float>(game::exe::var::data::data_F87208);
inline float& g_F8720C = global<float>(game::exe::var::data::data_F8720C);
inline float& g_F87210 = global<float>(game::exe::var::data::data_F87210);
inline float& g_F87214 = global<float>(game::exe::var::data::data_F87214);
inline u8& g_F87218 = global<u8>(game::exe::var::data::data_F87218);
inline float& g_F8721C = global<float>(game::exe::var::data::data_F8721C);
inline float& g_F87220 = global<float>(game::exe::var::data::data_F87220);
inline float& g_F87224 = global<float>(game::exe::var::data::data_F87224);
inline float& g_F87228 = global<float>(game::exe::var::data::data_F87228);
inline u8& g_F8722C = global<u8>(game::exe::var::data::data_F8722C);
inline float& g_F87230 = global<float>(game::exe::var::data::data_F87230);
inline float& g_F87234 = global<float>(game::exe::var::data::data_F87234);
inline float& g_F87238 = global<float>(game::exe::var::data::data_F87238);
inline float& g_F8723C = global<float>(game::exe::var::data::data_F8723C);
inline u32& g_F87240 = global<u32>(game::exe::var::data::data_F87240);
inline float& g_F87244 = global<float>(game::exe::var::data::data_F87244);
inline float& g_F87248 = global<float>(game::exe::var::data::data_F87248);
inline float& g_F8724C = global<float>(game::exe::var::data::data_F8724C);
inline float& g_F87250 = global<float>(game::exe::var::data::data_F87250);
inline u32& g_F87254 = global<u32>(game::exe::var::data::data_F87254);
inline s32& g_F87294 = global<s32>(game::exe::var::data::data_F87294);
inline u32& g_F876B0 = global<u32>(game::exe::var::stepNumber);
namespace exe {
inline s32 PilotBot_PrependActiveTask(Word self, Word a1) { return callVia<s32>(k3_00999F50, game::exe::fn::planes::BSP_PilotBot_PrependActiveTask, self, {a1}); }
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, self); }
inline s32 function_99B6E0() { return callVia<s32>(k3_0099B6E0, game::exe::fn::AI::fn_99B6E0, 0); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, game::exe::fn::ai::BSP_BotTask_CommandedHeading, self); }
inline s32 BotTask_MakeTightTurn(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_009BC030, game::exe::fn::ai::BSP_BotTask_MakeTightTurn, self, edx_, {a1}); }
inline s32 BotTask_MakeFlikFlak(Word self, Word edx_) { return callRegistersVia<s32>(k3_009BC0A0, game::exe::fn::weapons::BSP_BotTask_MakeFlikFlak, self, edx_); }
inline s32 PilotBot_CommandPitchToPoint_Provisional(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9ED0, game::exe::fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional, self, {a1, a2}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 PilotBot_CommandCruiseAltitude(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FBA50, game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude, self, {a1, a2, a3, a4}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Object_8* GameTuning_GetSingleton(Word self) { return callVia<Object_8*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 Matrix_SetRotationFromEuler(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00467050, game::exe::fn::matrix::setRotationFromEuler, self, {a1, a2, a3}); }
inline s32 BotStateRocketGoAway_ReplanPitch(Word self) { return callVia<s32>(k3_007B59D0, game::exe::fn::weapons::BSP_BotStateRocketGoAway_ReplanPitch, self); }
inline s32 BotStateRocketGoAway_ReplanBank(Word self) { return callVia<s32>(k3_007B5AF0, game::exe::fn::weapons::BSP_BotStateRocketGoAway_ReplanBank, self); }
inline float Unit_LargestAaGunRange(Word self) { return callFloatVia(k3_007B5BE0, game::exe::fn::weapons::BSP_Unit_LargestAaGunRange, self); }
inline s32 BotCondition_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_007B5C70, game::exe::fn::other::BSP_BotCondition_ConstructBase, self, {a1}); }
inline BotCondition* BotCondition_PointOffNose_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<BotCondition*>(k3_007B5D30, game::exe::fn::other::BSP_BotCondition_PointOffNose_Construct, self, {a1, a2, a3, a4}); }
inline s32 BotCondition_PointDistance_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B5E20, game::exe::fn::other::BSP_BotCondition_PointDistance_Construct, self, {a1, a2, a3}); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_007F0280, game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_8* DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<Object_8*>(k3_0085F990, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline Object_8* DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<Object_8*>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
}
}
