// xshared505620m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared505620m_types.h"

namespace game::xshared505620m {
constexpr u32 kText_Stearring = 0xCECE3C;   // "Stearring"
constexpr u32 kText_ingame_sections_engine = 0xCECE24;   // "ingame.sections_engine"
constexpr u32 kText_ingame_sections_fuel = 0xCECE0C;   // "ingame.sections_fuel"
constexpr u32 kText_ingame_sections_magazine = 0xCECE48;   // "ingame.sections_magazine"
constexpr u32 kText_none = 0xCE43EC;   // "none"
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
inline Ref<Object_14>& g_E198C4 = global<Ref<Object_14>>(0xE198C4);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Object_8* GlobalConfig_GetSingleton(Word self) { return call<Object_8*>(0x432650, self); }
inline s32 HitRecord_Reset(Word self) { return call<s32>(0x470470, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline EntityPose* Game_GetControlledVehicle() { return call<EntityPose*>(0x4B4B00, 0); }
inline float HudUnitPickScreen_ScreenCentreDistanceSq(Word a1) { return callFloat(0x522050, 0, {a1}); }
inline bool HudUnitPick_UnitInLineOfSight(Word a1) { return call<bool>(0x5220C0, 0, {a1}); }
inline EntityPose* HudMapScreen_PickNearestUnit(Word self, Word a1) { return callVia<EntityPose*>(k3_005A1310, 0x5A1310, self, {a1}); }
inline u8 SzurkeNyil_ContainsUnit(Word self, Word a1) { return call<u8>(0x8DDF90, self, {a1}); }
inline s32 GunBot_InterceptSolution(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x901C20, self, edx_, {a1, a2, a3, a4}); }
inline bool SpatialIndex_QuerySegmentExcluding(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<bool>(0x9043A0, 0, {a1, a2, a3, a4, a5}); }
inline EntityPose* EntityAncestor(Word self, Word a1) { return callVia<EntityPose*>(k3_00923810, 0x923810, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
}
}
