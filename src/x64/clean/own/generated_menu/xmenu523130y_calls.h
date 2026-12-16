// xmenu523130y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu523130y_types.h"

namespace game::xmenu523130y {
constexpr u32 kText_N_A = 0xCECE08;   // "N/A"
constexpr u32 kText_attackmove = 0xCECCA8;   // "attackmove"
constexpr u32 kText_target_cycle_d_d_s = 0xCECDEC;   // "target cycle: %d/%d -> %s"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
inline Ref<Unit>& g_E188D8 = global<Ref<Unit>>(0xE188D8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
inline float HudUnitPickScreen_ScreenCentreDistanceSq(Word a1) { return callFloat(0x522050, 0, {a1}); }
inline bool HudUnitPick_UnitInLineOfSight(Word a1) { return call<bool>(0x5220C0, 0, {a1}); }
inline s32 function_524DC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00524DC0, 0x524DC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_525170(Word self) { return callVia<s32>(k3_00525170, 0x525170, self); }
inline s32 HudUnitPickScreen_CollectCandidates(Word self) { return call<s32>(0x525F80, self); }
inline s32 HudUnitPickScreen_RefreshCycleList(Word self) { return call<s32>(0x526180, self); }
inline bool Unit_DirectorFlagsAllow(Word self, Word edx_) { return callRegistersVia<bool>(k3_0071C060, 0x71C060, self, edx_); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline bool Unit_SensorsDetectUnit(Word self, Word edx_, Word a1) { return callRegisters<bool>(0x804350, self, edx_, {a1}); }
inline s32 ControlledTarget(Word self) { return call<s32>(0x927880, self); }
}
}
