// xai9f3ba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9f3ba0e_types.h"

namespace game::xai9f3ba0e {
constexpr u32 kTable_AutoTargetBase = game::exe::var::rdata::rdata_D21B40;   // table of functions
constexpr u32 kTable_ShipAiGunBot = game::exe::var::rdata::rdata_D21808;   // table of functions
constexpr u32 kTable_ShipAiGunBot_ = game::exe::var::rdata::rdata_D217F0;   // table of functions
constexpr u32 kTable_ShipAiGunBot__ = game::exe::var::rdata::rdata_D21ACC;   // table of functions
constexpr u32 kTable_ShipAiGunBot___ = game::exe::var::rdata::rdata_D21AC8;   // table of functions
constexpr u32 kTable_ShipAiGunBot____ = game::exe::var::rdata::rdata_D21AC4;   // table of functions
constexpr u32 kText_x = game::exe::var::rdata::rdata_D05704;   // "@>{"
namespace exe {
inline s32 ShipAi_PredictTrackCrossing(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D8CE0, game::exe::fn::ships::BSP_ShipAi_PredictTrackCrossing, self, {a1, a2}); }
inline ShipAi* ShipAi_FindNeighbourNode(Word self, Word a1) { return callVia<ShipAi*>(k3_009DA690, game::exe::fn::ships::BSP_ShipAi_FindNeighbourNode, self, {a1}); }
inline s32 ShipAiBrain_Destruct(Word self) { return callVia<s32>(k3_009E8C10, game::exe::fn::ships::BSP_ShipAiBrain_Destruct, self); }
inline s32 ShipAi_NeighbourPassSideWindow(Word self) { return callVia<s32>(k3_009EF350, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow, self); }
inline s32 ShipAi_RefreshTurnClearance(Word self, Word a1) { return callVia<s32>(k3_009EF910, game::exe::fn::ships::BSP_ShipAi_RefreshTurnClearance, self, {a1}); }
inline s32 ShipAi_OrderTailNeighbourPass(Word self, Word a1) { return callVia<s32>(k3_009F0100, game::exe::fn::ships::BSP_ShipAi_OrderTailNeighbourPass, self, {a1}); }
inline s32 ShipAi_BrainConstruct(Word self, Word a1) { return callVia<s32>(k3_009F39C0, game::exe::fn::ships::BSP_ShipAi_BrainConstruct, self, {a1}); }
inline ShipAiGunBot* ShipAiGunBot_Construct(Word self, Word a1) { return callVia<ShipAiGunBot*>(k3_009F3BA0, game::exe::fn::weapons::BSP_ShipAiGunBot_Construct, self, {a1}); }
inline s32 ShipAi_DriveOrderRing(Word self, Word a1) { return callVia<s32>(k3_009F3F80, game::exe::fn::ships::BSP_ShipAi_DriveOrderRing, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_00415620, game::exe::fn::other::BSP_Math_ClampFloatByRef, self, edx_, {a1}); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline float UnitGroup_GetSpeedCeiling(Word self) { return callFloatVia(k3_0070D0F0, game::exe::fn::other::BSP_UnitGroup_GetSpeedCeiling, self); }
inline float UnitGroup_ReduceMemberSpeeds(Word self) { return callFloatVia(k3_0070D140, game::exe::fn::other::BSP_UnitGroup_ReduceMemberSpeeds, self); }
inline float UnitGroup_GetMaxFollowerTurnRadius(Word self) { return callFloatVia(k3_0070E3C0, game::exe::fn::other::BSP_UnitGroup_GetMaxFollowerTurnRadius, self); }
inline s32 TickSubnodeOwner_DestructBase(Word self) { return callVia<s32>(k3_007293D0, game::exe::fn::other::BSP_TickSubnodeOwner_DestructBase, self); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0072BBD0, game::exe::fn::weapons::BSP_GunBot_ConstructBase, self, {a1}); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, game::exe::fn::entity::isOccupantOwner, self); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return callVia<bool>(k3_007788B0, game::exe::fn::unit::isFormationFollower, self, {Word(a)...}); }
inline bool Unit_ClassHasAttackSlot(Word self) { return callVia<bool>(k3_00779AA0, game::exe::fn::plane::isKamikaze, self); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, game::exe::fn::hullBody::referenceSpeed, self); }
inline s32 UnitHeadingCommand_SetLimitedTarget(Word self, Word a1) { return callVia<s32>(k3_00811960, game::exe::fn::ai::BSP_UnitHeadingCommand_SetLimitedTarget, self, {a1}); }
inline float ShipClass_GetTurnRadius(Word self) { return callFloatVia(k3_0082E850, game::exe::fn::ship::turnRadius, self); }
inline s32 UnitGunneryAi_SetFlag7DClearGunTargets(Word self, Word a1) { return callVia<s32>(k3_00863780, game::exe::fn::unitGunneryAi::setFlag7DClearGunTargets, self, {a1}); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, game::exe::fn::weapons::BSP_GunBot_Attach, self, {a1}); }
}
}
