// xai9a2920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a2920e_types.h"

namespace game::xai9a2920e {
constexpr u32 kTable_BotTaskCloseToShip = 0xD1F4DC;   // table of functions
constexpr u32 kTable_BotTaskCloseToShip_ = 0xD1F4D8;   // table of functions
constexpr u32 kText_DepthCharge_aim = 0xD1F5A0;   // "DepthCharge/aim"
constexpr u32 kText_DepthCharge_attackrun = 0xD1F5C4;   // "DepthCharge/attackrun"
constexpr u32 kText_DepthCharge_done = 0xD1F5DC;   // "DepthCharge/done"
constexpr u32 kText_DepthCharge_goaway = 0xD1F5B0;   // "DepthCharge/goaway"
constexpr u32 kText_DepthCharge_leave = 0xD1F578;   // "DepthCharge/leave"
constexpr u32 kText_DepthCharge_prepare = 0xD1F58C;   // "DepthCharge/prepare"
constexpr u32 kText_DepthCharge_turnto = 0xD1F564;   // "DepthCharge/turnto"
constexpr u32 kText_beginDist = 0xD1F478;   // "beginDist"
constexpr u32 kText_dropOrdnance = 0xD1F484;   // "dropOrdnance"
constexpr u32 kText_dropStarted = 0xD1F550;   // "dropStarted"
constexpr u32 kText_follow_DepthCharge = 0xD1F5F0;   // "follow (DepthCharge)"
constexpr u32 kText_moveto_DepthCharge = 0xD1F608;   // "moveto (DepthCharge)"
constexpr u32 kText_shipName = 0xD1F494;   // "shipName"
namespace exe {
inline s32 BotTask_UpdateCruiseProfileBase() { return call<s32>(0x99B660, 0); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, 0x99C8B0, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, 0x99D060, self, {a1}); }
inline s32 BotApproachCloseToShip_DestructBody(Word self) { return callVia<s32>(k3_009A2440, 0x9A2440, self); }
inline s32 BotTaskCloseToShip_ConstructApproachBlockFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A2610, 0x9A2610, self, {a1, a2}); }
inline s32 BotTaskCloseToShip_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A2730, 0x9A2730, self, {a1, a2}); }
inline s32 BotTaskCloseToShip_AttackModeCountdown(Word self, Word a1) { return callVia<s32>(k3_009A2810, 0x9A2810, self, {a1}); }
inline s32 BotTaskCloseToShip_SetState(Word self, Word a1) { return call<s32>(0x9A29B0, self, {a1}); }
inline s32 BotTaskCloseToShip_SelectState(Word self, Word a1) { return callVia<s32>(k3_009A29F0, 0x9A29F0, self, {a1}); }
inline s32 BotApproachCloseToShip_Save(Word self, Word a1) { return callVia<s32>(k3_009A2C50, 0x9A2C50, self, {a1}); }
inline s32 BotStateMoveTo_SetRanges(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BDE80, 0x9BDE80, self, {a1, a2, a3}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, 0x9BE3E0, self); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, 0x411170, self, {a1, a2}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, 0x411450, self, {a1, a2}); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline BotStateMoveTo* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<BotStateMoveTo*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_12* GameTuning_GetSingleton(Word self) { return call<Object_12*>(0x42E740, self); }
inline EntityPose* CommandTarget_ResolveObject(Word self) { return callVia<EntityPose*>(k3_00521EA0, 0x521EA0, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, 0x7B4030, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
}
}
