// xai9a93e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a93e0e_types.h"

namespace game::xai9a93e0e {
constexpr u32 kTable_BotTaskDogfight = 0xD1F9A4;   // table of functions
constexpr u32 kTable_BotTaskDogfight_ = 0xD1F9A0;   // table of functions
constexpr u32 kTable_BotTaskDogfight__ = 0xD1F8D8;   // table of functions
constexpr u32 kTable_BotTaskDogfight___ = 0xD1F918;   // table of functions
constexpr u32 kTable_BotTaskDogfight____ = 0xD1F938;   // table of functions
constexpr u32 kTable_BotTaskDogfight_____ = 0xD1F9B0;   // table of functions
constexpr u32 kTable_BotTaskDogfight______ = 0xD1F9AC;   // table of functions
constexpr u32 kTable_BotTaskDogfight_______ = 0xD1F9A8;   // table of functions
constexpr u32 kText_state_moveTo = 0xD1F720;   // "_state_moveTo"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline s32 BotTaskDogfight_RegisterStateNames(Word self) { return callVia<s32>(k3_009A6A60, 0x9A6A60, self); }
inline s32 BotApproachDogfight_DestructBody(Word self) { return callVia<s32>(k3_009A6B90, 0x9A6B90, self); }
inline s32 BotApproachDogfight_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A6C10, 0x9A6C10, self, {a1, a2}); }
inline s32 BotApproachDogfight_ConstructFromStream(Word self, Word a1, Word a2) { return call<s32>(0x9A6D40, self, {a1, a2}); }
inline s32 BotStateDogfightAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009A70E0, 0x9A70E0, self, {a1}); }
inline s32 BotStateDogfightManeuver_Construct(Word self, Word a1) { return callVia<s32>(k3_009A84E0, 0x9A84E0, self, {a1}); }
inline BotTaskDogfight* BotTaskDogfight_ConstructApproachBlock(Word self, Word a1, Word a2) { return callVia<BotTaskDogfight*>(k3_009A94E0, 0x9A94E0, self, {a1, a2}); }
inline s32 BotTaskDogfight_DestructBody(Word self) { return callVia<s32>(k3_009AB370, 0x9AB370, self); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, 0x9BE3E0, self); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline s32 BotStateDogfightMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2CA0, 0x9C2CA0, self, {a1, a2, a3, a4, a5}); }
inline s32 BotStateMoveTo_ConstructFromStream(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x9C2D00, self, {a1, a2, a3, a4}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD4FE0, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, 0x4116D0, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return call<s32>(0x7B65E0, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
}
}
