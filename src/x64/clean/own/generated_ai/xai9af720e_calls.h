// xai9af720e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9af720e_types.h"

namespace game::xai9af720e {
constexpr u32 kTable_BotApproachLand = 0xD1FDB8;   // table of functions
constexpr u32 kText_follow_land = 0xD1FE0C;   // "follow (land)"
constexpr u32 kText_land_abort = 0xD1FDC0;   // "land/abort"
constexpr u32 kText_land_begin = 0xD1FDE4;   // "land/begin"
constexpr u32 kText_land_final = 0xD1FDD8;   // "land/final"
constexpr u32 kText_land_line = 0xD1FE00;   // "land/line"
constexpr u32 kText_land_park = 0xD1FDCC;   // "land/park"
constexpr u32 kText_land_standby = 0xD1FDF0;   // "land/standby"
constexpr u32 kText_moveto_land = 0xD1FE1C;   // "moveto (land)"
namespace exe {
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline s32 BotTaskKamikaze_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009AEEF0, 0x9AEEF0, self, {a1, a2}); }
inline s32 BotApproachLand_Geometry(Word self, Word a1) { return call<s32>(0x9AFAF0, self, {a1}); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, 0x9F9CE0, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_14* GameTuning_GetSingleton(Word self) { return call<Object_14*>(0x42E740, self); }
inline s32 AirOpsBlock_HoldLandingRecord(Word self, Word a1) { return callVia<s32>(k3_006BCD80, 0x6BCD80, self, {a1}); }
inline s32 AirOps_QueueIncoming(Word self, Word a1) { return call<s32>(0x6C0B50, self, {a1}); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<s32>(0x7B7E70, 0, {a1, a2, a3}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
}
}
