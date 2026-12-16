// xai9aec50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9aec50e_types.h"

namespace game::xai9aec50e {
constexpr u32 kTable_BotApproachKamikaze = 0xD1FD34;   // table of functions
constexpr u32 kTable_BotApproachKamikaze_ = 0xD1FD30;   // table of functions
constexpr u32 kTable_BotApproachKamikaze__ = 0xD1FB84;   // table of functions
constexpr u32 kTable_BotApproachKamikaze___ = 0xD1FBA0;   // table of functions
constexpr u32 kTable_BotTaskKamikaze = 0xD1FD3C;   // table of functions
constexpr u32 kTable_BotTaskKamikaze_ = 0xD1FD38;   // table of functions
constexpr u32 kText_Kamikaze = 0xCFA714;   // "Kamikaze"
constexpr u32 kText_Kamikaze_aim = 0xD1FD0C;   // "Kamikaze/aim"
constexpr u32 kText_Kamikaze_follow = 0xD1FCFC;   // "Kamikaze/follow"
constexpr u32 kText_Kamikaze_gotowards = 0xD1FD1C;   // "Kamikaze/gotowards"
constexpr u32 kText_Kamikaze_moveto = 0xD1FCD8;   // "Kamikaze/moveto"
constexpr u32 kText_Kamikaze_prepare = 0xD1FCE8;   // "Kamikaze/prepare"
namespace exe {
inline s32 BotTask_UpdateCruiseProfileBase() { return call<s32>(0x99B660, 0); }
inline s32 BotTask_AbandonIfStale(Word self) { return callVia<s32>(k3_0099B740, 0x99B740, self); }
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline s32 BotApproachKamikaze_RedrawAltitudes(Word self) { return callVia<s32>(k3_009AB850, 0x9AB850, self); }
inline s32 BotApproachKamikaze_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_009AB920, 0x9AB920, self, {a1, a2}); }
inline s32 BotTaskDropKamikaze_ConstructFromBag(Word self, Word a1, Word a2) { return callVia<s32>(k3_009AEAE0, 0x9AEAE0, self, {a1, a2}); }
inline BotApproachKamikaze* BotApproachKamikaze_Construct(Word self, Word a1, Word a2) { return call<BotApproachKamikaze*>(0x9AED20, self, {a1, a2}); }
inline bool BotStateKamikazeGoTowards_ReadyForAim(Word self) { return call<bool>(0x9AEFC0, self); }
inline s32 BotApproachKamikaze_Update(Word self, Word a1) { return call<s32>(0x9AF0A0, self, {a1}); }
inline s32 BotTaskKamikaze_SetState(Word self, Word a1) { return call<s32>(0x9AF230, self, {a1}); }
inline s32 BotTaskKamikaze_UpdateState(Word self, Word a1) { return callVia<s32>(k3_009AF310, 0x9AF310, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, 0x9BE3E0, self); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, 0x9C2AC0, self, {a1, a2, a3, a4, a5}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline Object_12* CommandTarget_ResolveObject(Word self) { return callVia<Object_12*>(k3_00521EA0, 0x521EA0, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, 0x71BE40, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, 0x71EB60, self); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<s32>(0x7B7E70, 0, {a1, a2, a3}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
}
}
