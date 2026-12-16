// xai99a830e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai99a830e_types.h"

namespace game::xai99a830e {
constexpr u32 kFunction_PilotBot_InitObserverNode = 0x99A630;
constexpr u32 kFunction_thunk_BSP_ObserverLink_DestroyBase = 0x99A010;
constexpr u32 kTable_PilotBot = 0xD1F32C;   // table of functions
constexpr u32 kTable_PilotBot_ = 0xD1F31C;   // table of functions
inline u16& g_E0B6CC = global<u16>(0xE0B6CC);
inline float& g_E0E2EC = global<float>(0xE0E2EC);
inline u16& g_F876B8 = global<u16>(0xF876B8);
inline s32& g_F8A30C = global<s32>(0xF8A30C);
namespace exe {
inline s32 PilotBot_Update(Word self, Word a1) { return callVia<s32>(k3_009998A0, 0x9998A0, self, {a1}); }
inline s32 PilotBot_RetireAllActiveTasks(Word self) { return callVia<s32>(k3_00999E40, 0x999E40, self); }
inline s32 PilotBot_DrainRetiredTasks(Word self) { return callVia<s32>(k3_00999EE0, 0x999EE0, self); }
inline s32 PilotBot_PrependActiveTask(Word self, Word a1) { return call<s32>(0x999F50, self, {a1}); }
inline s32 PilotBot_RetireLeadingTasks(Word self) { return callVia<s32>(k3_0099A0A0, 0x99A0A0, self); }
inline s32 Bot_InstallCommandTask(Word self) { return callVia<s32>(k3_0099A170, 0x99A170, self); }
inline s32 PilotBot_RetireFinishedTasks(Word self) { return callVia<s32>(k3_0099A4C0, 0x99A4C0, self); }
inline s32 PilotBot_RetireTask(Word self, Word a1) { return callVia<s32>(k3_0099A660, 0x99A660, self, {a1}); }
inline s32 PilotBot_RetireTaskThunk(Word self, Word a1) { return callVia<s32>(k3_0099A870, 0x99A870, self, {a1}); }
inline s32 PilotPlan_SetObservedEndpoint(Word self, Word a1) { return callVia<s32>(k3_0099A9B0, 0x99A9B0, self, {a1}); }
inline s32 PilotPlan_CopyEndpoint(Word self, Word a1) { return callVia<s32>(k3_0099A9E0, 0x99A9E0, self, {a1}); }
inline s32 PilotBot_EvaluatePlanSlots(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x99BEE0, self, {a1, a2, a3}); }
inline s32 PilotBot_RepairCommandBands(Word self, Word a1) { return call<s32>(0x99BF30, self, {a1}); }
inline s32 BotTaskLeaveAlone_Create(Word self, Word edx_) { return callRegisters<s32>(0x9BBFC0, self, edx_); }
inline s32 PilotBot_CreateTakeoffTask(Word self, Word edx_) { return callRegisters<s32>(0x9CFF40, self, edx_); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline bool Plane_IsOnGround(Word self) { return callVia<bool>(k3_0042A7E0, 0x42A7E0, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline bool PilotBot_PartySlotAiControlled(Word self, Word a1) { return call<bool>(0x6DEEC0, self, {a1}); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return call<s32>(0x72BBD0, self, {a1}); }
inline bool Plane_StateAdmitsAi(Word self) { return callVia<bool>(k3_0074E230, 0x74E230, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline s32 Plane_SetPilotCommandBlock(Word self, Word a1) { return callVia<s32>(k3_007B8C90, 0x7B8C90, self, {a1}); }
inline s32 Plane_ActuatorCExtend(Word self) { return callVia<s32>(k3_007B8DC0, 0x7B8DC0, self); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, 0x7B9140, self, {a1}); }
inline s32 Plane_PublishSlotByteDF0(Word self, Word a1) { return callVia<s32>(k3_007BB150, 0x7BB150, self, {a1}); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, 0x7BBBA0, self); }
inline PilotBot* PlaneNeighbours_InsertCollisionBands(Word self, Word a1) { return call<PilotBot*>(0x7DF4F0, self, {a1}); }
inline s32 PilotControl_SetAttackMode(Word self, Word a1) { return callVia<s32>(k3_007ED3F0, 0x7ED3F0, self, {a1}); }
inline s32 PlaneSquadron_RefreshTravelSpeed(Word self) { return callVia<s32>(k3_007ED5D0, 0x7ED5D0, self); }
}
}
