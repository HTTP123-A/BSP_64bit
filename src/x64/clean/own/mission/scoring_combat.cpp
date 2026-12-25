// scoring_combat.cpp - what a hit, a lost unit and a broken part bring to the scores, badges and achievements of a player.
#include "../shared/owners.h"
#include "own/ships/role_state.h"   // the last hit of a unit lives in the owner of the role owner layer
#include "scoring.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace mission {
namespace {
enum Weapon : s32 { kWeapon9 = 9, kWeapon10 = 10 };
enum Relation : s32 { kOwn, kEnemy, kNeutral };
Relation relation(s32 side, s32 other) { return game::callRegisters<Relation>(exe::fn::entity::areHostile, side, other); }
bool isPlayer(u32 player) { return player < kPlayerCount; }
float now() { return game::global<float>(exe::var::gameTime); }
s32 sideOf(u32 player) { return (*owners::game<Ref<Game>>().get()).players[player]->side; }
// the thing that hit, as a shot; none for a unit that rams
Shot* shotOf(const Hit* hit) { return callVirtual<Shot*>(hit->source.get(), 66); }
Unit* lastAttackerOf(const Unit* victim) { Ref<Unit> attacker; attacker.address = units::attackerOf(victim); return attacker.get(); }   // the owner keeps him (DESIGN H1 12 B3)
void freshPlace(Unit* unit) { if (!unit->isPlaceFresh) call(exe::fn::entity::refreshWorld, unit); }
float distance(Unit* a, Unit* b) {
    freshPlace(a);
    freshPlace(b);
    const double x = b->place.x - a->place.x, y = b->place.y - a->place.y, z = b->place.z - a->place.z;
    return static_cast<float>(std::sqrt(static_cast<float>(x * x + y * y + z * z)));
}
s32& countOf(Counts3& map, s32 first, s32 second, s32 third) { return valueOf(valueOf(valueOf(map, first), second), third); }

struct StoryOrder {
    static s32 key(const HitStory& story) { return static_cast<s32>(story.units); }      // the exe compares signed (915642 jge)
    static s32 key(u32 units) { return static_cast<s32>(units); }
    template <class A, class B> bool operator()(const A& a, const B& b) const { return key(a) < key(b); }
};
HitStory* find(Tree<HitStory>& stories, u32 units) {
    auto* node = stories.find(units, StoryOrder());
    return node == stories.endNode() ? nullptr : &node->value;
}
HitStory& storyOf(Tree<HitStory>& stories, u32 units) {
    return stories.findOrInsert(units, StoryOrder(), [units] {             // map[units] (915610): lower_bound, then insert with that hint
        HitStory story{};
        story.units = units;
        return story;
    })->value;
}
// a counter among the awards; the award itself comes when the counter reaches its limit
void countForAward(Scoring& scoring, u32 player, const char* counter, const char* award) {
    const s32 count = ++valueOf(scoring.records[player].awards, counter);
    if (count == limitOf(award)) scoring.grant(player, OwnedString(award), 1);
}
}  // namespace

