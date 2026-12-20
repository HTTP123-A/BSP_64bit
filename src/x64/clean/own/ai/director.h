// director.h - the object that keeps the orders of a unit, and what one can ask and tell it.
#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ai_calls.h"

namespace game::ai {
struct Director {                                                            // keeps the orders of a unit
    u32 table;
    u8 unknown04[0x2C];
    s32 stance;                                                              // 1 = looks for targets, 2 = holds ?
    u8 unknown34[8], firesFreely, movesFreely, unknown3E[0x16];              // ?
    u32 order;                                                               // the first order; the one that runs now: orderNow()
    Target target;
    u8 unknown70[0x11C];
    u32 guard;                                                               // ? place to which it must stay near
};
AT(Director, stance, 0x30); AT(Director, firesFreely, 0x3C); AT(Director, order, 0x54); AT(Director, target, 0x58); AT(Director, guard, 0x18C);

// ---- orders
inline s32 groupOfOrder(u32 order) { return callVirtual<s32>(Ref<void>{order}.get(), 3); }                                   // 1, 2 = some kind of attack
inline bool isAttack(u32 order) { const s32 group = groupOfOrder(order); return group == 1 || group == 2; }
inline bool usesOrdnance(u32 order) { return callVia<bool>(k3_009F6D80, ::game::exe::fn::command::isOrdnanceAttackClass, 0, {order}); }
inline Unit* unitOf(const Target* target) { return callVia<Unit*>(k3_00521EA0, ::game::exe::fn::crew::orderedTarget, target); }
inline void endOrder(Director* director, u32 order) { callVia<u32>(k3_0071E430, ::game::exe::fn::weaponDirector::endCommand, director, {order, 1}); }
inline void endOrderNow(Director* director) { endOrder(director, orderNow(director)); }
inline void addOrder(Director* director, u32 order, const Target& target) { callVia<u32>(k3_0071ECF0, ::game::exe::fn::planes::issueOrder, director, {order, &target}); }
inline void insertOrder(Director* director, u32 order, const Target& target) { callVia<u32>(k3_0071D980, ::game::exe::fn::weaponDirector::sendOverrideCommand, director, {order, &target}); }
inline void setOwnTargets(Director* director, s32 stage) { callVia<u32>(k3_0071D9E0, ::game::exe::fn::planes::raiseStage, director, {stage}); }                              // ?

inline bool isOutsideMap(const Vec3& place) { return callVia<bool>(k3_0071C4F0, ::game::exe::fn::planes::isOutsideMap, owners::game<Ref<Game>>().get(), {&place}); }
inline bool isLedByComputer(const Unit* unit) { return unit->leadingParty == 8 || call<bool>(::game::exe::fn::entity::isComputerPlayer, 0, {unit->leadingParty}); }
}  // namespace game::ai
