// xai9ab500e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ab500e_types.h"

namespace game::xai9ab500e {
constexpr u32 kTable_BotApproachDropKamikaze = 0xD1FB00;   // table of functions
constexpr u32 kTable_BotApproachKamikaze = 0xD1FAF4;   // table of functions
constexpr u32 kText_DropKamikaze_attackrun = 0xD1FA64;   // "DropKamikaze/attackrun"
constexpr u32 kText_DropKamikaze_done = 0xD1FA90;   // "DropKamikaze/done"
constexpr u32 kText_DropKamikaze_goAway = 0xD1FA7C;   // "DropKamikaze/goAway"
constexpr u32 kText_DropKamikaze_prepare = 0xD1FA4C;   // "DropKamikaze/prepare"
constexpr u32 kText_DropKamikaze_release = 0xD1FA34;   // "DropKamikaze/release"
constexpr u32 kText_attackDist = 0xD1FB44;   // "attackDist"
constexpr u32 kText_currentAvoidFlag = 0xD1FB04;   // "currentAvoidFlag"
constexpr u32 kText_follow_DropKamikaze = 0xD1FAA4;   // "follow (DropKamikaze)"
constexpr u32 kText_insideAttackRange = 0xD1FB24;   // "insideAttackRange"
constexpr u32 kText_moveto_DropKamikaze = 0xD1FABC;   // "moveto (DropKamikaze)"
constexpr u32 kText_startDist = 0xD1FB50;   // "startDist"
constexpr u32 kText_targetDist = 0xD1FB38;   // "targetDist"
constexpr u32 kText_targetHdg = 0xD1FB18;   // "targetHdg"
constexpr u32 kText_targetLock = 0xD1FB5C;   // "targetLock"
inline Vec3& g_F87574 = global<Vec3>(0xF87574);
namespace exe {
inline s32 BotTaskDogfight_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A9810, 0x9A9810, self, {a1, a2}); }
inline s32 BotTaskDogfight_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009AB3D0, 0x9AB3D0, self, {a1, a2}); }
inline s32 BotTaskDogfight_CreateForSquadron(Word self, Word edx_) { return callRegistersVia<s32>(k3_009AB490, 0x9AB490, self, edx_); }
inline s32 BotTaskDogfight_Create(Word self, Word edx_) { return callRegistersVia<s32>(k3_009AB500, 0x9AB500, self, edx_); }
inline s32 BotApproachKamikaze_RedrawAltitudes(Word self) { return callVia<s32>(k3_009AB850, 0x9AB850, self); }
inline s32 BotApproachKamikaze_RedrawAimError(Word self) { return call<s32>(0x9ABF60, self); }
inline float BotApproachKamikaze_DistanceToAimPoint(Word self) { return callFloatVia(k3_009AC0B0, 0x9AC0B0, self); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, 0x9F9CE0, self, {a1, a2}); }
inline s32 BotApproachTargetRef_PickBodyFrameAimOffset(Word self) { return callVia<s32>(k3_009FA260, 0x9FA260, self); }
inline s32 BotApproachTargetRef_SetAimError(Word self, Word a1) { return callVia<s32>(k3_009FA380, 0x9FA380, self, {a1}); }
inline s32 BotApproachTargetRef_Construct(Word self, Word a1) { return call<s32>(0x9FB200, self, {a1}); }
inline s32 BotApproachTargetRef_ConstructFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009FB3E0, 0x9FB3E0, self, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD4FE0, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Object_10* GameTuning_GetSingleton(Word self) { return call<Object_10*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
}
}
