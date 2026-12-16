// xplanes7ec490e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7ec490e_types.h"

namespace game::xplanes7ec490e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_AirOps = 0xCF6514;   // table of functions
constexpr u32 kTable_CommandControllerBase = 0xCFD99C;   // table of functions
constexpr u32 kTable_PlaneFxComponent = 0xD05E94;   // table of functions
constexpr u32 kTable_PlaneFxComponent_ = 0xD0865C;   // table of functions
constexpr u32 kTable_PlaneFxComponent__ = 0xD08640;   // table of functions
constexpr u32 kTable_PlaneSquadron = 0xD087C0;   // table of functions
constexpr u32 kTable_PlaneSquadron_ = 0xD087A8;   // table of functions
constexpr u32 kTable_PlaneSquadron__ = 0xD087A0;   // table of functions
constexpr u32 kTable_PlaneSquadron___ = 0xD0879C;   // table of functions
constexpr u32 kTable_PlaneSquadron____ = 0xD08794;   // table of functions
constexpr u32 kTable_PlaneSquadron_____ = 0xD0877C;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD08740;   // table of functions
constexpr u32 kTable_SquadronLaunchTask = 0xD08AE4;   // table of functions
constexpr u32 kTable_WarningManager = 0xCF938C;   // table of functions
constexpr u32 kText_DyingBigPlane = 0xD086CC;   // "DyingBigPlane"
constexpr u32 kText_DyingSmallPlane = 0xD086DC;   // "DyingSmallPlane"
constexpr u32 kText_FallingBigPlane = 0xD086A8;   // "FallingBigPlane"
constexpr u32 kText_FallingSmallPlane = 0xD086B8;   // "FallingSmallPlane"
constexpr u32 kText__8e = 0xCF6494;   // " 8e"
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, 0xBD2FC0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 GameTuning_GetSingleton(Word self) { return call<s32>(0x42E740, self); }
inline s32 function_440580(Word self, Word a1) { return callVia<s32>(k3_00440580, 0x440580, self, {a1}); }
inline s32 Entity_GetVisualClassField160(Word self) { return callVia<s32>(k3_00476B90, 0x476B90, self); }
inline s32 STL_CheckedFloatVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x4A8F10, self, {a1, a2}); }
inline s32 LiveEffectReferences_Resize(Word self, Word a1) { return callVia<s32>(k3_004C9550, 0x4C9550, self, {a1}); }
inline s32 ObserverMember_Cleanup(Word self) { return callVia<s32>(k3_00653390, 0x653390, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 ObserverMember9348_Destruct(Word self) { return call<s32>(0x6E0860, self); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return call<s32>(0x77E380, self); }
inline s32 UnitOwnerEntity_Construct(Word self, Word a1) { return call<s32>(0x77EED0, self, {a1}); }
inline s32 PodArray4_Reserve(Word self, Word a1) { return call<s32>(0x7BD940, self, {a1}); }
inline s32 function_7C3000(Word self, Word a1) { return call<s32>(0x7C3000, self, {a1}); }
inline s32 EffectVector_Destruct(Word self) { return callVia<s32>(k3_007E2240, 0x7E2240, self); }
inline s32 PlaneEngineBase_Bind(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007E2300, 0x7E2300, self, {a1, a2, a3, a4}); }
inline s32 PlaneFxComponent_StopAllEffects(Word self, Word eax_) { return callWith<s32>(0x7EB0E0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 PlaneFxComponent_StartClassLoops(Word self) { return callVia<s32>(k3_007EB160, 0x7EB160, self); }
inline s32 ObserverEndpoint_CleanupLiveCount(Word self) { return callVia<s32>(k3_007EE620, 0x7EE620, self); }
inline s32 SessionMessage_PLANESQUADRON_CREATE_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007EF490, 0x7EF490, self, {a1, a2, a3, a4}); }
inline s32 PlaneSquadron_Destruct(Word self) { return callVia<s32>(k3_007EF9D0, 0x7EF9D0, self); }
inline ObserverMember* ObserverMember_Initialize(Word self, Word a1) { return callVia<ObserverMember*>(k3_007F0F80, 0x7F0F80, self, {a1}); }
inline s32 PilotBotSettings_Init(Word self) { return callVia<s32>(k3_007F2BD0, 0x7F2BD0, self); }
inline s32 EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00871BA0, 0x871BA0, self, edx_, {a1}); }
inline s32 UnitTickElement_Destruct(Word self) { return call<s32>(0x875490, self); }
inline s32 TickRegistration_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00875890, 0x875890, self, {a1, a2}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, 0x875B30, self); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return call<s32>(0x876020, self, {a1}); }
}
}