// ---- a unit is lost
static void countLoss(Scoring& scoring, Unit* victim) {
    if (victim->side != 0 && victim->side != 1) return;
    for (s32 i = 0; i < kPlayerCount; ++i) {
        if (call<s32>(exe::fn::mission::lossSlot, victim) != i && victim->side == sideOf(i)) continue;                        // a loss of the own side counts for its player only
        ScoreRecord& record = scoring.records[i];
        ++valueOf(victim->side == 0 ? record.alliedLosses : record.japaneseLosses, victim->className());
    }
}
void Scoring::recordKill(Unit* victim) {
    if ((*owners::game<Ref<Game>>().get()).sessionMode == kClient) return;
    if (ignoresOwnLosses && victim->side == sideOf((*owners::game<Ref<Game>>().get()).localPlayer)) return;
    struct UnitOrder {
        static u32 key(const Ref<Unit>& unit) { return unit.address; }
        static u32 key(u32 unit) { return unit; }
        bool operator()(const Ref<Unit>& a, u32 b) const { return a.address < b; }
        bool operator()(u32 a, const Ref<Unit>& b) const { return a < b.address; }
    };
    if (countedUnits.find(addressOf(victim->whole()), UnitOrder()) != countedUnits.endNode()) return;
    if (victim->isA(kPart) && victim->whole() != victim) return;
    (*owners::view<Ref<Hud>>().get()).scores->isFresh = 0;
    countLoss(*this, victim);

    const units::LastHit& last = units::roleOf(victim).lastHit;
    if (!isPlayer(last.player)) return;
    ScoreRecord& record = records[last.player];
    ++countOf(last.player == last.owner ? record.playerKills : record.partyKills, relation(last.attackerSide, victim->side), last.attackerCategory, victim->category());
    Unit* attacker = lastAttackerOf(victim);
    if (!attacker) return;
    if (isPlayer(last.owner)) {
        if (attacker->isA(kShip)) ++valueOf(records[last.owner].units1A4, victim->number);
        if (attacker->isA(kKind0F)) ++valueOf(records[last.owner].units198, victim->number);
    }
    if (attacker->isA(kKind07) && last.weapon == kWeapon10 && last.attackerSide != victim->side) countForAward(*this, last.player, "Counter_RUA_DU", "RUA_DU");
    const float away = distance(attacker, victim);
    if (isPlayer(last.owner) && attacker->isA(kPlane) && victim->isA(kShip) && away > static_cast<float>(limitOf("RUA_BU")) && relation(last.attackerSide, victim->side) == kEnemy)
        grant(last.player, OwnedString("RUA_BU"), static_cast<s32>(away));

    HitStory& story = storyOf(record.hitStories, HitStory::key(victim->number, last.attackerNumber));
    story.killer = static_cast<s32>(last.player);
    story.deadlyWeapon = last.weapon;
    story.isKillCredited = last.credit != 0;
    const bool canLimp = attacker->isA(kPlane) || attacker->isA(kKind07) || attacker->isA(kKind0A) || attacker->isA(kKind09);
    if (canLimp && victim->side != attacker->side && attacker->lastPlayer != 0 && game::callFloat(exe::fn::entity::health, attacker) * 100.0 <= limitOf("GA_WY")) grant(last.player, OwnedString("GA_WY"), 1);
}

// ---- a unit is hit
namespace {
const char* badgeOf(s32 weapon) {
    switch (weapon) {
    case 3: return "BW_AAM";
    case 5: case 6: case 7: return "BW_AM";
    case 10: return "BW_TM";
    case 11: return "BW_DCM";
    case 18: return "BW_RM";
    }
    return nullptr;
}
// several units hit by the same plane within a short time
void checkSeries(Scoring& scoring, Unit* victim, u32 player, s32 weapon) {
    const Unit* attacker = lastAttackerOf(victim);
    const OwnedString award("RUA_LBU");
    if (weapon != kWeapon9 || !(victim->isA(kShip) || victim->isA(kPart)) || !attacker || !attacker->isA(kKind10) || scoring.hasAward(player, award)) return;
    const s32 longest = limitOf("RUA_LBU", 1);
    for (const HitStory& story : scoring.records[player].hitStories)
        if (story.attacker() == units::roleOf(victim).lastHit.attackerNumber && story.victim() != victim->number && static_cast<double>(now()) - story.lastHit < longest) scoring.grant(player, award, 1);
}
// what counts once for each shot
void countShot(Scoring& scoring, Unit* victim, Unit* source, const Shot& shot, u32 player) {
    ScoreRecord& record = scoring.records[player];
    if (victim->isA(kShip) && source->isA(kKind17) && relation(source->side, victim->side) != kOwn && source->lastPlayer == player) {
        const OwnedString award("RUA_KU");
        if (game::callVirtualFloat(source, 129) >= static_cast<float>(limitOf("RUA_KU")) && !has(record.awards, award)) scoring.grant(player, award, 1);
    }
    (*owners::view<Ref<Hud>>().get()).scores->isFresh = 0;
    const s32 weapon = shot.kind->weapon;
    if (relation(sideOf(player), victim->side) == kEnemy && units::roleOf(victim).lastHit.owner == player) {
        if (const char* badge = badgeOf(weapon)) ++valueOf(record.weaponHits, badge);
        checkSeries(scoring, victim, player, weapon);
    }
    const u32 attacker = shot.shooter ? shot.shooter->number : units::roleOf(victim).lastHit.attackerNumber;
    if (attacker == 0 || !victim->isA(kShip) || weapon != kWeapon10) return;
    if (HitStory* story = find(record.hitStories, HitStory::key(victim->number, attacker))) ++story->torpedoHits;
}
void tellStory(ScoreRecord& record, Unit* victim, u32 attacker, u32 player, s32 damage) {
    constexpr float kNoHealth = 100000;
    const units::LastHit& last = units::roleOf(victim).lastHit;
    const u32 key = HitStory::key(victim->number, attacker);
    if (HitStory* known = find(record.hitStories, key)) {
        known->damage = static_cast<float>(damage) + known->damage;
        known->seconds = static_cast<float>(static_cast<double>(now()) - known->lastHit + known->seconds);
        known->lastHit = now();
        return;
    }
    HitStory& story = storyOf(record.hitStories, key);
    story.health = victim->isA(kScoredUnit) ? victim->unitClass->health : kNoHealth;
    story.victimCategory = victim->category();
    story.attackerCategory = lastAttackerOf(victim)->category();
    story.damage = static_cast<float>(damage);
    story.player = static_cast<s32>(player);
    story.lastHit = now();
    story.torpedoHits = last.weapon == kWeapon10;
    story.isNoEnemy = victim->unknown188 == player || victim->player == player || relation(last.attackerSide, victim->side) != kEnemy;
}
}  // namespace
void Scoring::recordHit(Unit* victim, const Hit* hit) {
    if ((*owners::game<Ref<Game>>().get()).sessionMode == kClient || !victim->isSeen() || !hit->source) return;
    Unit* source = hit->source.get();
    Shot* shot = shotOf(hit);
    if (!shot) {                                                          // a ship runs into another one
        if (!source->isA(kShip) || !call<bool>(exe::fn::plane::isKamikaze, source) || !isPlayer(source->player)) return;
        s32& damage = countOf(records[source->player].playerDamages, source->category(), relation(source->side, victim->side), victim->category());
        damage = static_cast<s32>(static_cast<float>(damage) + hit->damage);
        return;
    }
    if (victim->isA(kPart)) victim = victim->whole();
    Unit* shooter = shot->shooter.get();
    const u32 player = shooter && isPlayer(shooter->player) ? shooter->player : shot->player;
    if (!shot->isCounted) {
        if (isPlayer(player)) countShot(*this, victim, source, *shot, player);
        shot->isCounted = 1;
    }
    const s32 damage = static_cast<s32>(static_cast<double>(hit->damage2) + hit->damage + hit->damage3 + hit->extraDamage);
    if (damage <= 0 || !isPlayer(player)) return;
    ScoreRecord& record = records[player];
    const bool isOwn = shooter && shooter->commander == player && units::roleOf(victim).lastHit.owner == player;
    countOf(isOwn ? record.playerDamages : record.partyDamages, shot->category, relation(shot->side, victim->side), victim->category()) += damage;
    if (victim->isA(kShip) && source->isA(kShip)) ++record.shipDuels;
    if (lastAttackerOf(victim)) tellStory(record, victim, shooter ? shooter->number : units::roleOf(victim).lastHit.attackerNumber, player, damage);
}

