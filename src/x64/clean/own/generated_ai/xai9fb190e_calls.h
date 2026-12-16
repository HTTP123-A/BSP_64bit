// xai9fb190e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9fb190e_types.h"

namespace game::xai9fb190e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_BotApproachTargetRef = 0xD21CB4;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
constexpr u32 kText_bullpos = 0xD21CA0;   // "bullpos"
constexpr u32 kText_error = 0xD21C98;   // "error"
constexpr u32 kText_precision = 0xD21CA8;   // "precision"
constexpr u32 kText_projtime = 0xD21C8C;   // "projtime"
constexpr u32 kText_vehicle = 0xD21C84;   // "vehicle"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline BotPathLegManager* BotPathLegManager_Get(Word self) { return call<BotPathLegManager*>(0x9BD400, self); }
inline s32 PilotBot_OpportunisticRocketRangeSlot(Word self) { return callVia<s32>(k3_009F99B0, 0x9F99B0, self); }
inline s32 BotApproachTargetRef_PickBodyFrameAimOffset(Word self) { return callVia<s32>(k3_009FA260, 0x9FA260, self); }
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return call<s32>(0x9FADA0, self, {a1}); }
inline Object_17* BotPathLegLock_Get(Word self) { return call<Object_17*>(0x9FB010, self); }
inline s32 BotApproachTargetRef_BindTarget(Word self, Word a1) { return callVia<s32>(k3_009FB190, 0x9FB190, self, {a1}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, 0x9FB800, self, {a1, a2}); }
inline s32 BotPathLegManager_Register(Word self, Word a1, Word a2) { return call<s32>(0x9FC000, self, {a1, a2}); }
inline s32 BotPathLegManager_Remove(Word self, Word a1) { return callVia<s32>(k3_009FC1C0, 0x9FC1C0, self, {a1}); }
inline s32 PilotBot_OpportunisticRocketSetRocketRef(Word self, Word a1) { return call<s32>(0x9FCF90, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, 0x410630, self); }
inline s32 Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414D10, 0x414D10, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return call<s32>(0x414E10, self); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegisters(0x415620, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Vector3* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return call<Vector3*>(0x427C90, self, {a1, a2}); }
inline Vector3f* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vector3f*>(0x427EB0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_10* GameTuning_GetSingleton(Word self) { return call<Object_10*>(0x42E740, self); }
inline bool UnitInstance_IsAliveAndVisible(Word self) { return callVia<bool>(k3_0043F080, 0x43F080, self); }
inline bool Unit_UsesSmallTurnRollLimit(Word self) { return call<bool>(0x47B880, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, 0x7BBBA0, self); }
inline s32 Unit_FindAimRocket(Word self, Word a1, Word a2) { return callVia<s32>(k3_007C1EB0, 0x7C1EB0, self, {a1, a2}); }
inline float Rocket_FlightTimeToRange(Word self, Word a1) { return callFloatVia(k3_00809E10, 0x809E10, self, {a1}); }
inline s32 Rocket_SetHomingTarget(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0080AA20, 0x80AA20, self, {a1, a2, a3}); }
inline s32 EntityAncestor(Word self, Word a1) { return callVia<s32>(k3_00923810, 0x923810, self, {a1}); }
}
}
