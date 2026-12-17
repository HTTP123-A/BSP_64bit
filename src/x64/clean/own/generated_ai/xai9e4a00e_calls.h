// xai9e4a00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9e4a00e_types.h"

namespace game::xai9e4a00e {
constexpr u32 kTable_HudWeaponGroupArray = game::exe::vtable::WeaponGroupUnitWatcher;   // table of functions
constexpr u32 kTable_LandStateObserverVector = game::exe::var::rdata::rdata_CF5C94;   // table of functions
constexpr u32 kTable_ShipAi = game::exe::var::rdata::rdata_D21990;   // table of functions
constexpr u32 kTable_ShipAi_ = game::exe::var::rdata::rdata_D21994;   // table of functions
constexpr u32 kTable_Vt00D056D0 = game::exe::var::rdata::rdata_D056D0;   // table of functions
constexpr u32 kText_x = game::exe::var::rdata::rdata_D05704;   // "@>{"
namespace exe {
inline s32 ShipAiObserverMember_DestructBody(Word self) { return callVia<s32>(k3_009D60F0, game::exe::fn::ships::BSP_ShipAiObserverMember_DestructBody, self); }
inline s32 ShipAiBrain_DestructMembers(Word self) { return callVia<s32>(k3_009DB470, game::exe::fn::ships::BSP_ShipAiBrain_DestructMembers, self); }
inline s32 ShipAiTraffic_ListHeadNode() { return callVia<s32>(k3_009DF8F0, game::exe::fn::ships::BSP_ShipAiTraffic_ListHeadNode, 0); }
inline s32 Unknown_Dtor(Word self) { return callVia<s32>(k3_009E0130, game::exe::fn::other::Unknown_Dtor_009e0130, self); }
inline s32 STL_List_Destroy(Word self) { return callVia<s32>(k3_009E48A0, game::exe::fn::other::STL_List_Destroy_009e48a0, self); }
inline ShipAi* ShipAi_AttackMoveRingConstruct(Word self, Word a1) { return callVia<ShipAi*>(k3_009E5530, game::exe::fn::ships::BSP_ShipAi_AttackMoveRingConstruct, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 ObserverMember9348_Destruct(Word self) { return callVia<s32>(k3_006E0860, game::exe::fn::director::destructTargetWatcher, self); }
inline s32 ShipAi_RangeCurveClear(Word self) { return callVia<s32>(k3_00954940, game::exe::fn::ships::BSP_ShipAi_RangeCurveClear, self); }
inline float Unit_RateExpectedWeaponDamage(Word self, Word a1) { return callFloatVia(k3_0095EB40, game::exe::fn::unit::expectedDamage, self, {a1}); }
}
}
