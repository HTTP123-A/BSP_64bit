// xai99ba10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai99ba10e_types.h"

namespace game::xai99ba10e {
constexpr u32 kFunction_PilotPlanElement_Destruct = game::exe::fn::planes::BSP_PilotPlanElement_Destruct;
constexpr u32 kFunction_PilotPlan_Construct = game::exe::fn::planes::BSP_PilotPlan_Construct;
constexpr u32 kTable_BotTask = game::exe::var::rdata::rdata_D05708;   // table of functions
constexpr u32 kTable_PilotPlanElement = game::exe::var::rdata::rdata_D056E8;   // table of functions
constexpr u32 kText_x = game::exe::var::rdata::rdata_D05704;   // "@>{"
inline float& g_E0E2EC = global<float>(game::exe::var::data::data_E0E2EC);
inline Ref<Object_14>& g_E198C4 = global<Ref<Object_14>>(game::exe::var::view);
inline u16& g_F876B8 = global<u16>(game::exe::var::pictureParity);
inline s32& g_F8A30C = global<s32>(game::exe::var::data::data_F8A30C);
namespace exe {
inline s32 PilotBot_SeedPlanSlots(Word self) { return callVia<s32>(k3_0099B450, game::exe::fn::planes::BSP_PilotBot_SeedPlanSlots, self); }
inline bool PilotAvoidBands_Search(Word self, Word a1) { return callVia<bool>(k3_0099B940, game::exe::fn::planes::BSP_PilotAvoidBands_Search, self, {a1}); }
inline float PilotBot_SlewSlot(Word self, Word a1, Word a2) { return callFloatVia(k3_0099BB40, game::exe::fn::planes::BSP_PilotBot_SlewSlot, self, {a1, a2}); }
inline PilotPlan* PilotPlan_Construct(Word self, Word a1) { return callVia<PilotPlan*>(k3_0099BE30, game::exe::fn::planes::BSP_PilotPlan_Construct_0099be30, self, {a1}); }
inline s32 BotTaskGun_Construct(Word self, Word a1) { return callVia<s32>(k3_009FAAD0, game::exe::fn::weapons::BSP_BotTaskGun_Construct, self, {a1}); }
inline s32 BotTaskGun_InitAimParameters(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FAB60, game::exe::fn::weapons::BSP_BotTaskGun_InitAimParameters, self, {a1, a2, a3, a4}); }
inline s32 PilotBot_OpportunisticRocketConstruct(Word self, Word a1) { return callVia<s32>(k3_009FCEF0, game::exe::fn::weapons::BSP_PilotBot_OpportunisticRocketConstruct, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Vec3* TargetDescriptor_ResolvePosition(Word self, Word a1) { return callVia<Vec3*>(k3_006F7DD0, game::exe::fn::orderTarget::position, self, {a1}); }
inline Object_19* WeaponDirector_CurrentCommand(Word self) { return callVia<Object_19*>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline TargetDescriptor* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<TargetDescriptor*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline s32 PilotPlan_ResetCommandTimer(Word self) { return callVia<s32>(k3_007D7A40, game::exe::fn::planes::BSP_PilotPlan_ResetCommandTimer, self); }
}
}
