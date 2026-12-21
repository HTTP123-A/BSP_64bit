// director.h - the object that keeps the orders of a unit, and what one can ask and tell it.
#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ai_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/weapons/director/state/progress.h"
#include "own/weapons/director/state/settings.h"

namespace game::ai {
struct Director { u32 table; };                                             // keeps the orders of a unit: ordersOf(director); how far it is: progressOf(director), what it may do: settingsOf(director)

inline ::weapons::director::Orders& ordersOf(const Director* director) { return ::weapons::director::ordersOf(director); }
inline const ::weapons::director::Settings& settingsOf(const Director* director) { return ::weapons::director::settingsOf(director); }

// ---- orders
inline s32 groupOfOrder(u32 order) { return callVirtual<s32>(Ref<void>{order}.get(), 3); }                                   // 1, 2 = some kind of attack
inline bool isAttack(u32 order) { const s32 group = groupOfOrder(order); return group == 1 || group == 2; }
inline bool usesOrdnance(u32 order) { return callVia<bool>(k3_009F6D80, ::game::exe::fn::command::isOrdnanceAttackClass, 0, {order}); }
inline Unit* unitOf(const ::weapons::OrderTarget& target) { return reinterpret_cast<Unit*>(target.resolve()); }
inline u32 firstOrder(const Director* director) { return ordersOf(director).slots[0].order.address; }                         // the one that runs now: orderNow()
inline const ::weapons::OrderTarget& orderedTarget(const Director* director) { return ::weapons::director::activeTarget(director); }   // of the order that runs now
inline void endOrder(Director* director, u32 order) { callVia<u32>(k3_0071E430, ::game::exe::fn::weaponDirector::endCommand, director, {order, 1}); }
inline void endOrderNow(Director* director) { endOrder(director, orderNow(director)); }
inline void addOrder(Director* director, u32 order, const Target& target) { callVia<u32>(k3_0071ECF0, ::game::exe::fn::planes::issueOrder, director, {order, &target}); }
inline void insertOrder(Director* director, u32 order, const Target& target) { callVia<u32>(k3_0071D980, ::game::exe::fn::weaponDirector::sendOverrideCommand, director, {order, &target}); }
inline void setOwnTargets(Director* director, s32 stage) { callVia<u32>(k3_0071D9E0, ::game::exe::fn::planes::raiseStage, director, {stage}); }                              // ?

inline bool isOutsideMap(const Vec3& place) { return callVia<bool>(k3_0071C4F0, ::game::exe::fn::planes::isOutsideMap, owners::game<Ref<Game>>().get(), {&place}); }
inline bool isLedByComputer(const Unit* unit) { return unit->leadingParty == 8 || call<bool>(::game::exe::fn::entity::isComputerPlayer, 0, {unit->leadingParty}); }
}  // namespace game::ai
