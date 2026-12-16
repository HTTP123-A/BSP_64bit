// xai9cfa10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9cfa10e_types.h"

namespace game::xai9cfa10e {
constexpr u32 kTable_BotApproachTorpedo = 0xD212A4;   // table of functions
constexpr u32 kTable_BotStateTorpedoAttackRun = 0xD212C4;   // table of functions
constexpr u32 kText_spd_f = 0xD20010;   // " spd:%f"
namespace exe {
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline s32 BotTaskTakeoff_DestructApproachBlock(Word self) { return callVia<s32>(k3_009CF850, 0x9CF850, self); }
inline s32 BotTaskTakeoff_DestructBody(Word self) { return callVia<s32>(k3_009CFEE0, 0x9CFEE0, self); }
inline s32 BotApproachTorpedo_SeedRunTime(Word self) { return callVia<s32>(k3_009D0160, 0x9D0160, self); }
inline s32 BotApproachTorpedo_RedrawAimError(Word self) { return callVia<s32>(k3_009D02A0, 0x9D02A0, self); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, 0x9F9CE0, self, {a1, a2}); }
inline s32 BotApproachTargetRef_SetAimError(Word self, Word a1) { return callVia<s32>(k3_009FA380, 0x9FA380, self, {a1}); }
inline s32 BotApproachTargetRef_Construct(Word self, Word a1) { return call<s32>(0x9FB200, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline Object_12* GameTuning_GetSingleton(Word self) { return call<Object_12*>(0x42E740, self); }
template <class... A> s32 FormatString256(A... a) { return call<s32>(0x4B8490, 0, {Word(a)...}); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, 0x7B4030, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_String_AppendPtrCount(Word self, Word a1, Word a2) { return call<s32>(0x7B7CC0, self, {a1, a2}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<s32>(0x7B7E70, 0, {a1, a2, a3}); }
inline float Weapon_DropFallTime(Word self, Word a1) { return callFloatVia(k3_007BCC80, 0x7BCC80, self, {a1}); }
inline float WeaponController_MinTorpedoBulletDC(Word self) { return callFloatVia(k3_007BCE20, 0x7BCE20, self); }
inline float WeaponController_TorpedoRunValue(Word self) { return callFloat(0x7BCFA0, self); }
}
}
