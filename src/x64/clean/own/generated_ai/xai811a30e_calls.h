// xai811a30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai811a30e_types.h"

namespace game::xai811a30e {
constexpr u32 kTable_WeaponDirector = 0xCFD9C4;   // table of functions
inline s32* const table_E0A4F8 = &global<s32>(0xE0A4F8);
inline s32* const table_E0A510 = &global<s32>(0xE0A510);
inline s32* const table_E0A520 = &global<s32>(0xE0A520);
inline u8& g_E0C978 = global<u8>(0xE0C978);
inline float& g_E0E304 = global<float>(0xE0E304);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(0xF88C30);
namespace exe {
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegisters(0x415620, self, edx_, {a1}); }
inline s32 AvoidZoneGroup_ZoneContainingPoint(Word self, Word a1) { return callVia<s32>(k3_004178F0, 0x4178F0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline AvoidZoneGroup* ShipClass_NavigationGroupAtDepth(Word self, Word a1) { return callVia<AvoidZoneGroup*>(k3_0082ADA0, 0x82ADA0, self, {a1}); }
inline float ShipClass_TurnCircleRadiusAtThrottle(Word self, Word a1) { return callFloat(0x82E960, self, {a1}); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, 0x8E6430, self, {a1, a2}); }
}
}
