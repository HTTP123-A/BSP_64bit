// xai9cfa10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9cfa10e_types.h"

namespace game::xai9cfa10e {
constexpr u32 kTable_BotApproachTorpedo = game::exe::var::rdata::rdata_D212A4;   // table of functions
constexpr u32 kTable_BotStateTorpedoAttackRun = game::exe::var::rdata::rdata_D212C4;   // table of functions
constexpr u32 kText_spd_f = game::exe::var::text::spd_f;   // " spd:%f"
namespace exe {
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline s32 BotTaskTakeoff_DestructApproachBlock(Word self) { return callVia<s32>(k3_009CF850, game::exe::fn::planes::BSP_BotTaskTakeoff_DestructApproachBlock, self); }
inline s32 BotTaskTakeoff_DestructBody(Word self) { return callVia<s32>(k3_009CFEE0, game::exe::fn::planes::BSP_BotTaskTakeoff_DestructBody, self); }
inline s32 BotApproachTorpedo_SeedRunTime(Word self) { return callVia<s32>(k3_009D0160, game::exe::fn::weapons::BSP_BotApproachTorpedo_SeedRunTime, self); }
inline s32 BotApproachTorpedo_RedrawAimError(Word self) { return callVia<s32>(k3_009D02A0, game::exe::fn::render::BSP_BotApproachTorpedo_RedrawAimError, self); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline s32 BotApproachTargetRef_SetAimError(Word self, Word a1) { return callVia<s32>(k3_009FA380, game::exe::fn::ai::BSP_BotApproachTargetRef_SetAimError, self, {a1}); }
inline s32 BotApproachTargetRef_Construct(Word self, Word a1) { return callVia<s32>(k3_009FB200, game::exe::fn::ai::BSP_BotApproachTargetRef_Construct, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline float AvoidZoneLayer_SampleBilinear(Word self, Word a1, Word a2) { return callFloatVia(k3_0041BC20, game::exe::fn::planes::groundForPilots, self, {a1, a2}); }
inline s32 WeaponDirector_EndCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071E430, game::exe::fn::weaponDirector::endCommand, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline Object_12* GameTuning_GetSingleton(Word self) { return callVia<Object_12*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
template <class... A> s32 FormatString256(A... a) { return callVia<s32>(k3_004B8490, game::exe::fn::other::BSP_FormatString256, 0, {Word(a)...}); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, game::exe::fn::ai::BSP_BotTask_DestructBase_007b4030, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_String_AppendPtrCount(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B7CC0, game::exe::fn::other::STL_String_AppendPtrCount_007b7cc0, self, {a1, a2}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
inline float Weapon_DropFallTime(Word self, Word a1) { return callFloatVia(k3_007BCC80, game::exe::fn::weapon::dropFallTime, self, {a1}); }
inline float WeaponController_MinTorpedoBulletDC(Word self) { return callFloatVia(k3_007BCE20, game::exe::fn::weapons::BSP_WeaponController_MinTorpedoBulletDC, self); }
inline float WeaponController_TorpedoRunValue(Word self) { return callFloatVia(k3_007BCFA0, game::exe::fn::weapons::BSP_WeaponController_TorpedoRunValue, self); }
}
}
