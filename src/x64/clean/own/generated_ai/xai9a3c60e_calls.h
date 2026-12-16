// xai9a3c60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a3c60e_types.h"

namespace game::xai9a3c60e {
constexpr u32 kTable_BotApproachDepthCharge = 0xD1F71C;   // table of functions
constexpr u32 kTable_BotApproachDepthCharge_ = 0xD1F718;   // table of functions
constexpr u32 kTable_BotApproachDepthCharge__ = 0xD1F6FC;   // table of functions
constexpr u32 kTable_BotApproachDepthCharge___ = 0xD1F6A0;   // table of functions
constexpr u32 kTable_BotApproachDepthCharge____ = 0xD1F6D8;   // table of functions
constexpr u32 kTable_BotApproachDepthCharge_____ = 0xD1F668;   // table of functions
constexpr u32 kTable_BotApproachDepthCharge______ = 0xD1F684;   // table of functions
constexpr u32 kText_state_moveTo = 0xD1F720;   // "_state_moveTo"
inline u32& g_F876B0 = global<u32>(0xF876B0);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, 0x99B630, self); }
inline s32 BotTaskDepthCharge_RegisterStateNames(Word self) { return callVia<s32>(k3_009A3090, 0x9A3090, self); }
inline s32 BotApproachDepthCharge_PickAimOffset(Word self) { return callVia<s32>(k3_009A31A0, 0x9A31A0, self); }
inline s32 BotApproachDepthCharge_UpdateStickHalfLength(Word self) { return callVia<s32>(k3_009A3290, 0x9A3290, self); }
inline s32 BotApproachDepthCharge_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A3390, 0x9A3390, self, {a1, a2}); }
inline s32 BotApproachDepthCharge_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A35D0, 0x9A35D0, self, {a1, a2}); }
inline s32 BotStateDepthChargeAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009A36A0, 0x9A36A0, self, {a1}); }
inline float BotStateDepthChargeGoAway_Heading(Word self) { return callFloat(0x9A3CF0, self); }
inline bool BotApproachDepthCharge_InReleaseWindow(Word self) { return callVia<bool>(k3_009A3FA0, 0x9A3FA0, self); }
inline s32 BotStateFollow_Exit(Word self) { return callVia<s32>(k3_009BDE40, 0x9BDE40, self); }
inline s32 BotStateFollow_Enter_Provisional(Word self) { return callVia<s32>(k3_009BED80, 0x9BED80, self); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, 0x9C2AC0, self, {a1, a2, a3, a4, a5}); }
inline s32 BotState_ConstructBase(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009C2B80, 0x9C2B80, self, {a1, a2, a3, a4}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, 0x9FABE0, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, 0x9FB800, self, {a1, a2}); }
inline s32 PilotBot_CommandCruiseAltitude(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FBA50, 0x9FBA50, self, {a1, a2, a3, a4}); }
inline float Bot_FlyToPointHeading(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloat(0x9FD570, self, {a1, a2, a3, a4, a5, a6}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD4FE0, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, 0x4116D0, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Object_20* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Object_20*>(0x427EB0, self); }
inline Object_17* GameTuning_GetSingleton(Word self) { return call<Object_17*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return call<s32>(0x7B65E0, self); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, 0x7BBBA0, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
template <class... A> s32 PlaneSquadron_AssignFormationIndices(Word self, A... a) { return callVia<s32>(k3_007ED260, 0x7ED260, self, {Word(a)...}); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x7F0280, self, {a1, a2, a3, a4, a5, a6}); }
}
}
