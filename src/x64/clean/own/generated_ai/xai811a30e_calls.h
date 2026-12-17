// xai811a30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai811a30e_types.h"

namespace game::xai811a30e {
constexpr u32 kTable_WeaponDirector = game::exe::vtable::DirectorSettingMessage;   // table of functions
inline s32* const table_E0A4F8 = &global<s32>(game::exe::var::categories::artillery);
inline s32* const table_E0A510 = &global<s32>(game::exe::var::categories::antiAir);
inline s32* const table_E0A520 = &global<s32>(game::exe::var::categories::torpedoes);
inline u8& g_E0C978 = global<u8>(game::exe::var::modifiersOn);
inline float& g_E0E304 = global<float>(game::exe::var::data::data_E0E304);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(game::exe::var::modifiers);
namespace exe {
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_00415620, game::exe::fn::other::BSP_Math_ClampFloatByRef, self, edx_, {a1}); }
inline s32 AvoidZoneGroup_ZoneContainingPoint(Word self, Word a1) { return callVia<s32>(k3_004178F0, game::exe::fn::avoidZoneGroup::zoneContainingPoint, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline AvoidZoneGroup* ShipClass_NavigationGroupAtDepth(Word self, Word a1) { return callVia<AvoidZoneGroup*>(k3_0082ADA0, game::exe::fn::ship::createBody, self, {a1}); }
inline float ShipClass_TurnCircleRadiusAtThrottle(Word self, Word a1) { return callFloatVia(k3_0082E960, game::exe::fn::planes::BSP_ShipClass_TurnCircleRadiusAtThrottle, self, {a1}); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, game::exe::fn::sea::modifierProduct, self, {a1, a2}); }
}
}
