// xai9a5710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a5710e_types.h"

namespace game::xai9a5710e {
constexpr u32 kText_state_moveTo = 0xD1F720;   // "_state_moveTo"
constexpr u32 kText_targetLock = 0xD1F624;   // "_targetLock"
inline float& g_F8A330 = global<float>(0xF8A330);
inline float& g_F8A334 = global<float>(0xF8A334);
inline float& g_F8A338 = global<float>(0xF8A338);
inline float& g_F8A33C = global<float>(0xF8A33C);
inline u32& g_F8A340 = global<u32>(0xF8A340);
inline float& g_F8A344 = global<float>(0xF8A344);
inline float& g_F8A348 = global<float>(0xF8A348);
inline float& g_F8A34C = global<float>(0xF8A34C);
inline float& g_F8A350 = global<float>(0xF8A350);
inline u32& g_F8A354 = global<u32>(0xF8A354);
inline float& g_F8A358 = global<float>(0xF8A358);
inline float& g_F8A35C = global<float>(0xF8A35C);
inline float& g_F8A360 = global<float>(0xF8A360);
inline float& g_F8A364 = global<float>(0xF8A364);
inline u32& g_F8A368 = global<u32>(0xF8A368);
namespace exe {
inline s32 BotTask_UpdateCruiseProfileBase() { return call<s32>(0x99B660, 0); }
inline s32 function_99B6E0() { return call<s32>(0x99B6E0, 0); }
inline s32 BotTask_AbandonIfStale(Word self) { return callVia<s32>(k3_0099B740, 0x99B740, self); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, 0x99D060, self, {a1}); }
inline s32 BotStateDepthChargePrepare_Arm(Word self) { return callVia<s32>(k3_009A5330, 0x9A5330, self); }
inline bool BotStateDepthChargeTurnTo_ShouldGiveUp(Word self) { return callVia<bool>(k3_009A5390, 0x9A5390, self); }
inline bool BotStateDepthChargeGoAway_IsFinished(Word self) { return callVia<bool>(k3_009A53B0, 0x9A53B0, self); }
inline bool BotTaskDepthCharge_IsAttackState(Word self, Word a1) { return callVia<bool>(k3_009A5420, 0x9A5420, self, {a1}); }
inline bool BotStateDepthChargeTurnTo_IsAimReady(Word self) { return callVia<bool>(k3_009A5610, 0x9A5610, self); }
inline s32 BotTask_SetState(Word self, Word a1) { return call<s32>(0x9A56C0, self, {a1}); }
inline s32 BotTaskDepthCharge_EnterAttackState(Word self) { return callVia<s32>(k3_009A57D0, 0x9A57D0, self); }
inline s32 BotApproachDepthCharge_Save(Word self, Word a1) { return callVia<s32>(k3_009A5E60, 0x9A5E60, self, {a1}); }
inline s32 BotApproachDepthCharge_Update(Word self, Word a1) { return call<s32>(0x9A5F50, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, 0x9BE3E0, self); }
inline s32 BotApproach_SaveAltitudeLeg(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BEAA0, 0x9BEAA0, self, {a1, a2, a3}); }
inline s32 BotApproachTargetRef_Save(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009FACC0, 0x9FACC0, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD5010, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, 0x411450, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_18* GameTuning_GetSingleton(Word self) { return call<Object_18*>(0x42E740, self); }
inline Object_8* CommandTarget_ResolveObject(Word self) { return callVia<Object_8*>(k3_00521EA0, 0x521EA0, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, 0x71BE40, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, 0x71EB60, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline Unit* Unit_RequestOrdnanceRelease(Word self) { return callVia<Unit*>(k3_007BBBA0, 0x7BBBA0, self); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x860BE0, self, edx_, {a1, a2, a3}); }
}
}
