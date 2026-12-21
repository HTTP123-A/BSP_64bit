// auto_target.cpp - a ship or fort without orders looks for something to shoot at: every few moments the director gets the best target in sight.
#include "director_types.h"
#include "../random.h"
#include "../class_tables.h"

namespace weapons {
namespace {
constexpr float kLookEvery = 1.0f;                                        // seconds between two looks
constexpr float worst = 3.4028234663852886e38f;                           // the score of no target

AutoTarget* construct(AutoTarget* a, Director* d) {
    setRef(a->unknown04, d);
    a->table = tables::rdata_D21B48;
    a->unit = d->ship;
    call(exe::fn::ai::BSP_AutoTarget_SearchStateInit, &a->finder, {d->ship});
    auto& search = director::beginTargetSearch(a);
    search.interval = kLookEvery;
    search.timeLeft = -randomBetween(0.0f, 1.0f);      // not all ships look in the same step
    setRef(a->director, d);
    search.scoreNow = worst;
    return a;
}

bool isWide() { return (game::cpu().cw & 0x300) != 0; }                   // the floating point unit of the game counts in double
template <class Real> bool isDue(director::TargetSearch& search, float seconds) {
    const Real left = search.timeLeft;
    const bool due = seconds >= search.timeLeft;
    search.timeLeft = static_cast<float>(due ? left + (static_cast<Real>(search.interval) - seconds) : left - seconds);
    return due;
}
Entity* playersTarget(Director* d, Entity* target) {                      // what the player chose for the guns, while they can still shoot at it
    if (!target || !director::targetRuleOf(d).isPrimary) return nullptr;
    const OrderTarget wanted = OrderTarget::of(target);
    return acceptsTarget(orderOf(Order::attackMove), &wanted) ? target : nullptr;
}
Entity* bestInSight(AutoTarget* a, director::TargetSearch& search) {
    if (director::progressOf(a->director.get()).active != kOverride) search.scoreNow = worst;
    call(exe::fn::ai::BSP_AutoTarget_ScanPartyList, &a->finder);
    if (!a->finder.best) return nullptr;
    const float score = a->finder.score;
    if (!call<bool>(exe::fn::ai::BSP_AutoTarget_SwitchAllowed, 0, {score, search.scoreNow})) return nullptr;
    search.scoreNow = score;
    return a->finder.best.get();
}
void lookForTarget(AutoTarget* a, float seconds) {
    auto& search = director::targetSearchOf(a);
    if (!(isWide() ? isDue<double>(search, seconds) : isDue<float>(search, seconds))) return;
    Director* d = a->director.get();
    if (call<bool>(exe::fn::unit::isFormationFollower, a->unit)) {
        if (d->orders().current() && !d->currentIs(Order::follow)) call(exe::fn::unitLife::leaveGroup, a->unit, {0});
        return;
    }
    if (a->unit->isSteeredByHand) return;
    if (!call<bool>(exe::fn::weapons::BSP_WeaponDirector_AutoTargetEnabled, a)) {
        if (director::progressOf(d).active == kOverride) finishOverride(d, kDone);
        return;
    }
    Entity* before = fireTargetOf(d);
    Entity* target = playersTarget(d, before);
    if (!target) target = bestInSight(a, search);
    if (!target || target == d->orders().override.target.resolve() || !acceptsNewTarget(d)) return;
    if (a->givesOrder) {
        const OrderTarget wanted = OrderTarget::of(target);
        sendOverride(d, orderOf(Order::attackMove), &wanted);
    }
    const bool hasTarget = before == target || fireTargetOf(d);
    if (!hasTarget || !director::targetRuleOf(d).isPrimary) setFireTarget(d, target, false);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::director::constructAutoTarget), "weapon_director_auto_target", "construct", GAME_MEMBER(construct)},
    {0x9F5DA0, "weapon_director_auto_target", "lookForTarget", GAME_MEMBER(lookForTarget)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace weapons
