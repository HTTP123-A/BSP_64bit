// xplanes7ec490e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7ec490e_types.h"

namespace game::xplanes7ec490e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_AirOps = game::exe::vtable::SquadronWatcher;   // table of functions
constexpr u32 kTable_CommandControllerBase = game::exe::var::rdata::rdata_CFD99C;   // table of functions
constexpr u32 kTable_PlaneFxComponent = game::exe::var::rdata::rdata_D05E94;   // table of functions
constexpr u32 kTable_PlaneFxComponent_ = game::exe::var::rdata::rdata_D0865C;   // table of functions
constexpr u32 kTable_PlaneFxComponent__ = game::exe::var::rdata::rdata_D08640;   // table of functions
constexpr u32 kTable_PlaneSquadron = game::exe::var::rdata::rdata_D087C0;   // table of functions
constexpr u32 kTable_PlaneSquadron_ = game::exe::var::rdata::rdata_D087A8;   // table of functions
constexpr u32 kTable_PlaneSquadron__ = game::exe::var::rdata::rdata_D087A0;   // table of functions
constexpr u32 kTable_PlaneSquadron___ = game::exe::var::rdata::rdata_D0879C;   // table of functions
constexpr u32 kTable_PlaneSquadron____ = game::exe::var::rdata::rdata_D08794;   // table of functions
constexpr u32 kTable_PlaneSquadron_____ = game::exe::var::rdata::rdata_D0877C;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D08740;   // table of functions
constexpr u32 kTable_SquadronLaunchTask = game::exe::var::rdata::rdata_D08AE4;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::vtable::TargetWatcher;   // table of functions
constexpr u32 kText_DyingBigPlane = game::exe::var::text::DyingBigPlane;   // "DyingBigPlane"
constexpr u32 kText_DyingSmallPlane = game::exe::var::text::DyingSmallPlane;   // "DyingSmallPlane"
constexpr u32 kText_FallingBigPlane = game::exe::var::text::FallingBigPlane;   // "FallingBigPlane"
constexpr u32 kText_FallingSmallPlane = game::exe::var::text::FallingSmallPlane;   // "FallingSmallPlane"
constexpr u32 kText__8e = game::exe::var::rdata::rdata_CF6494;   // " 8e"
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 GameTuning_GetSingleton(Word self) { return callVia<s32>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 function_440580(Word self, Word a1) { return callVia<s32>(k3_00440580, game::exe::fn::shared::fn_440580, self, {a1}); }
inline s32 Entity_GetVisualClassField160(Word self) { return callVia<s32>(k3_00476B90, game::exe::fn::entity::getVisualClassField160, self); }
inline s32 STL_CheckedFloatVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004A8F10, game::exe::fn::other::STL_CheckedFloatVector_Resize_004a8f10, self, {a1, a2}); }
inline s32 LiveEffectReferences_Resize(Word self, Word a1) { return callVia<s32>(k3_004C9550, game::exe::fn::other::BSP_LiveEffectReferences_Resize, self, {a1}); }
inline s32 ObserverMember_Cleanup(Word self) { return callVia<s32>(k3_00653390, game::exe::fn::other::BSP_ObserverMember_Cleanup, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 ObserverMember9348_Destruct(Word self) { return callVia<s32>(k3_006E0860, game::exe::fn::director::destructTargetWatcher, self); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return callVia<s32>(k3_0077E380, game::exe::fn::other::BSP_UnitOwnerEntity_Destruct, self); }
inline s32 UnitOwnerEntity_Construct(Word self, Word a1) { return callVia<s32>(k3_0077EED0, game::exe::fn::ordnance::construct, self, {a1}); }
inline s32 PodArray4_Reserve(Word self, Word a1) { return callVia<s32>(k3_007BD940, game::exe::fn::other::BSP_PodArray4_Reserve_007bd940, self, {a1}); }
inline s32 function_7C3000(Word self, Word a1) { return callVia<s32>(k3_007C3000, game::exe::fn::other::fn_7C3000, self, {a1}); }
inline s32 EffectVector_Destruct(Word self) { return callVia<s32>(k3_007E2240, game::exe::fn::other::BSP_EffectVector_Destruct_00D05AB8, self); }
inline s32 PlaneEngineBase_Bind(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007E2300, game::exe::fn::planes::BSP_PlaneEngineBase_Bind, self, {a1, a2, a3, a4}); }
inline s32 PlaneFxComponent_StopAllEffects(Word self, Word eax_) { return callWith<s32>(game::exe::fn::planes::BSP_PlaneFxComponent_StopAllEffects, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 PlaneFxComponent_StartClassLoops(Word self) { return callVia<s32>(k3_007EB160, game::exe::fn::planes::startLoops, self); }
inline s32 ObserverEndpoint_CleanupLiveCount(Word self) { return callVia<s32>(k3_007EE620, game::exe::fn::planes::removeStowed, self); }
inline s32 SessionMessage_PLANESQUADRON_CREATE_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007EF490, game::exe::fn::planes::BSP_SessionMessage_PLANESQUADRON_CREATE_Construc, self, {a1, a2, a3, a4}); }
inline s32 PlaneSquadron_Destruct(Word self) { return callVia<s32>(k3_007EF9D0, game::exe::fn::planes::BSP_PlaneSquadron_Destruct, self); }
inline ObserverMember* ObserverMember_Initialize(Word self, Word a1) { return callVia<ObserverMember*>(k3_007F0F80, game::exe::fn::app::BSP_ObserverMember_Initialize, self, {a1}); }
inline s32 PilotBotSettings_Init(Word self) { return callVia<s32>(k3_007F2BD0, game::exe::fn::planes::BSP_PilotBotSettings_Init, self); }
inline s32 EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00871BA0, game::exe::fn::other::BSP_EffectHandle_AcquireByName, self, edx_, {a1}); }
inline s32 UnitTickElement_Destruct(Word self) { return callVia<s32>(k3_00875490, game::exe::fn::other::BSP_UnitTickElement_Destruct, self); }
inline s32 TickRegistration_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00875890, game::exe::fn::step::construct, self, {a1, a2}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, game::exe::fn::other::BSP_TickSubnode_BaseCleanup, self); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return callVia<s32>(k3_00876020, game::exe::fn::step::move, self, {a1}); }
}
}
