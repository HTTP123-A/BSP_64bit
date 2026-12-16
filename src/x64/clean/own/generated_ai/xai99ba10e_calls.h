// xai99ba10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai99ba10e_types.h"

namespace game::xai99ba10e {
constexpr u32 kFunction_PilotPlanElement_Destruct = 0x7B3BA0;
constexpr u32 kFunction_PilotPlan_Construct = 0x99BDB0;
constexpr u32 kTable_BotTask = 0xD05708;   // table of functions
constexpr u32 kTable_PilotPlanElement = 0xD056E8;   // table of functions
constexpr u32 kText_x = 0xD05704;   // "@>{"
inline float& g_E0E2EC = global<float>(0xE0E2EC);
inline Ref<Object_14>& g_E198C4 = global<Ref<Object_14>>(0xE198C4);
inline u16& g_F876B8 = global<u16>(0xF876B8);
inline s32& g_F8A30C = global<s32>(0xF8A30C);
namespace exe {
inline s32 PilotBot_SeedPlanSlots(Word self) { return call<s32>(0x99B450, self); }
inline bool PilotAvoidBands_Search(Word self, Word a1) { return call<bool>(0x99B940, self, {a1}); }
inline float PilotBot_SlewSlot(Word self, Word a1, Word a2) { return callFloatVia(k3_0099BB40, 0x99BB40, self, {a1, a2}); }
inline PilotPlan* PilotPlan_Construct(Word self, Word a1) { return callVia<PilotPlan*>(k3_0099BE30, 0x99BE30, self, {a1}); }
inline s32 BotTaskGun_Construct(Word self, Word a1) { return call<s32>(0x9FAAD0, self, {a1}); }
inline s32 BotTaskGun_InitAimParameters(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FAB60, 0x9FAB60, self, {a1, a2, a3, a4}); }
inline s32 PilotBot_OpportunisticRocketConstruct(Word self, Word a1) { return callVia<s32>(k3_009FCEF0, 0x9FCEF0, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Vec3* TargetDescriptor_ResolvePosition(Word self, Word a1) { return call<Vec3*>(0x6F7DD0, self, {a1}); }
inline Object_19* WeaponDirector_CurrentCommand(Word self) { return callVia<Object_19*>(k3_0071BE40, 0x71BE40, self); }
inline TargetDescriptor* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<TargetDescriptor*>(k3_0071EB60, 0x71EB60, self); }
inline s32 PilotPlan_ResetCommandTimer(Word self) { return call<s32>(0x7D7A40, self); }
}
}
