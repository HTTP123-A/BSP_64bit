// xai9ad5e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ad5e0e_types.h"

namespace game::xai9ad5e0e {
constexpr u32 kTable_BotApproachDropKamikaze = 0xD1FC60;   // table of functions
constexpr u32 kTable_BotApproachDropKamikaze_ = 0xD1FC5C;   // table of functions
constexpr u32 kTable_BotApproachDropKamikaze__ = 0xD1FC08;   // table of functions
constexpr u32 kTable_BotApproachDropKamikaze___ = 0xD1FC40;   // table of functions
constexpr u32 kTable_BotApproachDropKamikaze____ = 0xD1FC24;   // table of functions
constexpr u32 kTable_BotTaskDropKamikaze = 0xD1FC68;   // table of functions
constexpr u32 kTable_BotTaskDropKamikaze_ = 0xD1FC64;   // table of functions
constexpr u32 kText_DropKamikaze = 0xD1FADC;   // "DropKamikaze"
constexpr u32 kText_state_moveTo = 0xD1F720;   // "_state_moveTo"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline s32 BotTaskDropKamikaze_RegisterStateNames(Word self) { return callVia<s32>(k3_009AB740, 0x9AB740, self); }
inline s32 BotApproachDropKamikaze_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_009ABAB0, 0x9ABAB0, self, {a1, a2}); }
inline s32 BotApproachDropKamikaze_ConstructBaseFromBag(Word self, Word a1, Word a2) { return callVia<s32>(k3_009ABBE0, 0x9ABBE0, self, {a1, a2}); }
inline BotApproachDropKamikaze* BotApproachDropKamikaze_Construct(Word self, Word a1, Word a2) { return call<BotApproachDropKamikaze*>(0x9AD720, self, {a1, a2}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, 0x9C2AC0, self, {a1, a2, a3, a4, a5}); }
inline s32 BotState_ConstructBase(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009C2B80, 0x9C2B80, self, {a1, a2, a3, a4}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD4FE0, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, 0x4116D0, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return call<s32>(0x7B65E0, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, 0x7BBBA0, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
}
}
