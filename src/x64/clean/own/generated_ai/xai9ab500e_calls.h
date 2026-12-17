// xai9ab500e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ab500e_types.h"

namespace game::xai9ab500e {
constexpr u32 kTable_BotApproachDropKamikaze = game::exe::var::rdata::rdata_D1FB00;   // table of functions
constexpr u32 kTable_BotApproachKamikaze = game::exe::var::rdata::rdata_D1FAF4;   // table of functions
constexpr u32 kText_DropKamikaze_attackrun = game::exe::var::text::DropKamikaze_attackrun;   // "DropKamikaze/attackrun"
constexpr u32 kText_DropKamikaze_done = game::exe::var::text::DropKamikaze_done;   // "DropKamikaze/done"
constexpr u32 kText_DropKamikaze_goAway = game::exe::var::text::DropKamikaze_goAway;   // "DropKamikaze/goAway"
constexpr u32 kText_DropKamikaze_prepare = game::exe::var::text::DropKamikaze_prepare;   // "DropKamikaze/prepare"
constexpr u32 kText_DropKamikaze_release = game::exe::var::text::DropKamikaze_release;   // "DropKamikaze/release"
constexpr u32 kText_attackDist = game::exe::var::text::attackDist;   // "attackDist"
constexpr u32 kText_currentAvoidFlag = game::exe::var::text::currentAvoidFlag;   // "currentAvoidFlag"
constexpr u32 kText_follow_DropKamikaze = game::exe::var::text::follow_DropKamikaze;   // "follow (DropKamikaze)"
constexpr u32 kText_insideAttackRange = game::exe::var::text::insideAttackRange;   // "insideAttackRange"
constexpr u32 kText_moveto_DropKamikaze = game::exe::var::text::moveto_DropKamikaze;   // "moveto (DropKamikaze)"
constexpr u32 kText_startDist = game::exe::var::text::startDist;   // "startDist"
constexpr u32 kText_targetDist = game::exe::var::text::targetDist;   // "targetDist"
constexpr u32 kText_targetHdg = game::exe::var::text::targetHdg;   // "targetHdg"
constexpr u32 kText_targetLock = game::exe::var::text::targetLock_D1FB5C;   // "targetLock"
inline Vec3& g_F87574 = global<Vec3>(game::exe::var::nowhere);
namespace exe {
inline s32 BotTaskDogfight_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A9810, game::exe::fn::ai::BSP_BotTaskDogfight_Construct, self, {a1, a2}); }
inline s32 BotTaskDogfight_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009AB3D0, game::exe::fn::ai::BSP_BotTaskDogfight_ConstructFromStream, self, {a1, a2}); }
inline s32 BotTaskDogfight_CreateForSquadron(Word self, Word edx_) { return callRegistersVia<s32>(k3_009AB490, game::exe::fn::ai::BSP_BotTaskDogfight_CreateForSquadron, self, edx_); }
inline s32 BotTaskDogfight_Create(Word self, Word edx_) { return callRegistersVia<s32>(k3_009AB500, game::exe::fn::ai::BSP_BotTaskDogfight_Create, self, edx_); }
inline s32 BotApproachKamikaze_RedrawAltitudes(Word self) { return callVia<s32>(k3_009AB850, game::exe::fn::render::BSP_BotApproachKamikaze_RedrawAltitudes, self); }
inline s32 BotApproachKamikaze_RedrawAimError(Word self) { return callVia<s32>(k3_009ABF60, game::exe::fn::render::BSP_BotApproachKamikaze_RedrawAimError, self); }
inline float BotApproachKamikaze_DistanceToAimPoint(Word self) { return callFloatVia(k3_009AC0B0, game::exe::fn::other::BSP_BotApproachKamikaze_DistanceToAimPoint, self); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline s32 BotApproachTargetRef_PickBodyFrameAimOffset(Word self) { return callVia<s32>(k3_009FA260, game::exe::fn::ai::BSP_BotApproachTargetRef_PickBodyFrameAimOffset, self); }
inline s32 BotApproachTargetRef_SetAimError(Word self, Word a1) { return callVia<s32>(k3_009FA380, game::exe::fn::ai::BSP_BotApproachTargetRef_SetAimError, self, {a1}); }
inline s32 BotApproachTargetRef_Construct(Word self, Word a1) { return callVia<s32>(k3_009FB200, game::exe::fn::ai::BSP_BotApproachTargetRef_Construct, self, {a1}); }
inline s32 BotApproachTargetRef_ConstructFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009FB3E0, game::exe::fn::ai::BSP_BotApproachTargetRef_ConstructFromStream, self, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD4FE0, game::exe::fn::files::BSP_ArchiveReaderRef_Open, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Object_10* GameTuning_GetSingleton(Word self) { return callVia<Object_10*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
}
}
