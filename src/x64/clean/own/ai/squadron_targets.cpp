// squadron_targets.cpp - how a squadron of the computer looks for targets itself, and when it gives an order up.
#include "director.h"
#include "squadron_orders.h"
#include "radar_contacts.h"   // ours: [realism] radar_contact
#include "own/shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../exe/addresses.h"
#include <cmath>
#include <mutex>
#include <set>
#include <string_view>
#include <tuple>

namespace ultra { void Log(const char*, ...); }

namespace game::ai {


namespace {
constexpr s32 kAnyLevelBomber = 0x13, kAnyBase = 2;
constexpr u32 kAttackOrders[] = {::game::exe::var::ai::cmdBombDive, ::game::exe::var::ai::cmdBombKamikaze, ::game::exe::var::ai::cmdBomb, ::game::exe::var::ai::withValue, ::game::exe::var::ai::withValue2, ::game::exe::var::ai::withValue3, ::game::exe::var::ai::captureAttack};         // with bombs, torpedoes and so on

// ---- questions about units
const Unit* baseOf(const Unit* unit) { return callVirtual<const Unit*>(unit, 80); }                                    // ? the airfield or harbour to which it belongs; null = none
bool isSpared(const Unit* unit) {                                            // ? its base may not be attacked
    return baseOf(unit) && baseOf(unit)->isProtected;                       // asked twice (9F7023, 9F7033)
}
struct Sighting { u32 unknown00; Ref<Unit> unit; };
struct SightingNode { u32 unknown00; Ref<SightingNode> next; Ref<Sighting> sighting; };
struct SightingList { u8 unknown00[0x14]; Ref<SightingNode> first; };
enum { kSeen, kEchoes };                                                      // the enemies the side sees; the units it has at level 1 only, neutral ones too
struct Sightings { u8 unknown000[0xDD4]; SightingList lists[2]; };
static_assert(offsetof(Sightings, lists[kSeen].first) == 0xDE8 && offsetof(Sightings, lists[kEchoes].first) == 0xE00);
const Sightings* enemiesSeenBy(s32 side) { return callRegisters<const Sightings*>(::game::exe::fn::entity::knowledgeOf, side, 0); }

// ---- the filters: which targets count, and how much
struct SquadronTargets;
struct Filter { u32 table; Ref<SquadronTargets> owner; };
struct GuardFilter : Filter { u8 isLevelBomber, unknown09[3]; };
bool isOn(const Filter* filter) { return callVirtual<bool>(filter, 1); }
float scoreOf(const Filter* filter, const Unit* target) { return callVirtualFloat(filter, 2, {target}); }
struct Picker { Ref<SquadronTargets> owner; Ref<Filter> filter; Ref<Unit> best; float unknown0C; };
struct SquadronTargets {
    u32 table;
    Ref<Director> director;
    Ref<Squadron> squadron;
    Filter freeFilter, holdFilter;
    GuardFilter guardFilter;
    u8 hadRockets, unknown29[3];
    Picker picker;
    u8 endsWhenFree, endsWhenArrived, isTargetLost, unknown3F;               // ? the order ends as soon as the planes may break off / have reached it
};
AT(SquadronTargets, freeFilter, 0xC); AT(SquadronTargets, holdFilter, 0x14); AT(SquadronTargets, guardFilter, 0x1C); AT(SquadronTargets, hadRockets, 0x28); AT(SquadronTargets, picker, 0x2C); AT(SquadronTargets, endsWhenFree, 0x3C);

template<class Part>
bool findLinks(u32 address, native64::Check& check, std::vector<u32>& found) {
    if (!address || !check.pointer(address, sizeof(Part), "squadron target part")) return false;
    const auto* part = reinterpret_cast<const Part*>(std::uintptr_t(address));
    return OrderLinks::locate(part->owner.address, check, found);
}
const bool linkTwins = native64::registerTwin<SquadronLinksShell, SquadronLinks, native64::SquadronLinksMarshal, OrderLinks::owners>()
    && native64::registerThrough<SquadronLinksShell, SquadronLinks, native64::SquadronLinksMarshal, OrderLinks::owners, findLinks<Filter>>("filter")
    && native64::registerThrough<SquadronLinksShell, SquadronLinks, native64::SquadronLinksMarshal, OrderLinks::owners, findLinks<Picker>>("picker");

bool accepts(const void*, const Unit* target) { return target && !isSpared(target); }
struct GuardPlace { Vec3 place; u8 isSet; };
GuardPlace guardPlaceOf(const SquadronTargets* targets) { GuardPlace out; callVia<u32>(k3_0071E4C0, ::game::exe::fn::weaponDirector::currentPathPoint, linksOf(targets).director, {&out}); return out; }
float distance(const Vec3& a, const Vec3& b) {
    const Vec3 way{a.x - b.x, a.y - b.y, a.z - b.z};
    const float square = way.x * way.x + way.y * way.y + way.z * way.z;
    return square > 1e-10f ? std::sqrt(square) : 0.0f;
}
float distanceTo(const Filter* filter, const Unit* target) { return distance(positionOf(target), positionOf(linksOf(filter->owner.get()).squadron)); }
float distanceWithGuard(const Filter* filter, const Unit* target) {          // targets near the guarded place count as nearer
    const GuardPlace guard = guardPlaceOf(filter->owner.get());
    return distanceTo(filter, target) + 0.5f * distance(positionOf(target), guard.isSet ? guard.place : positionOf(linksOf(filter->owner.get()).squadron));
}
bool isNearGuardPlace(const Filter* filter, const Unit* target) {
    struct Tuning { u8 unknown000[0x594]; float guardRadius; };
    const GuardPlace guard = guardPlaceOf(filter->owner.get());
    if (!guard.isSet) return true;
    const Vec3& place = positionOf(target);
    const float x = place.x - guard.place.x, z = place.z - guard.place.z;
    const auto tuning = [] { return call<const Tuning*>(::game::exe::fn::settings::tuning, 0); };
    const Tuning* first = tuning();
    const Tuning* second = tuning();
    const game::WorkingPrecision kept;                                        // 9F7FB0: the distance is stored, the product of the radii is not
    const float square = float(kept(kept(double(x) * x) + kept(double(z) * z)));
    return square < kept(double(second->guardRadius) * first->guardRadius);
}
bool hasLevelBombers(const Squadron* squadron) { return isKind(reinterpret_cast<const VehicleClass*>(squadron->type.get()), kAnyLevelBomber); }
GuardFilter* constructGuardFilter(GuardFilter* filter, SquadronTargets* owner) {
    filter->table = ::game::exe::vtable::SquadronTargets;
    setRef(filter->owner, owner);
    filter->isLevelBomber = hasLevelBombers(linksOf(owner).squadron);
    return filter;
}

// ---- the choice
u8 isAllowed(const Picker* picker, const Unit* target) {
    if (isKind(target, kPlane)) return false;                                // the squadron counts, not its planes
    if (isKind(target, kShip) && isOutsideMap(positionOf(target)) && call<bool>(::game::exe::fn::border::leavesOnItsOwn, target, {0})) return false;
    if (isKind(target, kSquadron) && callVia<bool>(k3_007EE8B0, ::game::exe::fn::planeSquadron::outsideMapAndDetached, target)) return false;
    if (isSpared(target)) return false;
    if (isKind(target, kFort)) {                                             // guns of a base: the base is the target
        const Unit* base = baseOf(target);
        if (base && (isKind(base, kAirfield) || isKind(base, kCoastGun))) return false;
    }
    return picker->filter ? callVirtual<u8>(picker->filter.get(), 3, {target}) : 1;
}
void chooseTarget(Picker* picker, float) {
    constexpr float kMustBeBetter = 0.05f;
    picker->unknown0C = static_cast<float>(addressOf(picker) >> 4 & 0xFF) * 0.001f + 0.9f;                             // ? a little different for every squadron
    Unit* best = nullptr;
    float most = 0.0f;
    for (const SightingNode* node = enemiesSeenBy(linksOf(picker->owner.get()).squadron->side)->lists[kSeen].first.get(); node; node = node->next.get()) {
        Unit* target = node->sighting->unit.get();
        if (!target || !isAllowed(picker, target) || isSpared(target)) continue;
        const float score = scoreOf(picker->filter.get(), target);
        if (score > most) {
            most = score;
            best = target;
        }
    }
    if (!picker->best || most > scoreOf(picker->filter.get(), picker->best.get()) + kMustBeBetter) setRef(picker->best, best);
}
bool hasUnguidedLoad(const Squadron* squadron) {                             // ? bombs, torpedoes, depth charges or a pilot who is one
    return callVia<bool>(k3_007EDAC0, ::game::exe::fn::planeSquadron::leaderFlagC24, squadron) || call<bool>(::game::exe::fn::planes::hasBombs, squadron, {0}) || call<bool>(::game::exe::fn::planes::hasTorpedoes, squadron, {0}) || call<bool>(::game::exe::fn::unit::hasDepthChargeOrdnance, squadron, {0}) || call<bool>(::game::exe::fn::unit::hasDropKamikazeOrdnance, squadron, {0});
}
Filter* filterFor(SquadronTargets* targets) {
    const Director* director = linksOf(targets).director;
    const Squadron* squadron = linksOf(targets).squadron;
    if (isOnKamikazeRun(squadron)) return &targets->freeFilter;
    const u32 first = firstOrder(director);
    const bool isOnItsWay = first == ::game::exe::var::ai::moveOrder || first == ::game::exe::var::ai::patrol || first == ::game::exe::var::ai::followPath;
    if (!isOnItsWay || !hasUnguidedLoad(squadron) || !settingsOf(director).mayFire) return &targets->holdFilter;
    return settingsOf(director).mayMove ? &targets->freeFilter : &targets->guardFilter;
}
u32 attackOrderFor(const SquadronTargets* targets, const Unit* target, u32 movesFreely) { return call(::game::exe::fn::planes::chooseAttack, linksOf(targets).squadron, {target, movesFreely, 1}); }

const bool orderTwins = native64::registerTwin<SquadronOrderShell, SquadronOrders, native64::SquadronOrdersMarshal, OrderFlags::owners>();
SquadronOrders& ordersFor(const SquadronTargets* targets) {
    return OrderFlags::read(OrderFlags::key(targets));
}

// ---- when an order is over
void forgetOrders(SquadronTargets* targets, u32) {
    auto& orders = ordersFor(targets);
    orders.forget();
    orders.write(targets);
}
bool maySave(const Squadron* squadron) { return squadron->hasDropped && squadronsStay(); }                             // ? keeps its order without ordnance
void endOrders(SquadronTargets* targets) {
    auto& orders = ordersFor(targets);
    Director* director = linksOf(targets).director;
    const Squadron* squadron = linksOf(targets).squadron;
    if (!hasLevelBombers(squadron)) {
        const bool hasRockets = call<bool>(::game::exe::fn::planeSquadron::anyHasRockets, squadron, {0});
        if (orders.hadRockets && !hasRockets && !maySave(squadron)) orders.endsWhenFree = 1;
        orders.hadRockets = hasRockets;
        orders.write(targets);
    }
    if (orders.endsWhenFree && call<bool>(::game::exe::fn::planeSquadron::allTasksBreakOff, squadron)) endOrderNow(director);
    if (!orders.endsWhenArrived || !call<bool>(::game::exe::fn::planeSquadron::firstMemberDF4Entry, squadron)) return;
    Unit* target = unitOf(ordersOf(director).slots[0].target);
    if (target && isKind(target, kHeadquarters) && isAttack(orderNow(director)) && callVia<s32>(k3_0071BE60, ::game::exe::fn::planes::countOrders, director) == 1) addOrder(director, ::game::exe::var::ai::moveOrder, Target::of(target));  // its last order: stay there
    endOrderNow(director);
}
bool canStillAttack(const Squadron* squadron, u32 order, const Unit* target) {
    const u32 usesOther = callVia<u32>(k3_007B58D0, ::game::exe::fn::pilotControl::altLoadoutActive, squadron), isOnSurface = callVia<u32>(k3_00922DC0, ::game::exe::fn::entity::isSurfaceTargetThunk, target);
    return call<bool>(::game::exe::fn::unit::attackCommandApplies, squadron, {order, target, isOnSurface, usesOther});
}
void checkOrdnanceAttack(SquadronTargets* targets, u32 order, const Unit* target) {
    auto& orders = ordersFor(targets);
    const Squadron* squadron = linksOf(targets).squadron;
    const bool canDrop = callVia<bool>(k3_007ED790, ::game::exe::fn::planeSquadron::anyCanDropOrdnance, squadron, {0});
    if (!maySave(squadron) && !canDrop) {
        (hasLevelBombers(squadron) ? orders.endsWhenArrived : orders.endsWhenFree) = 1;
        return;
    }
    if (orders.endsWhenArrived) return;
    if (!target || !canStillAttack(squadron, order, target)) orders.endsWhenArrived = 1;
    else if (order == ::game::exe::var::ai::captureAttack && isKind(target, static_cast<UnitKind>(kAnyBase))) {
        if (call(::game::exe::fn::unitPickRows::getValue, reinterpret_cast<const u8*>(target) + 0x1E4, {squadron->side}) == 0) orders.endsWhenArrived = 1;                   // ? nothing left to hit
    }
}
void checkEscort(SquadronTargets* targets, const Unit* target) {
    auto& orders = ordersFor(targets);
    const Squadron* squadron = linksOf(targets).squadron;
    if (target && !target->removed && !target->dead && (!callVia<bool>(k3_00927C90, ::game::exe::fn::planes::hasPlayer, squadron, {0}) || squadron->side == target->side)) return;
    orders.endsWhenFree = 1;
}
bool isOrderedBack(const Unit* unit) { return callVirtual<u32>(unit, 93) == ::game::exe::var::ai::returnToMap; }
bool isLandingOver(const Unit* target) {                                     // ? the one it follows is called back to the map and wholly outside
    if (!target) return false;
    if (isKind(target, kSquadron)) {
        const auto* squadron = static_cast<const Squadron*>(target);
        if (!isOrderedBack(squadron)) return false;
        for (s32 i = 0; i < std::min(squadron->planeCount, 5); ++i) if (squadron->planes[i] && !isOutsideMap(positionOf(squadron->planes[i].get()))) return false;
        return true;
    }
    if (!isKind(target, kPlane) || !isOutsideMap(positionOf(target))) return false;
    const Unit* squadron = static_cast<const Plane*>(target)->squadron.get();
    return squadron && isOrderedBack(squadron);
}
void checkOrder(SquadronTargets* targets) {
    auto& orders = ordersFor(targets);
    constexpr float kGuardMargin = 1.25f, kNoLimit = 9999.0f;
    Director* director = linksOf(targets).director;
    const u32 order = orderNow(director);
    if (!order) return;
    const Unit* target = unitOf(orderedTarget(director));
    if (std::find(std::begin(kAttackOrders), std::end(kAttackOrders), order) != std::end(kAttackOrders)) {
        checkOrdnanceAttack(targets, order, target);
        return orders.write(targets);
    }
    if (order == ::game::exe::var::ship::moveCommand) {
        checkEscort(targets, target);
        return orders.write(targets);
    }
    if (isAttack(order) && (!target || !canStillAttack(linksOf(targets).squadron, order, target))) {
        orders.endsWhenArrived = 1;
        return orders.write(targets);
    }
    if (order == ::game::exe::var::ai::land && isLandingOver(target)) endOrder(director, order);
    const bool isOwnAttack = isAttack(order) && firstOrder(director) != order;    // the squadron found this target itself
    if (isOwnAttack && !callVia<bool>(k3_0080DC70, ::game::exe::fn::weaponDirector::allowsFireAndMove, director) && !call<bool>(::game::exe::fn::bot::withinGuardDistance, targets, {::weapons::LentTarget(ordersOf(director).override.target).get(), kGuardMargin})) {
        setOwnTargets(director, 2);
        callVia<u32>(k3_009F7810, ::game::exe::fn::autoTargetSelector::pickBestReconTarget, &targets->picker, {kNoLimit});
    }
    if (orders.isTargetLost) {
        orders.endsWhenArrived = 1;
        orders.write(targets);
    }
}

// ---- one look around
bool mayAttack(const SquadronTargets* targets, const Unit* target) {
    const Director* director = linksOf(targets).director;
    const Unit* leader = linksOf(targets).squadron->planes[0].get();
    if (!target || !callVia<bool>(k3_0071DF70, ::game::exe::fn::weaponDirector::acceptsNewTarget, director) || !leader || unitOf(ordersOf(director).slots[0].target) == target) return false;
    return isKind(leader, static_cast<UnitKind>(kAnyLevelBomber)) || callVirtual<s32>(director, 20) != 1 || isKind(target, kPlane) || isKind(target, kSquadron);                   // ?
}
void attackOwnTarget(SquadronTargets* targets, Unit* target) {
    Director* director = linksOf(targets).director;
    const u32 next = callVia<u32>(k3_009F6D60, ::game::exe::fn::squadronAutoTarget::chooseAttackCommand, targets, {target, u32{settingsOf(director).mayMove}}), first = firstOrder(director);
    if (usesOrdnance(first) && usesOrdnance(next)) return;
    if (first == ::game::exe::var::ai::patrol) {                                                  // ? so that it comes back here
        callVia<u32>(k3_0071D880, ::game::exe::fn::planes::clearOrders, director);
        addOrder(director, ::game::exe::var::ai::moveOrder, Target::at(positionOf(linksOf(targets).squadron)));
    }
    insertOrder(director, next, Target::of(target));
}
void lookAround(SquadronTargets* targets, float seconds) {
    Director* director = linksOf(targets).director;
    Picker& picker = targets->picker;
    picker.filter.address = callVia<u32>(k3_009F6C80, ::game::exe::fn::squadronAutoTarget::pickFilter, targets);
    picker.best.address = 0;
    call(::game::exe::fn::bot::revalidateCurrentCommand, targets);
    callVia<u32>(k3_009F7C90, ::game::exe::fn::squadronAutoTarget::ordnanceLatch, targets);
    const s32 active = ::weapons::director::progressOf(director).active;
    if (active == ::weapons::kOverride && !settingsOf(director).mayFire) return setOwnTargets(director, 2);
    if (active != ::weapons::kQueue) return;
    const Unit* leader = linksOf(targets).squadron->planes[0].get();
    if (!leader) return;
    const bool isFree = isLedByComputer(leader) && leader->unknown184 == 0;
    if (!isFree && !(settingsOf(director).firesAndMoves() && linksOf(targets).squadron->unknown370 == 2)) return;
    if (isOn(picker.filter.get())) callVia<u32>(k3_009F7810, ::game::exe::fn::autoTargetSelector::pickBestReconTarget, &picker, {seconds});
    if (mayAttack(targets, picker.best.get())) attackOwnTarget(targets, picker.best.get());
}

// ---- the same for ships and forts
bool looksForTargets(const void* bot) {
    struct Bot { u32 unknown00[3]; Ref<Director> director; };
    const Director* director = static_cast<const Bot*>(bot)->director.get();
    return settingsOf(director).mayMove && !(firstOrder(director) && isAttack(firstOrder(director)));                                   // not while it attacks on an order
}
bool canReachDepth(const Unit* self, const Unit* target) {                   // a submarine in the deep needs depth charges
    constexpr s32 kWeapon = 0x20, kDepthCharge = 8, kDepthChargeThrower = 9; // ?
    struct Weapon : Unit { u8 unknown30C[0xE8]; Ref<s32> type; };
    if (!target || !isKind(target, static_cast<UnitKind>(kSubmarine)) || call<bool>(::game::exe::fn::entity::isAtTorpedoDepth, target)) return true;
    for (const Unit* part = self->firstPart.get(); part; part = part->nextPart.get()) {
        if (!isKind(part, static_cast<UnitKind>(kWeapon))) continue;
        const s32 kind = static_cast<const Weapon*>(part)->type.get()[0x20];
        if (kind == kDepthCharge || kind == kDepthChargeThrower) return true;
    }
    return false;
}
struct Search { u8 unknown00[0x10]; float reach; Ref<Unit> self; Ref<Unit> best; float score; };   // reach: 2500 m of a torpedo boat, 3000 of a submarine or cruiser, 3500 of a destroyer or battleship
static_assert(offsetof(Search, self) == 0x14);
void searchList(Search* search, int list) {
    for (const SightingNode* node = enemiesSeenBy(search->self->side)->lists[list].first.get(); node; node = node->next.get())
        if (const Unit* target = node->sighting->unit.get(); target && !isSpared(target) && (list == kSeen || closesOnContact(search->self.get(), target))) call<u32>(::game::exe::fn::autoTarget::scoreCandidate, search, {target});
}
void searchEchoes(Search* search) {                                          // ours: nobody in sight, so the best of the echoes on its own radar
    const float reach = search->reach;
    search->reach = 1.0e6f;                                                  // the radar that holds it is the limit: the game's few kilometres end before most echoes begin
    searchList(search, kEchoes);
    search->reach = reach;
    if (search->best) radar_contacts::tell("goes for", search->self.get(), search->best.get());
}
void searchTargets(Search* search) {
    search->best.address = 0;
    search->score = 0.0f;
    searchList(search, kSeen);
    if (::radar_contact::isOn() && !search->best) searchEchoes(search);      // ours
}
s32 rankOf(const Vector<s32>* kinds, const Unit* unit) {                     // the first kind of the list counts most; 0 = none fits
    s32 rank = kinds->first ? static_cast<s32>(kinds->last.address - kinds->first.address) >> 2 : 0, found = 0;   // sar, not the division of size()                                     // 9F7B00: the checked iterator of the library walks the list
    const_cast<Vector<s32>*>(kinds)->walkChecked([&](s32& kind) {
        if (isKind(unit, static_cast<UnitKind>(kind))) return found = rank, true;
        --rank;
        return false;
    });
    return found;
}
bool isArmedKamikaze(const Unit* unit) { return isKind(unit, static_cast<UnitKind>(kKamikaze)) && static_cast<const Plane*>(unit)->unknownC24 != 0; }                         // ?

}  // namespace
void radar_contacts::tell(const char* what, const Unit* ship, const Unit* target) {
    static const bool logs = ultra::IniInt("realism", "detection_log", 0) != 0;
    const Vec3 &from = positionOf(ship), &at = positionOf(target);
    const float metres = std::hypot(at.x - from.x, at.z - from.z);
    constexpr float kFarthestContact = 12000.0f;                             // a target of an order may lie 50 km away: nothing to tell yet
    if (!logs || metres > kFarthestContact) return;
    static struct { std::mutex lock; std::set<std::tuple<std::string_view, u16, u16>> pairs; int mission = 0; } told;   // the gunnery may run in jobs
    const std::lock_guard guard(told.lock);
    if (const int mission = ::day_clock::missionNumber; mission != told.mission) { told.pairs.clear(); told.mission = mission; }
    if (told.pairs.size() >= 200 || !told.pairs.emplace(what, ship->id, target->id).second) return;
    ultra::Log("radar_contact: t %.1f s: side %d class %d (unit %d) %s class %d (unit %d) at %.0f m", gameTime(), ship->side, classOf(ship), ship->id, what, classOf(target), target->id, metres);
}
namespace {
x32::Rep rows[] = {
    {0x9F5610, "ai_targets", "looksForTargets", GAME_MEMBER(looksForTargets)},
    {0x9F59F0, "ai_targets", "canReachDepth", GAME_STDCALL(canReachDepth)},
    {0x9F5D30, "ai_targets", "searchTargets", GAME_MEMBER(searchTargets)},
    {0x9F6BE0, "ai_targets", "isArmedKamikaze", GAME_MEMBER(isArmedKamikaze)},
    {0x9F6C80, "ai_targets", "filterFor", GAME_MEMBER(filterFor)},
    {0x9F6D60, "ai_targets", "attackOrderFor", GAME_MEMBER(attackOrderFor)},
    {0x9F6DD0, "ai_targets", "forgetOrders", GAME_MEMBER(forgetOrders)},
    {0x9F7010, "ai_targets", "accepts", GAME_MEMBER(accepts)},
    {0x9F7150, "ai_targets", "distanceTo", GAME_MEMBER(distanceTo)},
    {0x9F7210, "ai_targets", "constructGuardFilter", GAME_MEMBER(constructGuardFilter)},
    {0x9F72A0, "ai_targets", "distanceWithGuard", GAME_MEMBER(distanceWithGuard)},
    {0x9F7480, "ai_targets", "isAllowed", GAME_MEMBER(isAllowed)},
    {0x9F7810, "ai_targets", "chooseTarget", GAME_MEMBER(chooseTarget)},
    {0x9F7B00, "ai_targets", "rankOf", GAME_STDCALL(rankOf)},
    {0x9F7C90, "ai_targets", "endOrders", GAME_MEMBER(endOrders)},
    {0x9F7F40, "ai_targets", "isNearGuardPlace", GAME_MEMBER(isNearGuardPlace)},
    {0x9F8160, "ai_targets", "checkOrder", GAME_MEMBER(checkOrder)},
    {0x9F8470, "ai_targets", "lookAround", GAME_MEMBER(lookAround)},
};
extern "C" const x32::Fn k3a_009F5610 = GAME_MEMBER(looksForTargets); extern "C" void k3_009F5610(x32::Cpu& c) { k3a_009F5610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F59F0 = GAME_STDCALL(canReachDepth); extern "C" void k3_009F59F0(x32::Cpu& c) { k3a_009F59F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F5D30 = GAME_MEMBER(searchTargets); extern "C" void k3_009F5D30(x32::Cpu& c) { k3a_009F5D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F6BE0 = GAME_MEMBER(isArmedKamikaze); extern "C" void k3_009F6BE0(x32::Cpu& c) { k3a_009F6BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F6C80 = GAME_MEMBER(filterFor); extern "C" void k3_009F6C80(x32::Cpu& c) { k3a_009F6C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F6D60 = GAME_MEMBER(attackOrderFor); extern "C" void k3_009F6D60(x32::Cpu& c) { k3a_009F6D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F7810 = GAME_MEMBER(chooseTarget); extern "C" void k3_009F7810(x32::Cpu& c) { k3a_009F7810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F7B00 = GAME_STDCALL(rankOf); extern "C" void k3_009F7B00(x32::Cpu& c) { k3a_009F7B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F7C90 = GAME_MEMBER(endOrders); extern "C" void k3_009F7C90(x32::Cpu& c) { k3a_009F7C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F6DD0 = GAME_MEMBER(forgetOrders); extern "C" void k3_009F6DD0(x32::Cpu& c) { k3a_009F6DD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