// ---- a part of a ship breaks
void Scoring::recordFailure(Unit* victim, const Hit* hit, s32 component) {
    constexpr s32 kPart8 = 8;                                             // ? the rudder
    if ((*owners::game<Ref<Game>>().get()).sessionMode == kClient || !hit->source) return;
    Shot* shot = shotOf(hit);
    if (shot && !shot->isFailureCounted && isPlayer(shot->player)) {        // memreview: a kamikaze boat has no shot (as in recordHit): the exe read address 21h
        const Unit* shooter = shot->shooter.get();
        if (shooter) {
            const u32 gunner = (&shooter->commander)[call<s32>(exe::fn::mission::weaponSlot, shot->kind.get())];
            if (shot->player == gunner && victim->side != sideOf(gunner)) ++records[gunner].counter190;
        }
        if (victim->side != hit->source->side && victim->isA(kShip) && shooter && shooter->isA(kKind12) && component == kPart8) countForAward(*this, shot->player, "Counter_RUA_DBU", "RUA_DBU");
        shot->isFailureCounted = 1;
    }
    if (!victim->isA(kShip) || !isPlayer(victim->player)) return;
    const double lasting = static_cast<double>(victim->flood) * victim->floodFactor + static_cast<double>(victim->fire) * victim->fireFactor;
    if (!(lasting > victim->health)) return;                              // the ship would sink without repairs
    Vector<u16>& saved = records[victim->player].units13C;
    if (std::find(saved.begin(), saved.end(), victim->number) == saved.end()) saved.append(victim->number);
}

namespace {
x32::Rep rows[] = {
    {0x91BDA0, "mission_scoring_combat", "Scoring::recordKill", GAME_METHOD(&Scoring::recordKill)},
    {0x915F20, "mission_scoring_combat", "Scoring::recordHit", GAME_METHOD(&Scoring::recordHit)},
    {0x913D80, "mission_scoring_combat", "Scoring::recordFailure", GAME_METHOD(&Scoring::recordFailure)},
};
extern "C" const x32::Fn k3a_00913D80 = GAME_METHOD(&Scoring::recordFailure); extern "C" void k3_00913D80(x32::Cpu& c) { k3a_00913D80(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
