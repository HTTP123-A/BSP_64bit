// gunnery_step.cpp - the step of a unit's gunnery (864FE0): every gun of the unit gets a target or is told to rest.
//   1. The records of the targets go on (the spotting of the artillery); those whose shooter or target is gone are deleted.
//   2. For each gun category that has guns: the list of its targets, the best last:
//        what the side has sighted, by the rank of its kind for this category, inside a rank by distance (the captain can switch this off);
//        the parts of the target that the unit's newest attack order names;
//        the parts of the target the captain or the player points at.
//   3. Each gun takes the last target in the list that it accepts (in its arc and range, a free line of fire).
// Ours: [aa] spread (weapons/aa/aa_rules.h) shares the planes among the AA guns, [ddshore] (dd_shore.h) lets dual-purpose guns that bombard the shore take
// the planes that attack first.
#include "own/shared/mission_end.h"
#include "gunnery_ai.h"
#include "gunnery_candidates.h"
#include "dd_shore.h"
#include "own/weapons/aa/aa_settings.h"
#include "own/weapons/clock.h"
#include "own/weapons/director/state/orders.h"

namespace ai_gunnery_step {
namespace {
const ::game::mission_end::Registered kTraceEnd("shore tally", nullptr, +[] { ddshore::tally().clear(); });
using namespace ::game;
using namespace ::game::ai;
namespace fn = ::game::exe::fn;

struct Settings { u8 unknown00[0x88]; float gunneryInterval; };              // s
AT(Settings, gunneryInterval, 0x88);
struct Sighting { u32 unknown00; Ref<Unit> unit; };
struct SightingNode { u32 unknown00; Ref<SightingNode> next; Ref<Sighting> sighting; };
struct SideKnowledge { u8 unknown000[0xDE8]; Ref<SightingNode> targets; };   // ? the sightings that guns may fire at
AT(SideKnowledge, targets, 0xDE8);
using Candidates = GunneryCandidates<Unit>;

// ---- what the step asks the unit and its target
float distanceBetween(const Vec3& a, const Vec3& b) {
    const Vec3 gap{a.x - b.x, a.y - b.y, a.z - b.z};
    return callFloatVia(k3_0042B2F0, fn::math::length, &gap);
}
bool canFireNow(const GunneryAi* self, s32 category) { return callVirtual<bool>(self->limits.get(), 1, {category}); }
Unit* orderedTarget(const GunneryAi* self) { return callVirtual<Unit*>(self->orders.get(), 1); }
bool sees(const GunneryAi* self, const Unit* target) { return callVia<bool>(k3_00864D90, fn::weapons::BSP_UnitGunneryVisibility_Test, self->visibility, {target}); }
bool isInReach(const GunneryAi* self, s32 category, const Unit* target, float& distance) {   // gunnery_rules.cpp
    return callVia<bool>(k3_00863990, fn::weapons::BSP_UnitGunneryAi_ScoreCandidate, self, {category, target, &distance});
}
bool isSpared(const Unit* target) { return callVia<bool>(k3_00862440, fn::weapons::BSP_Entity_UnitAiSuppressesGunnery, target); }   // a protected base
Unit* attackTarget(const Unit* unit) {                                       // of the newest attack order, if the unit takes orders at all
    const auto wholeUnit = [unit] { return callVirtual<const Unit*>(unit, 80); };   // a part answers the unit it belongs to
    const auto director = [](const Unit* of) { return callVirtual<const void*>(of, 69); };
    if (!wholeUnit() || !director(wholeUnit())) return nullptr;
    return reinterpret_cast<Unit*>(::weapons::director::newestAttackTarget(director(wholeUnit())).found().get());
}

// ---- 1. the records of the targets
void stepRecords(GunneryAi* self) {
    using Records = Tree<TargetEntry>;
    Records& records = self->records;
    for (auto* node = records.first(); node != records.endNode();) {
        TargetRecord* const record = node->value.record.get();
        if (record->target && record->shooter) {
            callVia<u32>(k3_00862CD0, fn::weapons::BSP_GunneryTargetRecord_Update, record);
            node = Records::next(node);
            continue;
        }
        callVirtual(record, 0, {1});
        auto* const gone = node;
        node = Records::next(node);
        TreePlace<TargetEntry> behind;                                       // where the exe's erase answers, not needed
        callVia<u32>(k3_00863BF0, fn::other::STL_Tree_Erase_00863bf0, &records, {&behind, &records, gone});
    }
}

// ---- 2. the list of targets of one category
void addSighted(const GunneryAi* self, const Unit* unit, s32 category, Candidates& candidates) {
    const SideKnowledge* const known = callVia<const SideKnowledge*>(k3_008053C0, fn::entity::knowledgeOf, unit->side);
    for (const SightingNode* node = known->targets.get(); node; node = node->next.get()) {
        Unit* const target = node->sighting->unit.get();
        float distance;
        if (isInReach(self, category, target, distance) && !isSpared(target) && sees(self, target))
            candidates.addRanked(target, distance, [category](const Unit* one) { return rankOf(category, one); });
    }
}
s32 addParts(GunneryAi* self, const Unit* unit, const Unit* target, Candidates& candidates) {   // all that is seen of an ordered target. Answers how many
    const Vec3 from = positionOf(unit);
    callVia<u32>(k3_0063BCD0, fn::AI::fn_63BCD0, &self->parts);              // clear
    callVirtual(target, 63, {&self->parts});
    s32 seen = 0;
    self->parts.walkChecked([&](Ref<Unit> part) {
        if (!sees(self, part.get())) return;
        ++seen;
        candidates.add(part.get(), distanceBetween(from, positionOf(part.get())));
    });
    return seen;
}
struct Orders {
    Unit* attacked = nullptr;                                                // by the newest attack order
    Unit* ordered = nullptr;                                                 // pointed at
    bool isInReach = false;                                                  // the ordered one, and how many of its parts are seen
    s32 partsSeen = 0;
    s32 sighted = 0;                                                         // the first places of the list: found by the gunnery itself
};
Orders findTargets(GunneryAi* self, const Unit* unit, s32 category, Candidates& candidates) {
    Orders orders;
    const bool looksItself = self->categoryIsOn[category] && self->firesAt[category] != 0 && !self->firesAtOrderedOnly && category != kTorpedoTubes;
    if (looksItself) addSighted(self, unit, category, candidates);
    orders.sighted = candidates.count();
    orders.ordered = orderedTarget(self);
    orders.attacked = attackTarget(unit);
    float distance;
    if (orders.attacked && orders.attacked != orders.ordered && isInReach(self, category, orders.attacked, distance)) addParts(self, unit, orders.attacked, candidates);
    if (orders.ordered) orders.isInReach = isInReach(self, category, orders.ordered, distance);
    if (orders.isInReach) orders.partsSeen = addParts(self, unit, orders.ordered, candidates);
    return orders;
}

// ---- 3. a target for each gun
struct Category {                                                            // one category of the unit, with the list of its targets
    GunneryAi* self;
    const ArmedUnit* unit;
    s32 number;
    Candidates& candidates;
    Orders orders;
    s32 attackers = 0;                                                       // ours: so many planes at the end of the list come before all others
    bool isTraced = false;                                                   // ours: [ddshore] trace, ordered to the shore
    const GunNode* guns() const { return unit->guns[number].first.get(); }
};
bool isOnLand(const Unit* target) { return target && ::ddshore::isOnLand([target](s32 kind) { return isKind(target, static_cast<UnitKind>(kind)); }); }
void traceShot(const Category& c, const Unit* target) {                      // ours: what a gun ordered to the shore has taken
    if (isOnLand(target)) ::ddshore::count(target, ::ddshore::kOrdered);
    else if (isKind(target, kPlane)) ::ddshore::count(c.orders.ordered, ::ddshore::kPlaneFirst);
}
bool accepts(const Gun* gun, const Unit* target) { return callVia<bool>(k3_00729BC0, fn::weapons::BSP_Gun_BotSlotAcceptsTarget, gun, {target}); }
void rest(const Gun* gun) { callVia<u32>(k3_00728000, fn::gun::forgetTarget, gun); }
void fireAt(const Category& c, const Gun* gun, const Unit* target) {
    callVia<u32>(k3_00727F10, fn::weapons::BSP_Gun_SetBotFireTarget, gun, {target, target == c.orders.ordered});
    if (c.isTraced) traceShot(c, target);
    const s32 kind = gun->type->category;
    const bool isSpotted = kind == kLightArtillery || kind == kMediumArtillery || kind == kHeavyArtillery || kind == kDualPurposeGuns;
    if (isSpotted) callVia<u32>(k3_00864CA0, fn::weapons::BSP_UnitGunneryAi_AddGunToTargetRecord, c.self, {target, gun});
}
bool isPlaneTooNear(const Gun* gun, const GunneryCandidate<Unit>& candidate) {   // for a launcher whose missile needs some way
    return callVia<bool>(k3_005459E0, fn::weapons::BSP_Gun_IsTorpedoClassLauncher, gun) && isKind(candidate.target, kPlane) &&
           callFloatVia(k3_00729B90, fn::weapons::BSP_Gun_MinimumAirEngagementRange, gun) > candidate.distance;
}
void aimGuns(const Category& c) {
    const bool leavesOrdered = c.number == kTorpedoTubes && !c.self->tubesTakeOrdered;
    for (const GunNode* node = c.guns(); node; node = node->next.get()) {
        const Gun* const gun = node->gun.get();
        const auto takes = [&](const GunneryCandidate<Unit>& candidate) {
            return !isPlaneTooNear(gun, candidate) && accepts(gun, candidate.target) && !(leavesOrdered && candidate.target == c.orders.ordered);
        };
        s32 place = c.candidates.count() - 1;
        while (place >= 0 && !takes(c.candidates[place])) --place;
        if (place < 0) rest(gun);
        else fireAt(c, gun, c.candidates[place].target);
    }
}

// ---- ours: the planes that attack before the shore ([ddshore], dual-purpose guns only)
void putAttackersFirst(Category& c) {
    if (!::ddshore::settings().enabled || c.orders.sighted == 0 || !(isOnLand(c.orders.ordered) || isOnLand(c.orders.attacked))) return;
    const auto secondsToArrive = ::aafire::hooks().threatSeconds;
    c.attackers = c.candidates.putFirst(c.orders.sighted, [&](const Unit* target) {
        return ::ddshore::planeAttacks(::ddshore::settings(), isKind(target, kPlane), secondsToArrive ? secondsToArrive(c.unit, target) : 0.0f);
    });
}
void traceOrder(Category& c) {
    if (!::ddshore::settings().trace) return;
    c.isTraced = isOnLand(c.orders.ordered);
    if (c.isTraced && !c.orders.isInReach) ::ddshore::count(c.orders.ordered, ::ddshore::kTooFar);
    else if (c.isTraced && c.orders.partsSeen == 0) ::ddshore::count(c.orders.ordered, ::ddshore::kHidden);
    ::ddshore::report(::weapons::gameTime());
}

// ---- ours: the AA guns spread over the planes ([aa] spread). A target takes at most `cap` guns of the category (heavy guns: as 1 to 4 directors); a CIWS
// takes the most dangerous one without a cap; a gun whose every target is full takes the best it accepts
void sortByDanger(Category& c) {
    const auto secondsToArrive = ::aafire::hooks().threatSeconds;
    if (!secondsToArrive) return;
    c.candidates.reorderFront(c.orders.sighted, [&c](const Unit* one) { return rankOf(c.number, one); }, [&](const Unit* one) { return secondsToArrive(c.unit, one); });
}
void spreadGuns(const Category& c) {
    s32 guns = 0;
    for (const GunNode* node = c.guns(); node; node = node->next.get()) ++guns;
    const s32 count = c.candidates.count();
    const auto best = [&](s32 i) { return c.candidates[count - 1 - i].target; };
    std::vector<int> engaged(static_cast<size_t>(count), 0);                 // guns on each target, the best target first
    const int cap = ::aafire::capPerTarget(c.number != kMachineGuns, guns, count, ::aafire::settings());
    for (const GunNode* node = c.guns(); node; node = node->next.get()) {
        const Gun* const gun = node->gun.get();
        const auto takes = [&](int i) { return accepts(gun, best(i)); };
        const int chosen = ::ddshore::pickTarget(count, c.attackers, takes, engaged.data(), cap, ::aafire::isCiwsAt(gun));
        if (chosen < 0) { rest(gun); continue; }
        ++engaged[static_cast<size_t>(chosen)];
        fireAt(c, gun, best(chosen));
    }
}

void stepCategory(GunneryAi* self, const ArmedUnit* unit, s32 number, Candidates& candidates) {
    if (unit->guns[number].count == 0) return;
    candidates.clear();
    Category c{self, unit, number, candidates, {}};
    if (canFireNow(self, number)) c.orders = findTargets(self, unit, number, candidates);
    const bool isSpread = (number == kMachineGuns || number == kFlakGuns || number == kDualPurposeGuns) && ::aafire::settings().spread;
    if (isSpread) sortByDanger(c);
    if (number == kDualPurposeGuns) {
        putAttackersFirst(c);
        traceOrder(c);
    }
    if (isSpread) spreadGuns(c);
    else aimGuns(c);
}

// 864FE0
void step(GunneryAi* self, float seconds) {
    const ArmedUnit* const unit = self->unit.get();
    if (!self->isOn || !unit || unit->dead) { self->isOn = 0; return; }
    self->sinceStep += seconds;
    if (callVia<const Settings*>(k3_00432650, fn::score::settings, 0)->gunneryInterval > self->sinceStep) return;
    if (!unit->isInMovie()) self->firesAtOrderedOnly = 0;
    callVia<u32>(k3_00862C30, fn::weapons::BSP_UnitGunneryVisibility_Age, self->visibility, {self->sinceStep});
    self->sinceStep = 0.0f;
    if (self->directorBridge) callVia<u32>(k3_008624C0, fn::weapons::BSP_UnitGunneryDirectorBridge_Apply, self->directorBridge, {0});
    stepRecords(self);
    Candidates candidates;
    for (s32 category = 0; category < kGunCategories; ++category) stepCategory(self, unit, category, candidates);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::UnitGunneryAi_Tick), "ai_gunnery_step", "step", GAME_MEMBER(step)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace ai_gunnery_step
