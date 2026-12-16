// xai7b5780e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai7b5780e_types.h"

namespace game::xai7b5780e {
constexpr u32 kTable_BotApproachRocket = 0xD05908;   // table of functions
constexpr u32 kTable_BotApproachRocket_ = 0xD05904;   // table of functions
constexpr u32 kTable_BotApproachRocket__ = 0xD057B8;   // table of functions
constexpr u32 kTable_BotApproachRocket___ = 0xD05808;   // table of functions
constexpr u32 kTable_BotCondition = 0xD05860;   // table of functions
constexpr u32 kTable_BotCondition_ = 0xD05840;   // table of functions
constexpr u32 kTable_BotCondition__ = 0xD05870;   // table of functions
constexpr u32 kTable_BotCondition___ = 0xD05880;   // table of functions
constexpr u32 kTable_BotStateRocketGoAway = 0xD05824;   // table of functions
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kText_Rocket_aim = 0xD058B4;   // "Rocket/aim"
constexpr u32 kText_Rocket_attackrun = 0xD05890;   // "Rocket/attackrun"
constexpr u32 kText_Rocket_goaway = 0xD058A4;   // "Rocket/goaway"
constexpr u32 kText_Rocket_gotowards = 0xD058C0;   // "Rocket/gotowards"
constexpr u32 kText_Rocket_prepare = 0xD058D4;   // "Rocket/prepare"
constexpr u32 kText_follow_Rocket = 0xD058E4;   // "follow (Rocket)"
constexpr u32 kText_moveto_Rocket = 0xD058F4;   // "moveto (Rocket)"
namespace exe {
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, 0x9C2AC0, self, {a1, a2, a3, a4, a5}); }
inline float PilotBot_PitchForAltitude(Word self, Word a1) { return callFloatVia(k3_009FB700, 0x9FB700, self, {a1}); }
inline float Bot_FlyToPointHeading(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloat(0x9FD570, self, {a1, a2, a3, a4, a5, a6}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 InterfaceRequest_Construct(Word self, Word a1) { return call<s32>(0x4BEF00, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 BotApproachRocket_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B41E0, 0x7B41E0, self, {a1, a2}); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 BotStateRocketAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_007B4D90, 0x7B4D90, self, {a1}); }
inline BotStateRocketGoAway* BotStateRocketGoAway_Construct(Word self, Word a1) { return callVia<BotStateRocketGoAway*>(k3_007B5780, 0x7B5780, self, {a1}); }
inline BotCondition* BotCondition_ConstructBase(Word self, Word a1) { return callVia<BotCondition*>(k3_007B5C70, 0x7B5C70, self, {a1}); }
}
}
