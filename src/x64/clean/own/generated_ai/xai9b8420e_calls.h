// xai9b8420e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b8420e_types.h"

namespace game::xai9b8420e {
constexpr u32 kTable_BotTaskLevelBomb = 0xD2020C;   // table of functions
constexpr u32 kTable_BotTaskLevelBomb_ = 0xD20208;   // table of functions
constexpr u32 kText_state_moveTo = 0xD1F720;   // "_state_moveTo"
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
namespace exe {
inline s32 BotTask_UpdateCruiseProfileBase() { return call<s32>(0x99B660, 0); }
inline s32 BotTask_AbandonIfStale(Word self) { return callVia<s32>(k3_0099B740, 0x99B740, self); }
inline bool BotTask_BreakOffAllowedForUnit(Word self) { return callVia<bool>(k3_0099C230, 0x99C230, self); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, 0x99C8B0, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, 0x99D060, self, {a1}); }
inline s32 BotTaskLevelBomb_DestructApproachBlock(Word self) { return call<s32>(0x9B6480, self); }
inline s32 BotTaskLevelBomb_ConstructApproachBlockFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B77C0, 0x9B77C0, self, {a1, a2}); }
inline s32 BotTaskLevelBomb_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B7990, 0x9B7990, self, {a1, a2}); }
inline bool BotStateLevelBombPrepare_IsWaiting(Word self) { return call<bool>(0x9B7A80, self); }
inline bool BotStateLevelBombGoAway_IsClear(Word self) { return callVia<bool>(k3_009B7AB0, 0x9B7AB0, self); }
inline bool BotStateLevelBombAim_ShouldRelease(Word self) { return callVia<bool>(k3_009B7B10, 0x9B7B10, self); }
inline bool BotStateLevelBombAim_ShouldAbort(Word self) { return callVia<bool>(k3_009B7B40, 0x9B7B40, self); }
inline bool BotTaskLevelBomb_IsAttackState(Word self, Word a1) { return callVia<bool>(k3_009B7B70, 0x9B7B70, self, {a1}); }
inline s32 BotApproachLevelBomb_Update(Word self, Word a1) { return call<s32>(0x9B7C90, self, {a1}); }
inline s32 BotTaskLevelBomb_SetState(Word self, Word a1) { return call<s32>(0x9B84A0, self, {a1}); }
inline s32 BotApproachLevelBomb_Save(Word self, Word a1) { return call<s32>(0x9B84E0, self, {a1}); }
inline s32 BotTaskLevelBomb_EnterAttackState(Word self) { return callVia<s32>(k3_009B8820, 0x9B8820, self); }
inline s32 BotTaskLevelBomb_UpdateState(Word self, Word a1) { return callVia<s32>(k3_009B88F0, 0x9B88F0, self, {a1}); }
inline BotTaskLevelBomb* BotTaskLevelBomb_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<BotTaskLevelBomb*>(k3_009B8EE0, 0x9B8EE0, self, {a1, a2}); }
inline s32 BotStateMoveTo_SetRanges(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BDE80, 0x9BDE80, self, {a1, a2, a3}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, 0x9BE3E0, self); }
inline s32 BotApproach_SaveAltitudeLeg(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BEAA0, 0x9BEAA0, self, {a1, a2, a3}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD5010, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, 0x411170, self, {a1, a2}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, 0x411450, self, {a1, a2}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_12* GameTuning_GetSingleton(Word self) { return call<Object_12*>(0x42E740, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, 0x7B4030, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline Unit* Unit_RequestOrdnanceRelease(Word self) { return callVia<Unit*>(k3_007BBBA0, 0x7BBBA0, self); }
}
}
