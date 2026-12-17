// xmenu523130y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu523130y_types.h"

namespace game::xmenu523130y {
constexpr u32 kText_N_A = game::exe::var::text::N_A;   // "N/A"
constexpr u32 kText_attackmove = game::exe::var::strings::attackMove;   // "attackmove"
constexpr u32 kText_target_cycle_d_d_s = game::exe::var::text::target_cycle_d_d_s;   // "target cycle: %d/%d -> %s"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
inline Ref<Unit>& g_E188D8 = global<Ref<Unit>>(game::exe::var::playerObject);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
inline float HudUnitPickScreen_ScreenCentreDistanceSq(Word a1) { return callFloatVia(k3_00522050, game::exe::fn::hud::BSP_HudUnitPickScreen_ScreenCentreDistanceSq, 0, {a1}); }
inline bool HudUnitPick_UnitInLineOfSight(Word a1) { return callVia<bool>(k3_005220C0, game::exe::fn::entity::isInSight, 0, {a1}); }
inline s32 function_524DC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00524DC0, game::exe::fn::menu::fn_524DC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_525170(Word self) { return callVia<s32>(k3_00525170, game::exe::fn::menu::fn_525170, self); }
inline s32 HudUnitPickScreen_CollectCandidates(Word self) { return callVia<s32>(k3_00525F80, game::exe::fn::hud::BSP_HudUnitPickScreen_CollectCandidates, self); }
inline s32 HudUnitPickScreen_RefreshCycleList(Word self) { return callVia<s32>(k3_00526180, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList, self); }
inline bool Unit_DirectorFlagsAllow(Word self, Word edx_) { return callRegistersVia<bool>(k3_0071C060, game::exe::fn::unit::directorAllows, self, edx_); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline bool Unit_SensorsDetectUnit(Word self, Word edx_, Word a1) { return callRegistersVia<bool>(k3_00804350, game::exe::fn::other::BSP_Unit_SensorsDetectUnit, self, edx_, {a1}); }
inline s32 ControlledTarget(Word self) { return callVia<s32>(k3_00927880, game::exe::fn::ai::BSP_ControlledTarget, self); }
}
}
