// xshared505620m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared505620m_types.h"

namespace game::xshared505620m {
constexpr u32 kText_Stearring = game::exe::var::text::Stearring;   // "Stearring"
constexpr u32 kText_ingame_sections_engine = game::exe::var::text::ingame_sections_engine;   // "ingame.sections_engine"
constexpr u32 kText_ingame_sections_fuel = game::exe::var::text::ingame_sections_fuel;   // "ingame.sections_fuel"
constexpr u32 kText_ingame_sections_magazine = game::exe::var::text::ingame_sections_magazine;   // "ingame.sections_magazine"
constexpr u32 kText_none = game::exe::var::text::none;   // "none"
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
inline Ref<Object_14>& g_E198C4 = global<Ref<Object_14>>(game::exe::var::view);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Object_8* GlobalConfig_GetSingleton(Word self) { return callVia<Object_8*>(k3_00432650, game::exe::fn::score::settings, self); }
inline s32 HitRecord_Reset(Word self) { return callVia<s32>(k3_00470470, game::exe::fn::hit::reset, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline EntityPose* Game_GetControlledVehicle() { return callVia<EntityPose*>(k3_004B4B00, game::exe::fn::hud::playerUnit, 0); }
inline float HudUnitPickScreen_ScreenCentreDistanceSq(Word a1) { return callFloatVia(k3_00522050, game::exe::fn::hud::BSP_HudUnitPickScreen_ScreenCentreDistanceSq, 0, {a1}); }
inline bool HudUnitPick_UnitInLineOfSight(Word a1) { return callVia<bool>(k3_005220C0, game::exe::fn::entity::isInSight, 0, {a1}); }
inline EntityPose* HudMapScreen_PickNearestUnit(Word self, Word a1) { return callVia<EntityPose*>(k3_005A1310, game::exe::fn::hud::BSP_HudMapScreen_PickNearestUnit, self, {a1}); }
inline u8 SzurkeNyil_ContainsUnit(Word self, Word a1) { return callVia<u8>(k3_008DDF90, game::exe::fn::hud::isTarget, self, {a1}); }
inline s32 GunBot_InterceptSolution(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00901C20, game::exe::fn::crew::leadTarget, self, edx_, {a1, a2, a3, a4}); }
inline bool SpatialIndex_QuerySegmentExcluding(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<bool>(k3_009043A0, game::exe::fn::other::BSP_SpatialIndex_QuerySegmentExcluding, 0, {a1, a2, a3, a4, a5}); }
inline EntityPose* EntityAncestor(Word self, Word a1) { return callVia<EntityPose*>(k3_00923810, game::exe::fn::entity::ancestor, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
}
}
