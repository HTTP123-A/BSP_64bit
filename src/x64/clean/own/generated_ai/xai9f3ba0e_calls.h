// xai9f3ba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9f3ba0e_types.h"

namespace game::xai9f3ba0e {
constexpr u32 kTable_AutoTargetBase = 0xD21B40;   // table of functions
constexpr u32 kTable_ShipAiGunBot = 0xD21808;   // table of functions
constexpr u32 kTable_ShipAiGunBot_ = 0xD217F0;   // table of functions
constexpr u32 kTable_ShipAiGunBot__ = 0xD21ACC;   // table of functions
constexpr u32 kTable_ShipAiGunBot___ = 0xD21AC8;   // table of functions
constexpr u32 kTable_ShipAiGunBot____ = 0xD21AC4;   // table of functions
constexpr u32 kText_x = 0xD05704;   // "@>{"
namespace exe {
inline s32 ShipAi_PredictTrackCrossing(Word self, Word a1, Word a2) { return call<s32>(0x9D8CE0, self, {a1, a2}); }
inline ShipAi* ShipAi_FindNeighbourNode(Word self, Word a1) { return callVia<ShipAi*>(k3_009DA690, 0x9DA690, self, {a1}); }
inline s32 ShipAiBrain_Destruct(Word self) { return callVia<s32>(k3_009E8C10, 0x9E8C10, self); }
inline s32 ShipAi_NeighbourPassSideWindow(Word self) { return call<s32>(0x9EF350, self); }
inline s32 ShipAi_RefreshTurnClearance(Word self, Word a1) { return call<s32>(0x9EF910, self, {a1}); }
inline s32 ShipAi_OrderTailNeighbourPass(Word self, Word a1) { return call<s32>(0x9F0100, self, {a1}); }
inline s32 ShipAi_BrainConstruct(Word self, Word a1) { return call<s32>(0x9F39C0, self, {a1}); }
inline ShipAiGunBot* ShipAiGunBot_Construct(Word self, Word a1) { return callVia<ShipAiGunBot*>(k3_009F3BA0, 0x9F3BA0, self, {a1}); }
inline s32 ShipAi_DriveOrderRing(Word self, Word a1) { return call<s32>(0x9F3F80, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegisters(0x415620, self, edx_, {a1}); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline float UnitGroup_GetSpeedCeiling(Word self) { return callFloatVia(k3_0070D0F0, 0x70D0F0, self); }
inline float UnitGroup_ReduceMemberSpeeds(Word self) { return callFloatVia(k3_0070D140, 0x70D140, self); }
inline float UnitGroup_GetMaxFollowerTurnRadius(Word self) { return callFloatVia(k3_0070E3C0, 0x70E3C0, self); }
inline s32 TickSubnodeOwner_DestructBase(Word self) { return callVia<s32>(k3_007293D0, 0x7293D0, self); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return call<s32>(0x72BBD0, self, {a1}); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, 0x778890, self); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return call<bool>(0x7788B0, self, {Word(a)...}); }
inline bool Unit_ClassHasAttackSlot(Word self) { return callVia<bool>(k3_00779AA0, 0x779AA0, self); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, 0x80FC30, self); }
inline s32 UnitHeadingCommand_SetLimitedTarget(Word self, Word a1) { return callVia<s32>(k3_00811960, 0x811960, self, {a1}); }
inline float ShipClass_GetTurnRadius(Word self) { return callFloatVia(k3_0082E850, 0x82E850, self); }
inline s32 UnitGunneryAi_SetFlag7DClearGunTargets(Word self, Word a1) { return callVia<s32>(k3_00863780, 0x863780, self, {a1}); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, 0x8FBC80, self, {a1}); }
}
}
