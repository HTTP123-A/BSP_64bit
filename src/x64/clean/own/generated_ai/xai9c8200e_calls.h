// xai9c8200e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9c8200e_types.h"

namespace game::xai9c8200e {
constexpr u32 kTable_Vt00D20E84 = game::exe::var::rdata::rdata_D20E84;   // table of functions
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline Ref<World>& g_E188A8 = global<Ref<World>>(game::exe::var::theGame);
inline float& g_F8A5BC = global<float>(game::exe::var::data::data_F8A5BC);
inline float& g_F8A5C0 = global<float>(game::exe::var::data::data_F8A5C0);
inline float& g_F8A5C4 = global<float>(game::exe::var::data::data_F8A5C4);
inline float& g_F8A5C8 = global<float>(game::exe::var::data::data_F8A5C8);
inline float& g_F8A5CC = global<float>(game::exe::var::data::data_F8A5CC);
inline float& g_F8A5D0 = global<float>(game::exe::var::data::data_F8A5D0);
inline float& g_F8A5D4 = global<float>(game::exe::var::data::data_F8A5D4);
inline float& g_F8A5D8 = global<float>(game::exe::var::data::data_F8A5D8);
inline u8& g_F8A5DC = global<u8>(game::exe::var::data::data_F8A5DC);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, self); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline s32 BotTaskDiveBomb_DestructApproachBlock(Word self) { return callVia<s32>(k3_009C70A0, game::exe::fn::weapons::BSP_BotTaskDiveBomb_DestructApproachBlock, self); }
inline s32 BotTaskDiveBomb_SetState(Word self, Word a1) { return callVia<s32>(k3_009C82D0, game::exe::fn::weapons::BSP_BotTaskDiveBomb_SetState, self, {a1}); }
inline s32 BotApproachZone_RefreshZone(Word self) { return callVia<s32>(k3_009C8D40, game::exe::fn::other::BSP_BotApproachZone_RefreshZone, self); }
inline s32 BotApproachZone_RefreshTarget(Word self) { return callVia<s32>(k3_009C8F40, game::exe::fn::ai::BSP_BotApproachZone_RefreshTarget, self); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline Object_13* GameTuning_GetSingleton(Word self) { return callVia<Object_13*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline Object_11* function_489C40(Word self, Word a1) { return callVia<Object_11*>(k3_00489C40, game::exe::fn::border::exitAt, self, {a1}); }
inline Object_11* World_FindClosestBorderZone(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_11*>(k3_004C7730, game::exe::fn::planes::nearestExit, self, {a1, a2, a3, a4}); }
inline bool Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<bool>(k3_0071C4F0, game::exe::fn::planes::isOutsideMap, self, {a1}); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, game::exe::fn::ai::BSP_BotTask_DestructBase_007b4030, self); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
}
}
