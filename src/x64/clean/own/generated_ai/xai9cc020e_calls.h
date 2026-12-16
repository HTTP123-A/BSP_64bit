// xai9cc020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9cc020e_types.h"

namespace game::xai9cc020e {
constexpr u32 kTable_BotTaskStrafe = 0xD210D0;   // table of functions
constexpr u32 kTable_BotTaskStrafe_ = 0xD210CC;   // table of functions
constexpr u32 kTable_BotTaskStrafe__ = 0xD20FE8;   // table of functions
constexpr u32 kTable_BotTaskStrafe___ = 0xD21020;   // table of functions
constexpr u32 kTable_BotTaskStrafe____ = 0xD210D8;   // table of functions
constexpr u32 kTable_BotTaskStrafe_____ = 0xD210D4;   // table of functions
constexpr u32 kTable_Vt00D21148 = 0xD21148;   // table of functions
constexpr u32 kText_follow_strafe = 0xD210AC;   // "follow (strafe)"
constexpr u32 kText_moveto_strafe = 0xD210BC;   // "moveto (strafe)"
constexpr u32 kText_strafe_aim = 0xD2107C;   // "strafe/aim"
constexpr u32 kText_strafe_attackrun = 0xD21058;   // "strafe/attackrun"
constexpr u32 kText_strafe_goaway = 0xD2106C;   // "strafe/goaway"
constexpr u32 kText_strafe_gotowards = 0xD21088;   // "strafe/gotowards"
constexpr u32 kText_strafe_prepare = 0xD2109C;   // "strafe/prepare"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, 0x9BE3E0, self); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, 0x9C2AC0, self, {a1, a2, a3, a4, a5}); }
inline s32 BotApproachStrafe_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009CA4A0, 0x9CA4A0, self, {a1, a2}); }
inline s32 BotStateStrafeAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009CAC80, 0x9CAC80, self, {a1}); }
inline s32 BotStateStrafeGoAway_Construct(Word self, Word a1) { return callVia<s32>(k3_009CB500, 0x9CB500, self, {a1}); }
inline s32 BotTaskStrafe_DestructApproachBlock(Word self) { return call<s32>(0x9CBE90, self); }
inline BotTaskStrafe* BotTaskStrafe_ConstructApproachBlock(Word self, Word a1, Word a2) { return callVia<BotTaskStrafe*>(k3_009CC020, 0x9CC020, self, {a1, a2}); }
inline BotTaskStrafe* BotTaskStrafe_Construct(Word self, Word a1, Word a2) { return callVia<BotTaskStrafe*>(k3_009CC230, 0x9CC230, self, {a1, a2}); }
inline bool TakeoffStatePrepare_SitePermission(Word self) { return call<bool>(0x9CDD10, self); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline Plane* BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<Plane*>(k3_009F9CE0, 0x9F9CE0, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline Plane* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Plane*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_24* GameTuning_GetSingleton(Word self) { return call<Object_24*>(0x42E740, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, 0x521EA0, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, 0x71BE40, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, 0x71EB60, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, 0x7B4030, self); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<s32>(0x7B7E70, 0, {a1, a2, a3}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline bool Plane_ActuatorCAtOne(Word self) { return callVia<bool>(k3_007B8D10, 0x7B8D10, self); }
inline s32 function_7B9000(Word self) { return callVia<s32>(k3_007B9000, 0x7B9000, self); }
inline s32 Plane_DetachIntoHangar(Word self) { return callVia<s32>(k3_007B96C0, 0x7B96C0, self); }
inline s32 Plane_FlightStateFiveToFour(Word self) { return callVia<s32>(k3_007C1680, 0x7C1680, self); }
inline s32 Plane_FlightStateFourToFive(Word self) { return callVia<s32>(k3_007C16F0, 0x7C16F0, self); }
inline float PlaneClass_StallRangeSpeed(Word self) { return callFloatVia(k3_007C4830, 0x7C4830, self); }
}
}
