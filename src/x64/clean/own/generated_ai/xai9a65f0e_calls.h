// xai9a65f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a65f0e_types.h"

namespace game::xai9a65f0e {
constexpr u32 kTable_AirOps = 0xCF6514;   // table of functions
constexpr u32 kTable_BotApproachDogfight = 0xD1F844;   // table of functions
constexpr u32 kTable_BotStateDogfightAttackRun = 0xD1F8B0;   // table of functions
constexpr u32 kTable_BotTaskDepthCharge = 0xD1F738;   // table of functions
constexpr u32 kTable_BotTaskDepthCharge_ = 0xD1F734;   // table of functions
constexpr u32 kTable_BotTaskDepthCharge__ = 0xD1F730;   // table of functions
constexpr u32 kTable_MotherShipSite = 0xCF89B4;   // table of functions
constexpr u32 kText_dogfight_aim = 0xD1F804;   // "dogfight/aim"
constexpr u32 kText_dogfight_attackrun = 0xD1F7C8;   // "dogfight/attackrun"
constexpr u32 kText_dogfight_avoid_roll = 0xD1F7B4;   // "dogfight/avoid_roll"
constexpr u32 kText_dogfight_avoid_turn = 0xD1F7A0;   // "dogfight/avoid_turn"
constexpr u32 kText_dogfight_maneuver = 0xD1F7DC;   // "dogfight/maneuver"
constexpr u32 kText_dogfight_prepare = 0xD1F7F0;   // "dogfight/prepare"
constexpr u32 kText_follow_dogfight = 0xD1F814;   // "follow (dogfight)"
constexpr u32 kText_moveto_dogfight = 0xD1F828;   // "moveto (dogfight)"
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline s32& g_F87574 = global<s32>(0xF87574);
inline s32& g_F87578 = global<s32>(0xF87578);
inline s32& g_F8757C = global<s32>(0xF8757C);
namespace exe {
inline bool BotTask_BreakOffAllowedForUnit(Word self) { return callVia<bool>(k3_0099C230, 0x99C230, self); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, 0x99C8B0, self, {a1, a2, a3}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline s32 BotTaskDepthCharge_ConstructApproachBlockFromStream(Word self, Word a1, Word a2) { return call<s32>(0x9A5000, self, {a1, a2}); }
inline s32 BotTaskDepthCharge_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A5240, 0x9A5240, self, {a1, a2}); }
inline bool BotTaskDepthCharge_IsAttackState(Word self, Word a1) { return callVia<bool>(k3_009A5420, 0x9A5420, self, {a1}); }
inline s32 BotTaskDepthCharge_UpdateState(Word self, Word a1) { return callVia<s32>(k3_009A5870, 0x9A5870, self, {a1}); }
inline s32 BotApproachDepthCharge_Update(Word self, Word a1) { return call<s32>(0x9A5F50, self, {a1}); }
inline BotTaskDepthCharge* BotTaskDepthCharge_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<BotTaskDepthCharge*>(k3_009A6820, 0x9A6820, self, {a1, a2}); }
inline s32 BotStateMoveTo_SetRanges(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BDE80, 0x9BDE80, self, {a1, a2, a3}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, 0x9F9CE0, self, {a1, a2}); }
inline s32 BotApproachTargetRef_ResetAimOffset(Word self) { return callVia<s32>(k3_009FA350, 0x9FA350, self); }
inline s32 BotApproachTargetRef_Construct(Word self, Word a1) { return call<s32>(0x9FB200, self, {a1}); }
inline s32 BotApproachTargetRef_SetTarget(Word self, Word a1) { return callVia<s32>(k3_009FB5E0, 0x9FB5E0, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, 0x411170, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_9* GameTuning_GetSingleton(Word self) { return call<Object_9*>(0x42E740, self); }
inline s32 ObserverMember_Cleanup(Word self) { return callVia<s32>(k3_00653390, 0x653390, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 PilotBot_OpportunisticRocketSetTarget(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B7870, 0x7B7870, self, {a1, a2, a3, a4}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<s32>(0x7B7E70, 0, {a1, a2, a3}); }
inline EntityPose* Unit_RequestOrdnanceRelease(Word self) { return callVia<EntityPose*>(k3_007BBBA0, 0x7BBBA0, self); }
inline s32 ObserverMember_Initialize(Word self, Word a1) { return callVia<s32>(k3_007F0F80, 0x7F0F80, self, {a1}); }
}
}
