// xai9d0c10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9d0c10e_types.h"

namespace game::xai9d0c10e {
constexpr u32 kTable_BotTaskTorpedo = 0xD213C8;   // table of functions
constexpr u32 kTable_BotTaskTorpedo_ = 0xD213C0;   // table of functions
constexpr u32 kTable_BotTaskTorpedo__ = 0xD213BC;   // table of functions
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline u32& g_F876B0 = global<u32>(0xF876B0);
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline s32 BotStateFollow_Enter_Provisional(Word self) { return callVia<s32>(k3_009BED80, 0x9BED80, self); }
inline s32 BotStateFollow_Tick(Word self, Word a1) { return call<s32>(0x9C1FD0, self, {a1}); }
inline s32 BotApproachTorpedo_RedrawAimError(Word self) { return callVia<s32>(k3_009D02A0, 0x9D02A0, self); }
inline s32 BotStateTorpedoGoAway_UpdateGeometry(Word self) { return callVia<s32>(k3_009D0C10, 0x9D0C10, self); }
inline PlaneSquadron* BotApproachTorpedo_UpdateRunTime(Word self) { return call<PlaneSquadron*>(0x9D1360, self); }
inline float BotApproachTorpedo_TimeToTarget(Word self) { return callFloatVia(k3_009D1500, 0x9D1500, self); }
inline s32 BotStateTorpedoPrepare_ReleaseGated(Word self, Word a1) { return callVia<s32>(k3_009D25A0, 0x9D25A0, self, {a1}); }
inline s32 BotTaskTorpedo_ConstructStates(Word self, Word a1, Word a2) { return call<s32>(0x9D2DA0, self, {a1, a2}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 PilotBot_CommandHeadingToPoint(Word self, Word a1) { return callVia<s32>(k3_009F9E40, 0x9F9E40, self, {a1}); }
inline float Bot_FlyToPointHeading(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloat(0x9FD570, self, {a1, a2, a3, a4, a5, a6}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, 0x4116D0, self); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_HeadingAngle(Word self) { return callFloat(0x414EB0, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Object_12* GameTuning_GetSingleton(Word self) { return call<Object_12*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline float Unit_LargestAaGunRange(Word self) { return callFloatVia(k3_007B5BE0, 0x7B5BE0, self); }
inline s32 LandMoveToState_Destroy(Word self) { return call<s32>(0x7B65E0, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, 0x7BBBA0, self); }
inline float Weapon_DropFallTime(Word self, Word a1) { return callFloatVia(k3_007BCC80, 0x7BCC80, self, {a1}); }
inline float WeaponController_TorpedoRunValue(Word self) { return callFloat(0x7BCFA0, self); }
template <class... A> s32 PlaneSquadron_AssignFormationIndices(Word self, A... a) { return callVia<s32>(k3_007ED260, 0x7ED260, self, {Word(a)...}); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x7F0280, self, {a1, a2, a3, a4, a5, a6}); }
}
}
