// xai9bc960e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9bc960e_types.h"

namespace game::xai9bc960e {
constexpr u32 kTable_BotApproachMoveOnPath = game::exe::var::rdata::rdata_D208F8;   // table of functions
constexpr u32 kTable_BotApproachMoveOnPath_ = game::exe::var::rdata::rdata_D208F4;   // table of functions
constexpr u32 kTable_BotApproachMoveOnPath__ = game::exe::var::rdata::rdata_D208BC;   // table of functions
constexpr u32 kTable_BotStateMoveOnPathCircle = game::exe::var::rdata::rdata_D208D8;   // table of functions
constexpr u32 kTable_BotTaskMoveOnPath = game::exe::var::rdata::rdata_D20904;   // table of functions
constexpr u32 kTable_BotTaskMoveOnPath_ = game::exe::var::rdata::rdata_D20900;   // table of functions
constexpr u32 kText_circle_path = game::exe::var::text::circle_path;   // "circle (path)"
constexpr u32 kText_follow_path = game::exe::var::text::follow_path;   // "follow (path)"
constexpr u32 kText_path_path = game::exe::var::text::path_path;   // "path (path)"
inline float& g_F8A508 = global<float>(game::exe::var::data::data_F8A508);
inline float& g_F8A50C = global<float>(game::exe::var::data::data_F8A50C);
inline float& g_F8A510 = global<float>(game::exe::var::data::data_F8A510);
inline float& g_F8A514 = global<float>(game::exe::var::data::data_F8A514);
inline u8& g_F8A518 = global<u8>(game::exe::var::data::data_F8A518);
inline float& g_F8A51C = global<float>(game::exe::var::data::data_F8A51C);
inline float& g_F8A520 = global<float>(game::exe::var::data::data_F8A520);
inline float& g_F8A524 = global<float>(game::exe::var::data::data_F8A524);
inline float& g_F8A528 = global<float>(game::exe::var::data::data_F8A528);
inline u8& g_F8A52C = global<u8>(game::exe::var::data::data_F8A52C);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, self); }
inline s32 function_99B6E0() { return callVia<s32>(k3_0099B6E0, game::exe::fn::AI::fn_99B6E0, 0); }
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, game::exe::fn::ai::BSP_BotTask_CommandedHeading, self); }
inline s32 BotApproachMoveOnPath_Construct(Word self, Word a1) { return callVia<s32>(k3_009BC780, game::exe::fn::other::BSP_BotApproachMoveOnPath_Construct, self, {a1}); }
inline s32 BotApproachMoveOnPath_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BC7E0, game::exe::fn::files::BSP_BotApproachMoveOnPath_ConstructFromStream, self, {a1, a2}); }
inline BotStateMoveOnPathCircle* BotStateMoveOnPathCircle_Construct(Word self, Word a1) { return callVia<BotStateMoveOnPathCircle*>(k3_009BC960, game::exe::fn::other::BSP_BotStateMoveOnPathCircle_Construct, self, {a1}); }
inline BotApproachMoveOnPath* BotApproachMoveOnPath_ConstructWithStates(Word self, Word a1) { return callVia<BotApproachMoveOnPath*>(k3_009BCC60, game::exe::fn::other::BSP_BotApproachMoveOnPath_ConstructWithStates, self, {a1}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline float BotApproach_CircleSteer(Word self, Word a1, Word a2, Word a3, Word a4) { return callFloatVia(k3_009FBB20, game::exe::fn::other::BSP_BotApproach_CircleSteer, self, {a1, a2, a3, a4}); }
inline s32 BotApproach_RefreshPathLeg(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FD050, game::exe::fn::other::BSP_BotApproach_RefreshPathLeg, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline Object_12* GameTuning_GetSingleton(Word self) { return callVia<Object_12*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline Object_20* WeaponDirector_CommandPathCursor(Word self, Word a1) { return callVia<Object_20*>(k3_0071BFF0, game::exe::fn::planes::pathOfOrder, self, {a1}); }
inline s32 WeaponDirector_EndCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071E430, game::exe::fn::weaponDirector::endCommand, self, {a1, a2}); }
inline s32 PathObject_GetEntity(Word self) { return callVia<s32>(k3_007ACA30, game::exe::fn::other::BSP_PathObject_GetEntity, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline s32 DebugDraw_Circle64(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00860710, game::exe::fn::render::BSP_DebugDraw_Circle64, self, edx_, {a1}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
}
}
