// xai9c98c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9c98c0e_types.h"

namespace game::xai9c98c0e {
constexpr u32 kTable_BotApproachRetreat = 0xD20F50;   // table of functions
constexpr u32 kTable_BotApproachRetreat_ = 0xD20F48;   // table of functions
constexpr u32 kTable_BotApproachRetreat__ = 0xD20EA8;   // table of functions
constexpr u32 kTable_BotApproachRetreat___ = 0xD20EC4;   // table of functions
constexpr u32 kTable_BotApproachRetreat____ = 0xD20EE0;   // table of functions
constexpr u32 kTable_BotTaskRetreat = 0xD20F58;   // table of functions
constexpr u32 kTable_BotTaskRetreat_ = 0xD20F54;   // table of functions
constexpr u32 kTable_Vt00D20E84 = 0xD20E84;   // table of functions
constexpr u32 kText_enterzone_retreat = 0xD20F20;   // "enterzone (retreat)"
constexpr u32 kText_follow_retreat = 0xD20EFC;   // "follow (retreat)"
constexpr u32 kText_leave_retreat = 0xD20F10;   // "leave (retreat)"
constexpr u32 kText_moveto_retreat = 0xD20F34;   // "moveto (retreat)"
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, 0x99B630, self); }
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, 0x9A1A20, self); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, 0x9BE3E0, self); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline s32 BotApproachZone_Construct(Word self, Word a1) { return callVia<s32>(k3_009C91B0, 0x9C91B0, self, {a1}); }
inline s32 BotTaskRetreat_DestructApproachBlock(Word self) { return call<s32>(0x9C9A80, self); }
inline BotApproachRetreat* BotApproachRetreat_Construct(Word self, Word a1) { return callVia<BotApproachRetreat*>(k3_009C9BB0, 0x9C9BB0, self, {a1}); }
inline BotTaskRetreat* BotTaskRetreat_Construct(Word self, Word a1) { return callVia<BotTaskRetreat*>(k3_009C9D00, 0x9C9D00, self, {a1}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 BotApproach_SteerToPoint(Word self, Word a1) { return call<s32>(0x9F9D90, self, {a1}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, 0x9FABE0, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, 0x9FB800, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, 0x4116D0, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_8* GameTuning_GetSingleton(Word self) { return call<Object_8*>(0x42E740, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, 0x71BE40, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, 0x7B4030, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<s32>(0x7B7E70, 0, {a1, a2, a3}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
}
}
