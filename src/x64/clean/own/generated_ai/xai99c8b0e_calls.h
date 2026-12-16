// xai99c8b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai99c8b0e_types.h"

namespace game::xai99c8b0e {
constexpr u32 kTable_BotApproachCloseToShip = 0xD1F470;   // table of functions
constexpr u32 kTable_BotTask = 0xD05708;   // table of functions
constexpr u32 kTable_BotTaskFactory = 0xD1F3E0;   // table of functions
constexpr u32 kText_AV_GUN = 0xD1F418;   // "AV_GUN "
constexpr u32 kText_AV_TERR = 0xD1F408;   // "AV_TERR"
constexpr u32 kText_AV_VEH = 0xD1F410;   // "AV_VEH "
constexpr u32 kText_avoidFlags = 0xD1F3A8;   // "avoidFlags"
constexpr u32 kText_x = 0xD05704;   // "@>{"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(0xE188A8);
inline s32& g_F8A30C = global<s32>(0xF8A30C);
inline Ref<BotTaskFactory>& g_F8A314 = global<Ref<BotTaskFactory>>(0xF8A314);
namespace exe {
inline s32 PilotBot_AvoidVehicles(Word self) { return callVia<s32>(k3_0099B670, 0x99B670, self); }
inline s32 PilotAvoidBands_Insert(Word self, Word a1, Word a2) { return call<s32>(0x99B790, self, {a1, a2}); }
inline s32 Plane_LatchYawRateMultiplier(Word self, Word a1) { return callVia<s32>(k3_0099BB00, 0x99BB00, self, {a1}); }
inline s32 PilotPlan_Construct(Word self, Word a1) { return callVia<s32>(k3_0099BE30, 0x99BE30, self, {a1}); }
inline float PilotBot_HeadingDiffCalc(Word self, Word a1) { return callFloat(0x99D0A0, self, {a1}); }
inline s32 PilotBot_AvoidGunfire(Word self) { return call<s32>(0x99EC40, self); }
inline s32 PilotBot_AvoidTerrain(Word self) { return call<s32>(0x99F1C0, self); }
inline s32 BotTaskGun_Construct(Word self, Word a1) { return call<s32>(0x9FAAD0, self, {a1}); }
inline s32 BotTaskGun_InitAimParameters(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FAB60, 0x9FAB60, self, {a1, a2, a3, a4}); }
inline s32 PilotBot_OpportunisticRocketConstruct(Word self, Word a1) { return callVia<s32>(k3_009FCEF0, 0x9FCEF0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline s32 ObservedOwnerBase_Destroy(Word self) { return callVia<s32>(k3_0064A610, 0x64A610, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
}
}
