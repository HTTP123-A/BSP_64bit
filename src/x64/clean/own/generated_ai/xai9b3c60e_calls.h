// xai9b3c60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b3c60e_types.h"

namespace game::xai9b3c60e {
constexpr u32 kTable_BotApproachLevelBomb = 0xD200A8;   // table of functions
constexpr u32 kTable_BotStateLevelBombAttackRun = 0xD20100;   // table of functions
constexpr u32 kTable_BotTaskLand = 0xD1FFA0;   // table of functions
constexpr u32 kTable_BotTaskLand_ = 0xD1FF94;   // table of functions
constexpr u32 kTable_BotTaskLand__ = 0xD1FF90;   // table of functions
constexpr u32 kText_LevelBomb_aim = 0xD20040;   // "LevelBomb/aim"
constexpr u32 kText_LevelBomb_attackrun = 0xD20064;   // "LevelBomb/attackrun"
constexpr u32 kText_LevelBomb_goaway = 0xD20050;   // "LevelBomb/goaway"
constexpr u32 kText_LevelBomb_prepare = 0xD2002C;   // "LevelBomb/prepare"
constexpr u32 kText_LevelBomb_release = 0xD20018;   // "LevelBomb/release"
constexpr u32 kText_follow_LevelBomb = 0xD20078;   // "follow (LevelBomb)"
constexpr u32 kText_moveto_LevelBomb = 0xD2008C;   // "moveto (LevelBomb)"
constexpr u32 kText_spd_f = 0xD20010;   // " spd:%f"
namespace exe {
inline s32 BotTask_UpdateCruiseProfileBase() { return call<s32>(0x99B660, 0); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, 0x99C8B0, self, {a1, a2, a3}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline BotStateLandBegin* BotTaskLand_PickCruiseState(Word self) { return callVia<BotStateLandBegin*>(k3_009AFA50, 0x9AFA50, self); }
inline s32 BotTaskLand_ConstructApproachBlockFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B3040, 0x9B3040, self, {a1, a2}); }
inline s32 BotTaskLand_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B3240, 0x9B3240, self, {a1, a2}); }
inline bool BotStateLandFinal_ParkRule(Word self) { return callVia<bool>(k3_009B3370, 0x9B3370, self); }
inline s32 BotTaskLand_SwitchState(Word self, Word a1) { return call<s32>(0x9B3680, self, {a1}); }
inline s32 BotTaskLand_StateRuleParkEdge(Word self) { return call<s32>(0x9B3770, self); }
inline bool BotStateLandBegin_FinalRule(Word self) { return callVia<bool>(k3_009B3C00, 0x9B3C00, self); }
inline BotTaskLand* BotTaskLand_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<BotTaskLand*>(k3_009B4120, 0x9B4120, self, {a1, a2}); }
inline s32 BotApproachLevelBomb_RedrawAimError(Word self) { return callVia<s32>(k3_009B4400, 0x9B4400, self); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, 0x9F9CE0, self, {a1, a2}); }
inline s32 BotApproachTargetRef_SetAimError(Word self, Word a1) { return callVia<s32>(k3_009FA380, 0x9FA380, self, {a1}); }
inline s32 BotApproachTargetRef_Construct(Word self, Word a1) { return call<s32>(0x9FB200, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, 0x411170, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_5* GameTuning_GetSingleton(Word self) { return call<Object_5*>(0x42E740, self); }
template <class... A> s32 FormatString256(A... a) { return call<s32>(0x4B8490, 0, {Word(a)...}); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_String_AppendPtrCount(Word self, Word a1, Word a2) { return call<s32>(0x7B7CC0, self, {a1, a2}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<s32>(0x7B7E70, 0, {a1, a2, a3}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline float Unit_LongestRackStickTime(Word self) { return callFloat(0x7C1FB0, self); }
}
}
