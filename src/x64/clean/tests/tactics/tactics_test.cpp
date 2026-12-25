// tactics_test.cpp - offline test of the fleet tactics rules (own/ai/tactics.h). No game, no install.
//   tactics_test [plant]      exit 0 = every check holds; a plant breaks one rule in tactics.h on purpose and must exit 1
//   T1 a scripted engagement: a battleship group ordered onto an island base; an enemy cruiser comes into range and shoots at the battleship:
//      the group turns onto the cruiser, not the base and not the nearer harmless transport                         plant: nearest
//   T2 the one that shoots at us outweighs a stronger one that does not                                               plant: noaim
//   T3 a chosen threat is kept hold_s (no flip-flop to a slightly bigger one), a much bigger one later wins            plant: flipflop
//   T4 back to the scripted target: the threat sunk / the threat quiet for release_s
//   T5 a new order of the script is heard first (grace) and becomes the plan
//   T6 stand-off then close: approach -> hold outside the shore guns -> bombard from own long range -> close; every wait bounded;
//      a small run-in simulation keeps the leader outside the defences' reach until the hold ends; undefended = the game's way   plant: nohold
//   T7 merge / split round trip: every unit kept, the carrier leads, classes on their rings, places valid, the slowest sets the
//      speed, a split gives the groups back (a dead leader passes the lead), merged fleets merge again
//                                                                   plants: lost, onering, dropgroup, onegroup, fastest
//   T8 an order to any ship of a fleet goes to its leader (the fleet follows as one)                                plant: noprop
//   T10 a group that only moves turns onto a threat, goes back when it is gone; it is not drawn back by one astern     plants: onlyattack, drawnback, overreach
//   T11 a coast gun on the way is only fired at; a transport / a ship told to stand fires and sails on                 plant: duelfort
//   T12 every absence is bounded, on a duty shortly, and then the plan runs a while                                    plants: forever, noduty
//   T13 the weaker, outranged group waits outside the enemy's reach, the clock starts at the line; bounded, once per enemy; help or
//       bombers end it; the stronger one closes in; no wait on a duty                       plants: insidereach, waitforever, earlyclock
//   T14 bombers near (not fighters) make the formation close up, never too near; it opens after a clear while plants: fighters, airflick, tooclose
//   T15 a hurt ship leaves away from the threat and comes back; a healthy one, the last fit one stay
//                                                                                 plants: healthygoes, lastgoes, goneforever, towards
//   T16 a column whose guns reach the enemy keeps its course and spreads its fire                          plants: breakline, allonone
//   T17 a submarine: two destroyers, never a heavy ship, never the last of a screen, back in time          plants: heavyhunts, emptyscreen, longhunt
//   T18 a ring of single ships is one company: a few react to a threat, not all                            plant: alljoin
//   T19 a retreat only when the ship gets away, the line stands and no move order runs; it goes on firing       plants: noescape, linebreaks, breaksoff, ceasefire
//   T20 a hunt lasts at least a minute, also when the submarine goes out of sight; then the ship goes back to its place      plants: quickhunt, strays
//   T21 the gun ring: a row without a least range leaves the game's -1000 m (right through) alone      plants: ringzero
//   T9 auto merge: same side, near, same order target, never the player's group
#define _CRT_SECURE_NO_WARNINGS
#define TACTICS_PLANTS
#include "../../own/ai/tactics.h"
#include "../../own/ai/tactics_range.h"
#include <cstdlib>
#include <cstring>
#include <string>

static const char* g_plant = "";
namespace tactics { bool planted(const char* name) { return std::strcmp(g_plant, name) == 0; } }
#include "../test_fail.h"
using namespace tactics;

static Contact ship(u32 id, int side, Kind k, float x, float z, float reach, u32 aims = 0, float health = 1.0f) {
    Contact c; c.id = id; c.side = side; c.kind = k; c.x = x; c.z = z; c.reach = reach; c.aimsAt = aims; c.health = health; return c;
}
static Group ourGroup() {                                                    // BB leads two DD, at the origin
    Group g;
    g.members = {ship(1, 0, kBattleship, 0, 0, 20000), ship(2, 0, kDestroyer, 400, -300, 9000), ship(3, 0, kDestroyer, -400, -300, 9000)};
    g.longRange = 20000;
    return g;
}

static void scriptedEngagement() {
    const Settings s;
    Group g = ourGroup();
    // the island base 15 km north (its guns 8 km: out of reach of us), a harmless transport 6 km east, an enemy CA 14 km north-east shooting at the BB
    std::vector<Contact> enemies = {ship(100, 1, kBase, 0, 15000, 8000), ship(101, 1, kTransport, 6000, 0, 0), ship(102, 1, kHeavyCruiser, 9000, 10000, 16000, 1)};
    Pick p;
    Decision d = decide(p, g, enemies, 100, true, 0.0f, s);                  // the script's NavigatorAttackMove(BB, base)
    if (d.action != kKeep) fail("T1 a switch inside the grace of a new order");
    d = decide(p, g, enemies, 100, true, 5.0f, s);
    if (d.action != kSwitch || d.target != 102) fail("T1 the group does not turn onto the cruiser that shoots at it", "target " + std::to_string(d.target) + " " + d.why);
    // the next decisions run with our order on the cruiser: kept
    d = decide(p, g, enemies, 102, true, 7.0f, s);
    if (d.action != kKeep) fail("T1 our own order on the cruiser read as a new scripted order");
    if (p.scripted != 100) fail("T1 the scripted target was forgotten");
}
static void aimsAtUs() {
    const Settings s;
    Group g = ourGroup();
    // a CA (not aiming) and a CL (aiming at our DD 2), both half deep inside their reach
    std::vector<Contact> enemies = {ship(100, 1, kBase, 0, 30000, 8000), ship(110, 1, kHeavyCruiser, 7000, 0, 14000), ship(111, 1, kLightCruiser, -6000, 0, 12000, 2)};
    Pick p;
    decide(p, g, enemies, 100, true, 0.0f, s);
    const Decision d = decide(p, g, enemies, 100, true, 10.0f, s);
    if (d.action != kSwitch || d.target != 111) fail("T2 the cruiser that shoots at us is not chosen", "target " + std::to_string(d.target));
}
static void hysteresis() {
    const Settings s;
    Group g = ourGroup();
    std::vector<Contact> enemies = {ship(100, 1, kBase, 0, 30000, 8000), ship(120, 1, kDestroyer, 5000, 5000, 9000, 1)};
    Pick p;
    decide(p, g, enemies, 100, true, 0.0f, s);
    Decision d = decide(p, g, enemies, 100, true, 5.0f, s);
    if (d.action != kSwitch || d.target != 120) { fail("T3 setup: no switch to the destroyer"); return; }
    enemies.push_back(ship(121, 1, kDestroyer, 4800, 4800, 9000, 1));       // a little nearer, a little more threat
    d = decide(p, g, enemies, 120, true, 8.0f, s);
    if (d.action != kKeep) fail("T3 flip-flop to a slightly bigger threat inside hold_s");
    enemies.push_back(ship(122, 1, kBattleship, 8000, 8000, 22000, 1));      // much bigger, after hold_s
    d = decide(p, g, enemies, 120, true, 5.0f + s.holdSeconds + 1.0f, s);
    if (d.action != kSwitch || d.target != 122) fail("T3 a much bigger threat after hold_s is not taken", "target " + std::to_string(d.target));
}
static void release() {
    const Settings s;
    Group g = ourGroup();
    std::vector<Contact> enemies = {ship(100, 1, kBase, 0, 15000, 8000), ship(130, 1, kHeavyCruiser, 9000, 9000, 16000, 1)};
    Pick p;
    decide(p, g, enemies, 100, true, 0.0f, s);
    decide(p, g, enemies, 100, true, 5.0f, s);
    if (p.chosen != 130) { fail("T4 setup: no switch"); return; }
    enemies[1].health = 0.0f;                                                // sunk
    Decision d = decide(p, g, enemies, 130, true, 9.0f, s);
    if (d.action != kRestore || d.target != 100) fail("T4 the scripted target is not given back after the threat sank");
    // again, now the threat runs away (out of its reach and of ours) and stays quiet
    enemies[1].health = 1.0f; enemies[1].x = 9000; enemies[1].z = 9000;
    d = decide(p, g, enemies, 100, true, 20.0f, s);
    if (d.action != kSwitch) { fail("T4 setup 2: no switch"); return; }
    enemies[1].x = 40000; enemies[1].z = 40000;
    float t = 21.0f; bool restored = false;
    for (; t < 80.0f && !restored; t += 2.0f) {
        d = decide(p, g, enemies, 130, true, t, s);
        restored = d.action == kRestore;
        if (restored && d.target != 100) fail("T4 restored to the wrong target");
    }
    if (!restored) fail("T4 a quiet threat is held for ever");
    if (restored && t - 20.0f < s.holdSeconds) fail("T4 released before hold_s");
}
static void scriptFirst() {
    const Settings s;
    Group g = ourGroup();
    std::vector<Contact> enemies = {ship(100, 1, kBase, 0, 15000, 8000), ship(140, 1, kHeavyCruiser, 9000, 9000, 16000, 1), ship(141, 1, kTransport, 0, 12000, 0)};
    Pick p;
    decide(p, g, enemies, 100, true, 0.0f, s);
    decide(p, g, enemies, 100, true, 5.0f, s);
    if (p.chosen != 140) { fail("T5 setup: no switch"); return; }
    Decision d = decide(p, g, enemies, 141, true, 6.0f, s);                  // the script orders another target: new plan, grace
    if (d.action != kKeep || p.scripted != 141 || p.chosen != 0) fail("T5 a new scripted order is not taken as the plan");
}
static Plan moving(float x, float z, bool duty = false) {
    Plan p; p.kind = kMovePlan; p.order = 14; p.x = p.goalX = x; p.z = p.goalZ = z; p.hasGoal = true; p.duty = duty; return p;
}
static void onTheWay() {
    const Settings s;
    const Group g = ourGroup();
    const Plan plan = moving(0, 30000);
    std::vector<Contact> enemies = {ship(150, 1, kHeavyCruiser, 8500, 6000, 16000, 1)};     // our destroyers do not reach it
    Pick p;
    if (decide(p, g, enemies, plan, 0, true, 0.0f, s).action != kKeep) fail("T10 a switch inside the grace of the order");
    Decision d = decide(p, g, enemies, plan, 0, true, 6.0f, s);
    if (d.action != kSwitch || d.target != 150 || d.gunsOnly) fail("T10 a moving group does not turn onto the cruiser that shoots at it", d.why);
    Plan moved = plan; moved.goalX = 500.0f;                                 // the unit it follows moved: no new plan
    if (decide(p, g, enemies, moved, 150, true, 8.0f, s).action != kKeep || p.chosen != 150) fail("T10 a moving goal was read as a new order");
    enemies[0].health = 0.0f;
    if (decide(p, g, enemies, plan, 0, true, 40.0f, s).action != kRestore) fail("T10 the move does not go on after the threat sank");
    // the same cruiser astern: fired at, not turned upon
    enemies = {ship(151, 1, kHeavyCruiser, 3000, -10000, 16000, 1)};
    Pick q;
    decide(q, g, enemies, plan, 0, true, 0.0f, s);
    d = decide(q, g, enemies, plan, 0, true, 6.0f, s);
    if (d.action != kSwitch || !d.gunsOnly) fail("T10 a group is drawn back by an enemy astern");
}
static void beyondReach() {                                                  // the flight air_B3: a cruiser that reaches 9.1 km, 10 km off, not shooting at us
    const Settings s;
    Group g = ourGroup();
    g.members[0].kind = kHeavyCruiser; g.longRange = 9000.0f;
    std::vector<Contact> enemies = {ship(155, 1, kHeavyCruiser, 7400, 7000, 9100)};
    Pick p;
    decide(p, g, enemies, moving(0, 30000), 0, true, 0.0f, s);
    if (decide(p, g, enemies, moving(0, 30000), 0, true, 6.0f, s).action != kKeep) fail("T10 a group on its way turns onto a ship that cannot reach it");
    enemies[0].aimsAt = 1;
    if (decide(p, g, enemies, moving(0, 30000), 0, true, 8.0f, s).action != kSwitch) fail("T10 the same ship shoots at the group: no reaction");
}
static void column() {                                                       // Savo Island: a column of 8 on its way, 5 enemies 3 km off its beam
    const Settings s;
    Group g; g.longRange = 9100.0f;
    for (int i = 0; i < 8; ++i) g.members.push_back(ship(1 + i, 0, i < 7 ? kHeavyCruiser : kDestroyer, 0, -300.0f * static_cast<float>(i), i < 7 ? 9100.0f : 5200.0f));
    std::vector<Contact> enemies;
    for (int i = 0; i < 5; ++i) enemies.push_back(ship(200 + i, 1, i < 3 ? kHeavyCruiser : kDestroyer, 3000, -400.0f * static_cast<float>(i), 9000.0f, 1));
    Pick p;
    decide(p, g, enemies, moving(0, 30000), 0, true, 0.0f, s);
    Decision d = decide(p, g, enemies, moving(0, 30000), 0, true, 6.0f, s);
    if (d.action != kSwitch || !d.gunsOnly) fail("T16 a column whose guns reach the enemy turns at him, across its own guns and torpedoes");
    std::vector<Contact> away = {ship(210, 1, kHeavyCruiser, 8000, 5000, 16000, 1)};   // most of the column does not reach it: it may turn
    Pick q;
    decide(q, g, away, moving(0, 30000), 0, true, 0.0f, s);
    d = decide(q, g, away, moving(0, 30000), 0, true, 6.0f, s);
    if (d.action != kSwitch || d.gunsOnly) fail("T16 a column does not close to a threat it cannot reach");
    // the fire: 8 against 5 = 2 on one, 5 against 8 = 1 on one, 5 against 1 = all; with an attack order all
    if (shootersMost(g, enemies, false) != 2) fail("T16 8 ships against 5: not two on one", std::to_string(shootersMost(g, enemies, false)));
    Group five; five.members = enemies; five.longRange = 9000.0f;
    if (shootersMost(five, g.members, false) != 1) fail("T16 5 ships against 8 put more than one on the same ship", std::to_string(shootersMost(five, g.members, false)));
    if (shootersMost(five, {g.members[0]}, false) != 5) fail("T16 5 ships against one do not concentrate");
    if (shootersMost(five, g.members, true) < 5) fail("T16 an attack order does not concentrate");
}
// a ring of 32 single ships as in the Sibuyan Sea: 5 battleships, 12 cruisers, 15 destroyers, 600 m from ship to ship; what each does with one enemy
struct Turned { int all = 0, heavy = 0, hunters = 0; float farthest = 0; float back = -1; };
static Turned ringMeets(const Contact& enemy, float seconds, int destroyers = 15) {
    const Settings s;
    std::vector<Peer> peers;
    std::vector<Group> groups;
    for (int i = 0; i < 17 + destroyers; ++i) {
        const Kind k = i < 5 ? kBattleship : i < 17 ? kHeavyCruiser : kDestroyer;
        Peer p;
        p.c = ship(1 + i, 0, k, 600.0f * static_cast<float>(i % 6), 600.0f * static_cast<float>(i / 6), k == kDestroyer ? 5200.0f : 9100.0f);
        p.c.hunts = k == kDestroyer;
        p.reach = p.c.reach; p.ready = true;
        Group g; g.members = {p.c}; g.longRange = p.reach;
        p.hunter = mayTurnOnto(g, ship(900, 1, kSubmarine, 0, 0, 0), s);
        peers.push_back(p); groups.push_back(g);
    }
    const std::vector<int> company = companiesOf(peers, s);
    std::vector<Pick> picks(peers.size());
    Turned most;
    for (float t = 0.0f; t <= seconds; t += 2.0f) {
        Turned now;
        for (std::size_t i = 0; i < peers.size(); ++i) {
            Contact e = enemy;
            peers[i].ready = t >= picks[i].restUntil;
            e.barred = !mayReact(peers, company, i, e, s);
            const Decision d = decide(picks[i], groups[i], {e}, moving(0, 30000), picks[i].chosen, true, t, s);
            if (d.action == kRestore && most.back < 0.0f) most.back = t;
            peers[i].chosen = picks[i].chosen; peers[i].chosenKind = picks[i].chosen ? e.kind : kNotShip;
            if (!picks[i].chosen) continue;
            ++now.all;
            now.heavy += peers[i].c.kind != kDestroyer;
            now.hunters += peers[i].c.kind == kDestroyer;
            now.farthest = std::max(now.farthest, distance(peers[i].c, e));
        }
        if (now.all > most.all) { const float back = most.back; most = now; most.back = back; }
        most.heavy = std::max(most.heavy, now.heavy);
    }
    return most;
}
static void ring() {
    const Settings s;
    Turned r = ringMeets(ship(300, 1, kSubmarine, 1500, 4500, 4000, 1), 60.0f);
    if (r.heavy) fail("T17 a heavy ship leaves its place for a submarine", std::to_string(r.heavy));
    if (r.hunters != 2) fail("T17 not two destroyers on a submarine", std::to_string(r.hunters));
    r = ringMeets(ship(300, 1, kSubmarine, 1500, 4500, 4000, 1), 60.0f, 2);
    if (r.hunters != 1) fail("T17 a screen of two sends not one", std::to_string(r.hunters));
    r = ringMeets(ship(300, 1, kSubmarine, 1500, 4500, 4000, 1), 60.0f, 1);
    if (r.hunters != 0) fail("T17 the last destroyer of the screen leaves it");
    r = ringMeets(ship(300, 1, kSubmarine, 1500, 4500, 4000, 1), 200.0f);
    if (r.back < 0.0f || r.back > s.dutyMaxSeconds + 10.0f) fail("T17 a hunter does not come back in time", std::to_string(r.back));
    r = ringMeets(ship(301, 1, kHeavyCruiser, 1500, 7000, 9000, 1), 60.0f);
    if (r.all != 8) fail("T18 not a quarter of a ring of 32 turns onto one cruiser", std::to_string(r.all));
    // a formation led by a cruiser, and one of three destroyers, stay on their way; a pair of destroyers hunts
    Group g; g.longRange = 9000.0f;
    g.members = {ship(1, 0, kHeavyCruiser, 0, 0, 9000), ship(2, 0, kDestroyer, 300, 0, 5000)};
    g.members[1].hunts = true;
    const Contact boat = ship(300, 1, kSubmarine, 1500, 2000, 4000, 1);
    if (mayTurnOnto(g, boat, s)) fail("T17 a group with a cruiser is turned onto a submarine");
    g.members[0] = ship(1, 0, kDestroyer, 0, 0, 5000); g.members[0].hunts = true;
    if (!mayTurnOnto(g, boat, s)) fail("T17 a pair of destroyers does not hunt");
    g.members.push_back(g.members[1]);
    if (mayTurnOnto(g, boat, s)) fail("T17 three destroyers on one submarine");
    // two ships far apart are two companies, unless one escorts the other
    std::vector<Peer> two(2);
    two[0].c = ship(1, 0, kTransport, 0, 0, 0); two[1].c = ship(2, 0, kDestroyer, 5000, 0, 5000);
    if (companiesOf(two, s)[1] == companiesOf(two, s)[0]) fail("T18 ships 5 km apart are one company");
    two[1].follows = 1;
    if (companiesOf(two, s)[1] != companiesOf(two, s)[0]) fail("T18 an escort is not one with its ship");
}
// a hunter back to its place in a ring that sails north at 10 m/s: 16 m/s at most, it turns 2 degrees a second
static float strayed(float x, float z, float heading, float seconds) {
    const Settings s;
    Place me{x, z}, guide{0, 0};
    float speed = 15.0f;
    bool isBack = false;
    for (float t = 0.0f; t < seconds; t += 2.0f) {
        const Homeward h = homeward(me, guide, 0, 1, 10.0f, 300, 1500, 16.0f, s);
        isBack = isBack || h.isThere;
        const float wanted = isBack ? 0.0f : std::atan2(h.aim.x - me.x, h.aim.z - me.z), turn = std::remainder(wanted - heading, 6.2831853f);
        heading += std::clamp(turn, -0.07f, 0.07f);
        speed = isBack ? 10.0f : h.speed;
        me.x += std::sin(heading) * speed * 2.0f; me.z += std::cos(heading) * speed * 2.0f;
        guide.z += 20.0f;
    }
    return std::hypot(me.x - 1500.0f, me.z - guide.z - 300.0f);
}
static void wayBack() {
    const Settings s;
    for (const Place& from : {Place{1500, 1500}, Place{2400, -600}, Place{700, 900}, Place{1500, -1400}})      // ahead, aside and astern of its place
        for (const float heading : {0.0f, 1.5f, 3.1f})
            if (const float off = strayed(from.x, from.z, heading, s.returnMaxSeconds); off > 350.0f) fail("T20 a hunter does not come back to its place", std::to_string(off));
    // a submarine seen for 4 s only: the hunt goes on where it was, then ends
    Group g; g.members = {ship(1, 0, kDestroyer, 0, 0, 5000)}; g.members[0].hunts = true; g.longRange = 5000.0f;
    Pick p;
    float began = -1.0f, ended = -1.0f;
    for (float t = 0.0f; t < 200.0f; t += 2.0f) {
        Contact boat = ship(300, 1, kSubmarine, 1000, 2000, 4000, 1);
        boat.known = t < 10.0f;
        const Decision d = decide(p, g, {boat}, moving(0, 30000), p.chosen, true, t, s);
        if (d.action == kSwitch && began < 0.0f) began = t;
        if (d.action == kRestore && ended < 0.0f) ended = t;
    }
    if (began < 0.0f || ended - began < 45.0f || ended - began > s.dutyMaxSeconds) fail("T20 a hunt of a moment", std::to_string(ended - began));
}
static void landOnTheWay() {
    const Settings s;
    const Group g = ourGroup();
    const std::vector<Contact> gun = {ship(160, 1, kShoreGun, 8500, 6000, 16000, 1)}, cruiser = {ship(161, 1, kHeavyCruiser, 6000, 3000, 12000, 1)};
    Pick p, q;
    decide(p, g, gun, moving(0, 30000), 0, true, 0.0f, s);
    Decision d = decide(p, g, gun, moving(0, 30000), 0, true, 6.0f, s);
    if (d.action != kSwitch || !d.gunsOnly) fail("T11 a passing group duels a coast gun");
    decide(q, g, cruiser, moving(0, 30000), 0, false, 0.0f, s);
    d = decide(q, g, cruiser, moving(0, 30000), 0, false, 6.0f, s);
    if (d.action != kSwitch || !d.gunsOnly) fail("T11 a ship that may not leave its course leaves it");
}
static void bounded() {
    const Settings s;
    const Group g = ourGroup();
    for (const bool duty : {false, true}) {                                  // an enemy that never goes away and never sinks
        const std::vector<Contact> enemies = {ship(170, 1, kHeavyCruiser, 8500, 6000, 16000, 1)};
        const float most = duty ? s.dutyMaxSeconds : s.awayMaxSeconds, rest = duty ? s.dutyRestSeconds : s.awayRestSeconds;
        Pick p;
        float away = -1.0f, back = -1.0f;
        for (float t = 0.0f; t < 1200.0f; t += 2.0f) {
            const Decision d = decide(p, g, enemies, moving(0, 30000, duty), p.chosen, true, t, s);
            if (d.action == kSwitch) { if (back >= 0.0f && t - back < rest) fail("T12 away again before the plan ran a while"); away = t; }
            if (d.action == kRestore) { back = t; away = -1.0f; }
            if (away >= 0.0f && t - away > most + 2.0f) { fail("T12 away from the plan without a bound", duty ? "duty" : "move"); break; }
        }
        if (back < 0.0f) fail("T12 never back on the plan");
    }
    // on a duty only what can hurt the group counts: a transport in gun range does not draw an escort away
    const std::vector<Contact> prey = {ship(171, 1, kCarrier, 7000, 4000, 1000)};
    Pick p;
    decide(p, g, prey, moving(0, 30000, true), 0, true, 0.0f, s);
    if (decide(p, g, prey, moving(0, 30000, true), 0, true, 6.0f, s).action != kKeep) fail("T12 a group on a duty chases a harmless ship");
}
// a run-in at 16 m/s: the seconds it stood at the line, the nearest it came to the enemy while waiting, when it went in (-1 never)
struct RunIn { float stood = 0, nearest = 1e9f, wentIn = -1; int waits = 0; };
static RunIn runIn(DuelInput in, float from, float bombersAt, float helpAt) {
    const Settings s;
    DuelState st;
    RunIn r;
    DuelStage last = kNoDuel;
    in.distance = from;
    for (float t = 0.0f; t < 1400.0f; t += 1.0f) {
        in.now = t;
        if (bombersAt >= 0.0f) in.airPending = t < bombersAt;
        if (helpAt >= 0.0f && t >= helpAt) in.helpStrength = 20.0f;
        const DuelOut o = duelStep(st, in, s);
        if (o.stage == kWait && last != kWait) ++r.waits;
        last = o.stage;
        const float wanted = std::max(o.minRange, 3000.0f), before = in.distance;
        if (in.distance > wanted) in.distance = std::max(wanted, in.distance - 16.0f);
        if (o.stage == kWait) { r.nearest = std::min(r.nearest, in.distance); if (in.distance == before) r.stood += 1.0f; }
        if (r.wentIn < 0.0f && in.distance < in.enemyReach) r.wentIn = t;
    }
    return r;
}
static void duels() {
    const Settings s;
    DuelInput in; in.target = 180; in.leader = kLightCruiser; in.ownReach = 7000; in.enemyReach = 13000; in.ownStrength = 5.5f; in.enemyStrength = 10.0f;
    RunIn r = runIn(in, 15000.0f, -1.0f, -1.0f);
    if (r.nearest < in.enemyReach) fail("T13 the weaker group waits inside the enemy's reach", std::to_string(r.nearest));
    if (r.stood < 60.0f) fail("T13 the wait was used up on the way to the line", std::to_string(r.stood));
    if (r.wentIn < 0.0f || r.stood > s.duelHoldMaxSeconds + 5.0f) fail("T13 the wait is not bounded", std::to_string(r.stood));
    if (r.waits != 1) fail("T13 not one wait per enemy", std::to_string(r.waits));
    const RunIn helped = runIn(in, 15000.0f, -1.0f, 110.0f);
    if (helped.wentIn < 0.0f || helped.wentIn >= r.wentIn) fail("T13 help does not end the wait");
    DuelInput equal = in; equal.leader = kHeavyCruiser; equal.ownReach = 9000; equal.enemyReach = 9100; equal.ownStrength = equal.enemyStrength = 7.0f;
    const RunIn alone = runIn(equal, 11000.0f, -1.0f, -1.0f), bombers = runIn(equal, 11000.0f, 100.0f, -1.0f), never = runIn(equal, 11000.0f, 5000.0f, -1.0f);
    if (alone.waits != 0) fail("T13 an even group waits for nothing");
    if (bombers.waits != 1 || bombers.stood < 5.0f) fail("T13 it does not wait for its own bombers");
    if (never.stood > s.duelHoldMaxSeconds + 5.0f || never.wentIn < 0.0f) fail("T13 the wait for bombers is not bounded", std::to_string(never.stood));
    DuelInput duty = in; duty.duty = true;
    if (runIn(duty, 15000.0f, -1.0f, -1.0f).waits != 0) fail("T13 a landing or a convoy waits");
    DuelState st;
    DuelInput strong = in; strong.leader = kBattleship; strong.ownReach = 11000; strong.ownStrength = 15.0f; strong.distance = 12000;
    DuelOut o = duelStep(st, strong, s);
    if (o.stage != kCloseIn || o.maxRange < 4000.0f || o.maxRange > 6500.0f) fail("T13 the stronger one does not close to its deciding range", std::to_string(o.maxRange));
    strong.now = 2.0f; strong.night = true;
    if (duelStep(st, strong, s).maxRange >= o.maxRange) fail("T13 no nearer by night");
    strong.ownStrength = 13.0f;                                              // a little weaker: hysteresis
    strong.now = 60.0f;
    if (duelStep(st, strong, s).stage != kCloseIn) fail("T13 closing in given up for a small change");
}
static void aircraft() {
    const Settings s;
    const Group g = ourGroup();
    AirState st;
    std::vector<Aircraft> air = {{900, 1, 3000, 0, false, 1}};
    if (airStep(st, g, air, 0.0f, s) != 0) fail("T14 fighters alarm the formation");
    air = {{901, 1, 8000, 0, true, 0}};
    if (airStep(st = AirState{}, g, air, 0.0f, s) != 0) fail("T14 bombers far off and not coming for us alarm the formation");
    air[0].aimsAt = 2;
    if (airStep(st, g, air, 2.0f, s) != 1) fail("T14 bombers that come for a ship of the group do not alarm it");
    int changes = 0;
    for (float t = 4.0f; t < 40.0f; t += 2.0f) {                             // in and out of the edge
        air[0].x = static_cast<int>(t) % 4 ? 8800.0f : 9800.0f;
        changes += airStep(st, g, air, t, s) != 0;
    }
    if (changes) fail("T14 the formation opens and closes at the edge", std::to_string(changes));
    float t = 40.0f;
    while (t < 200.0f && airStep(st, g, {}, t, s) != -1) t += 2.0f;
    if (t < 50.0f || t > 70.0f) fail("T14 the formation does not open after a clear while", std::to_string(t));
    const std::vector<Slot> wide = {{2, 1000, 0}, {3, -1000, 0}}, tight = {{2, 350, 0}, {3, -350, 0}}, tiny = {{2, 200, 0}};
    if (closeUpShare(wide, s) != s.closeUp) fail("T14 a wide formation does not close up");
    if (closeUpShare(tight, s) * 350.0f < s.leastStep - 1.0f || closeUpShare(tiny, s) != 1.0f) fail("T14 ships closer than the least step");
}
static void retreats() {
    const Settings s;
    RetreatInput in; in.kind = kHeavyCruiser; in.health = 0.9f; in.threatened = true; in.mayLeave = in.canEscape = in.isSpared = true; in.now = 1000;
    RetreatState st;
    if (retreatStep(st, in, s) != kStay) fail("T15 a healthy ship retreats");
    in.health = 0.2f; in.mayLeave = false;
    if (retreatStep(st = RetreatState{}, in, s) != kStay) fail("T15 the last fit ship (or the player's) retreats");
    in.mayLeave = true; in.kind = kTransport;
    if (retreatStep(st = RetreatState{}, in, s) != kStay) fail("T15 a transport drops its landing");
    in.kind = kHeavyCruiser;
    if (retreatStep(st = RetreatState{}, in, s) != kLeaveLine) fail("T15 a badly hurt ship stays in the line");
    for (bool RetreatInput::*rule : {&RetreatInput::canEscape, &RetreatInput::isSpared, &RetreatInput::onItsWay}) {
        RetreatInput no = in;
        no.*rule = !(no.*rule);
        if (retreatStep(st = RetreatState{}, no, s) != kStay)
            fail(rule == &RetreatInput::canEscape ? "T19 a ship leaves that cannot get away" : rule == &RetreatInput::isSpared ? "T19 the line dissolves" : "T19 a breakthrough is broken off");
    }
    // the way out: 9 km reach, 8 km away, 16 m/s = 1 km = 63 s; 3 km away = 6 km = too long; past a second enemy = no way
    const Contact sick = ship(1, 0, kBattleship, 0, 0, 9000, 0, 0.3f);
    const Place south{0, -9000};
    if (!escapes(escapeSeconds(sick, {ship(180, 1, kHeavyCruiser, 0, 8000, 9000)}, south, 16.0f, s), s)) fail("T19 a ship at the edge of the reach does not get away");
    if (escapes(escapeSeconds(sick, {ship(180, 1, kHeavyCruiser, 0, 8000, 9000)}, south, 5.0f, s), s)) fail("T19 a ship without speed gets away");
    if (escapes(escapeSeconds(sick, {ship(180, 1, kHeavyCruiser, 0, 3000, 9000)}, south, 16.0f, s), s)) fail("T19 a ship deep in the reach gets away");
    if (escapes(escapeSeconds(sick, {ship(180, 1, kHeavyCruiser, 0, 8500, 9000), ship(181, 1, kDestroyer, 0, -8000, 5000)}, south, 16.0f, s), s)) fail("T19 the way out leads past an enemy");
    // the line: one heavy ship at a time, a third of the light ones
    if (!lineSpares(kBattleship, 0, 2, 6, s) || lineSpares(kHeavyCruiser, 1, 0, 6, s)) fail("T19 not one heavy ship at a time");
    if (!lineSpares(kDestroyer, 1, 1, 7, s) || lineSpares(kDestroyer, 0, 2, 7, s) || lineSpares(kDestroyer, 0, 0, 2, s)) fail("T19 not a third of the destroyers");
    // it goes on firing: at its target, also a weaker or farther one; when that is gone, at the worst in reach
    std::vector<Contact> foes = {ship(180, 1, kDestroyer, 0, 9500, 5000), ship(181, 1, kHeavyCruiser, 0, 8000, 9000), ship(182, 1, kBattleship, 0, 15000, 20000)};
    if (retreatAim(sick, 9000.0f, foes, 180) != 180) fail("T19 a ship on its way out drops its target");
    foes[0].health = 0.0f;
    if (retreatAim(sick, 9000.0f, foes, 180) != 181) fail("T19 a ship on its way out stops firing");
    for (const bool chased : {false, true}) {                                // out of reach after 60 s, or chased for ever: back within the bound
        st = RetreatState{}; float back = -1.0f; int left = 0;
        for (float t = 0.0f; t < 2000.0f; t += 2.0f) {
            in.now = 1000.0f + t; in.threatened = chased || t < 60.0f || back >= 0.0f;
            const RetreatMove m = retreatStep(st, in, s);
            left += m == kLeaveLine;
            if (m == kComeBack && back < 0.0f) back = t;
        }
        if (back < 0.0f || back > s.leaveMaxSeconds + s.restMaxSeconds + 4.0f) fail("T15 a retreat without an end", std::to_string(back));
        if (left > 40) fail("T15 in and out of the line all the time", std::to_string(left));
    }
    const Contact hurt = ship(1, 0, kHeavyCruiser, 0, 0, 9000, 0, 0.2f);
    const std::vector<Contact> threats = {ship(190, 1, kBattleship, 0, 9000, 13000), ship(191, 1, kDestroyer, 6000, 0, 8000)};
    const Place home{-20000, -2000};
    for (const Place* h : {static_cast<const Place*>(nullptr), &home}) {
        const Place to = retreatPlace(hurt, threats, h, 0.0f, 60000.0f);
        if (std::hypot(to.x, to.z - 9000) < 9000.0f + 2000.0f || std::hypot(to.x - 6000, to.z) < 6000.0f) fail("T15 the retreat goes towards the enemy");
    }
}
static void standoff() {
    const Settings s;
    // our long range 20 km (BB), the base's guns 12 km
    StageState st;
    StageInput in; in.target = 100; in.targetIsStatic = true; in.ownLongRange = 20000; in.defenceReach = 12000; in.defencesLive = 3; in.gathered = 0.4f; in.airPending = true;
    // T6a run-in: 60 m/s (a fast clock) straight at the target from 40 km; the ring keeps minRange; the stages in order; never inside the defences before close
    float dist = 40000.0f, firstClose = -1.0f; Stage last = kFree; int order = 0; bool inside = false;
    for (float t = 0.0f; t < 600.0f; t += 1.0f) {
        in.now = t; in.distance = dist;
        if (t > 40.0f) in.gathered = 1.0f;                                   // the followers arrive
        if (t > 90.0f) in.airPending = false;                                // the air cover is over the target
        if (t > 200.0f) in.defencesLive = 0;                                 // silenced
        const StageOut o = stageStep(st, in, s);
        if (o.stage != last) {
            const Stage want[] = {kApproach, kHold, kBombard, kClose};
            if (order < 4 && o.stage != want[order]) fail("T6 stages out of order", std::string(stageName(o.stage)) + " at " + std::to_string(t));
            ++order; last = o.stage;
            if (o.stage == kClose) firstClose = t;
        }
        const float wanted = o.minRange > 0.0f ? o.minRange : 3000.0f;       // the game's own choice (close in)
        if (dist > wanted) dist = std::max(wanted, dist - 60.0f);
        if (o.stage != kClose && dist < in.defenceReach) inside = true;
        if (o.stage == kHold && o.minRange < in.defenceReach + s.standoffMargin) fail("T6 the hold ring is inside the defences");
        if (o.stage == kBombard && (o.minRange < in.defenceReach || o.minRange > in.ownLongRange)) fail("T6 bombard range not outside the defences / inside own reach", std::to_string(o.minRange));
    }
    if (order != 4) fail("T6 not all stages seen", std::to_string(order));
    if (inside) fail("T6 the leader went inside the defences before the close stage");
    if (firstClose < 0.0f) fail("T6 never closed in");
    // T6b bounded: never gathered, air never comes, the defences never silent: still closes within hold_max + bombard_max (+ the run-in)
    st = StageState{}; in.gathered = 0.0f; in.airPending = true; in.defencesLive = 5; in.distance = 22000.0f;   // at the ring
    float closedAt = -1.0f;
    for (float t = 0.0f; t < 1000.0f && closedAt < 0.0f; t += 1.0f) { in.now = t; if (stageStep(st, in, s).stage == kClose) closedAt = t; }
    if (closedAt < 0.0f || closedAt > s.holdMaxSeconds + s.bombardMaxSeconds + 2.0f) fail("T6 a stalled stand-off is not bounded (IJN missions must stay winnable)", std::to_string(closedAt));
    // T6c undefended base, a ship target: the game's way
    st = StageState{}; in.defenceReach = 0.0f; in.now = 0.0f;
    if (stageStep(st, in, s).minRange != 0.0f) fail("T6 an undefended base is staged");
    st = StageState{}; in.defenceReach = 12000.0f; in.targetIsStatic = false;
    if (stageStep(st, in, s).minRange != 0.0f) fail("T6 a ship target is staged");
    // T6d outranged: our reach 10 km < the base's 12 km: bombard from our own long range
    st = StageState{}; in.targetIsStatic = true; in.ownLongRange = 10000.0f; in.gathered = 1.0f; in.airPending = false; in.defencesLive = 2; in.distance = 14000.0f;
    StageOut o;
    for (float t = 0.0f; t < 100.0f; t += 1.0f) { in.now = t; o = stageStep(st, in, s); }
    if (o.stage != kBombard || o.minRange > 10000.0f || o.minRange < 8500.0f) fail("T6 outranged bombard range", std::to_string(o.minRange));
}

static Kind kindOfId(u32 id) {                                               // 1x = carrier group, 2x = cruiser group, 3x = a third group
    switch (id) {
    case 10: case 11: return kCarrier;
    case 20: return kHeavyCruiser; case 21: return kLightCruiser; case 30: return kBattleship; case 33: return kTransport;
    default: return kDestroyer;
    }
}
static std::vector<Ship> shipsOf(const Fleet& f) {
    std::vector<Ship> all;
    for (const auto& g : f.originals) for (u32 m : g) all.push_back({m, kindOfId(m), m < 20 ? 16.0f : m < 30 ? 17.0f : 11.0f});
    return all;
}
static float radiusOf(const std::vector<Slot>& slots, u32 id) { for (const Slot& s : slots) if (s.id == id) return std::hypot(s.right, s.ahead); return -1.0f; }
static void fleets() {
    const Settings s;
    const Fleet carriers = single({10, 11, 12, 13, 14, 15});                // CV CV DD DD DD DD
    const Fleet cruisers = single({20, 21, 22, 23});                        // CA CL DD DD (merged into the carriers: the north group joins)
    Fleet f = merge(cruisers, carriers, kindOfId);                          // the cruiser group is the one merged into: the carrier must still lead
    if (f.count() != 10) fail("T7 merge lost units", std::to_string(f.count()));
    if (kindOfId(f.leader) != kCarrier) fail("T7 the merged fleet is not led by a carrier");
    std::vector<Ship> all = shipsOf(f);
    std::vector<Slot> slots = slotsByClass(all, f.leader, s.step);
    char why[128] = "";
    if (!slotsValid(slots, all, f.leader, s.step, why, sizeof why)) fail("T7 places", why);
    float innerMost = 0, screenLeast = 1e30f;
    for (const Ship& sh : all) {
        const float r = radiusOf(slots, sh.id);
        if (ringOf(sh.kind) == kInner) innerMost = std::max(innerMost, r);
        if (ringOf(sh.kind) == kScreen) screenLeast = std::min(screenLeast, r);
        if (sh.kind == kCarrier && sh.id != f.leader) for (const Slot& sl : slots) if (sl.id == sh.id && sl.ahead != 0.0f) fail("T7 a carrier not abreast of the centre");
    }
    if (!(innerMost < screenLeast)) fail("T7 the destroyer screen is not outside the cruisers", std::to_string(innerMost) + " vs " + std::to_string(screenLeast));
    const float v = fleetSpeed(all, s);
    if (std::fabs(v - 16.0f * s.speedShare) > 0.01f) fail("T7 the fleet does not sail at its slowest ship's speed", std::to_string(v));
    // a split gives both groups back, in the same order; a dead DD stays dead
    const auto back = split(f, [](u32 id) { return id != 13; });
    if (back.size() != 2) fail("T7 split: groups", std::to_string(back.size()));
    else {
        if (back[0] != std::vector<u32>{20, 21, 22, 23}) fail("T7 split: the cruiser group is not given back whole");
        if (back[1] != std::vector<u32>{10, 11, 12, 14, 15}) fail("T7 split: the carrier group is not given back (minus the dead DD)");
    }
    // a dead original leader: its first living member leads that group after the split
    const auto back2 = split(f, [](u32 id) { return id != 20; });
    if (back2.empty() || back2[0].empty() || back2[0][0] != 21) fail("T7 split: a dead leader does not pass the lead");
    // a merged fleet merges again: a battleship group with a transport (30, 31, 32, 33): three groups, a big fleet still valid
    Fleet g = merge(f, single({30, 31, 32, 33}), kindOfId);
    if (g.originals.size() != 3 || g.count() != 14) fail("T7 a second merge lost a group", std::to_string(g.originals.size()));
    all = shipsOf(g); slots = slotsByClass(all, g.leader, s.step);
    if (!slotsValid(slots, all, g.leader, s.step, why, sizeof why)) fail("T7 places of the big fleet", why);
    if (split(g, [](u32) { return true; }).size() != 3) fail("T7 the big fleet does not split into its three groups");
    // the round trip over many sizes: merge then split keeps every unit, places always valid
    for (int a = 1; a <= 8; ++a)
        for (int b = 1; b <= 8; ++b) {
            std::vector<u32> ga, gb;
            for (int i = 0; i < a; ++i) ga.push_back(i == 0 ? 10u : 40u + static_cast<u32>(i));
            for (int i = 0; i < b; ++i) gb.push_back(i == 0 ? 20u : 60u + static_cast<u32>(i));
            const Fleet m = merge(single(ga), single(gb), kindOfId);
            std::vector<Ship> sh = shipsOf(m);
            const std::vector<Slot> sl = slotsByClass(sh, m.leader, s.step);
            if (!slotsValid(sl, sh, m.leader, s.step, why, sizeof why)) { fail("T7 round trip places", std::to_string(a) + "+" + std::to_string(b) + ": " + why); return; }
            const auto parts = split(m, [](u32) { return true; });
            if (parts.size() != 2 || parts[0] != ga || parts[1] != gb) { fail("T7 round trip split", std::to_string(a) + "+" + std::to_string(b)); return; }
        }
}
static void orders() {
    const Fleet f = merge(single({20, 21}), single({10, 12, 13}), kindOfId);
    for (u32 id : {20u, 21u, 12u, 13u}) if (orderReceiver(f, id) != f.leader) fail("T8 an order to a member does not go to the fleet's leader", std::to_string(id));
    if (orderReceiver(f, 99) != 99) fail("T8 an order to a ship outside the fleet is redirected");
}
static void autoMerge() {
    const GroupView a{1, 0, 0, 0, 100, false}, b{2, 0, 2000, 0, 100, false};
    if (!shouldAutoMerge(a, b, 3000)) fail("T9 two near groups with the same target do not merge");
    if (shouldAutoMerge(a, GroupView{2, 0, 9000, 0, 100, false}, 3000)) fail("T9 far groups merge");
    if (shouldAutoMerge(a, GroupView{2, 1, 2000, 0, 100, false}, 3000)) fail("T9 groups of two sides merge");
    if (shouldAutoMerge(a, GroupView{2, 0, 2000, 0, 101, false}, 3000)) fail("T9 groups with two targets merge");
    if (shouldAutoMerge(a, GroupView{2, 0, 2000, 0, 100, true}, 3000)) fail("T9 the player's group is merged without being told");
}

// ---- sweep (A40 logic sweep, "tactics_test sweep CASES SEED [plant]"): random fleets and engagements, the invariants of T3, T6, T7 on each
struct Rng { std::uint64_t s; std::uint32_t next() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return static_cast<std::uint32_t>(s >> 11); } float unit() { return (next() & 0xFFFFFF) / 16777216.0f; } };
static int sweep(long cases, std::uint64_t seed) {
    Rng r{seed * 2654435761ull + 88172645463325252ull};
    const Settings s;
    long merges = 0, switches = 0, restores = 0, stages = 0;
    for (long n = 0; n < cases && g_fail == 0; ++n) {
        // a fleet of 2..4 groups of 1..12 ships, merged in a random order, then split
        const int groups = 2 + static_cast<int>(r.next() % 3);
        std::vector<std::vector<u32>> gs;
        std::vector<Kind> kinds(4000, kDestroyer);
        u32 id = 1;
        for (int g = 0; g < groups; ++g) {
            std::vector<u32> m;
            const int size = 1 + static_cast<int>(r.next() % 12);
            for (int i = 0; i < size; ++i, ++id) { m.push_back(id); kinds[id] = static_cast<Kind>(r.next() % 9); }
            gs.push_back(m);
        }
        const auto kindOf = [&](u32 x) { return kinds[x]; };
        Fleet f = single(gs[0]);
        for (int g = 1; g < groups; ++g) f = merge(f, single(gs[g]), kindOf);
        ++merges;
        std::vector<Ship> all;
        for (const auto& g : f.originals) for (u32 m : g) all.push_back({m, kinds[m], 5.0f + static_cast<float>(m % 7)});
        std::size_t want = 0;
        for (const auto& g : gs) want += g.size();
        if (all.size() != want) { fail("sweep: merge lost units", std::to_string(n)); break; }
        int best = 0;
        for (const Ship& sh : all) best = std::max(best, centrePriority(sh.kind));
        if (centrePriority(kinds[f.leader]) != best) { fail("sweep: the leader is not the biggest ship", std::to_string(n)); break; }
        const std::vector<Slot> slots = slotsByClass(all, f.leader, s.step);
        char why[128] = "";
        if (!slotsValid(slots, all, f.leader, s.step, why, sizeof why)) { fail("sweep: places", std::to_string(n) + ": " + why); break; }
        const u32 dead = 1 + r.next() % (id - 1);
        const auto parts = split(f, [&](u32 x) { return x != dead; });
        std::size_t back = 0;
        for (const auto& p : parts) back += p.size();
        if (back != want - 1 || parts.size() + 1 < gs.size()) { fail("sweep: split lost units", std::to_string(n)); break; }
        for (const auto& p : parts) for (u32 m : p) if (m == dead) fail("sweep: a dead ship came back");
        // an engagement: a group near the origin, a scripted base, 0..5 enemies moving at random for 200 s; no switch inside hold_s, a
        // restore names the scripted target
        Group grp;
        grp.members = {ship(1, 0, kBattleship, 0, 0, 20000), ship(2, 0, kDestroyer, 400, -300, 9000)};
        grp.longRange = 20000;
        std::vector<Contact> enemies = {ship(100, 1, kBase, 0, 15000, 8000 + 6000 * r.unit())};
        const int ne = static_cast<int>(r.next() % 6);
        for (int i = 0; i < ne; ++i)
            enemies.push_back(ship(200 + i, 1, static_cast<Kind>(r.next() % 9), (r.unit() - 0.5f) * 50000, (r.unit() - 0.5f) * 50000, 3000 + 20000 * r.unit(),
                                   r.next() % 3 == 0 ? 1 + r.next() % 2 : 0, 0.2f + 0.8f * r.unit()));
        Pick p;
        u32 order = 100;
        float lastSwitch = -1e9f;
        for (float t = 0; t < 200; t += 2) {
            for (std::size_t i = 1; i < enemies.size(); ++i) {
                enemies[i].x += (r.unit() - 0.5f) * 600; enemies[i].z += (r.unit() - 0.5f) * 600;
                if (r.next() % 400 == 0) enemies[i].health = 0;
            }
            const u32 before = p.chosen;
            const Decision d = decide(p, grp, enemies, order, true, t, s);
            if (d.action == kSwitch) {
                ++switches;
                if (before != 0 && t - lastSwitch < s.holdSeconds) {
                    const Contact* c = find(enemies, before);
                    if (c && c->health > 0) { fail("sweep: switched away from a live threat inside hold_s", std::to_string(n)); break; }
                }
                lastSwitch = t; order = d.target;
            } else if (d.action == kRestore) {
                ++restores;
                if (d.target != 100) { fail("sweep: restored to a target that was not scripted", std::to_string(n)); break; }
                order = 100;
            }
        }
        // a stand-off with random inputs: always closes within hold_max + bombard_max once at the ring
        StageState st;
        StageInput in; in.target = 100; in.targetIsStatic = true; in.ownLongRange = 5000 + 20000 * r.unit(); in.defenceReach = 2000 + 15000 * r.unit();
        in.distance = std::max(in.ownLongRange, in.defenceReach) + s.standoffMargin;
        float closed = -1;
        for (float t = 0; t < 600 && closed < 0; t += 1) {
            in.now = t; in.gathered = r.unit(); in.airPending = r.next() % 2 == 0; in.defencesLive = static_cast<int>(r.next() % 3);
            const StageOut o = stageStep(st, in, s);
            if (o.stage == kClose) closed = t;
            if ((o.stage == kHold || o.stage == kApproach) && o.minRange < in.defenceReach) { fail("sweep: holding inside the defences", std::to_string(n)); break; }
        }
        // a duel with random strengths, reaches, bombers and help: a wait never inside the enemy's reach, bounded, at most one
        DuelInput du; du.target = 300; du.leader = static_cast<Kind>(r.next() % 6); du.ownReach = 3000 + 12000 * r.unit(); du.enemyReach = 3300 + 12000 * r.unit();  // the run-in ends at 3000 m
        du.ownStrength = 1 + 20 * r.unit(); du.enemyStrength = 1 + 20 * r.unit();
        const RunIn run = runIn(du, 18000.0f, r.next() % 2 ? 600 * r.unit() : -1.0f, r.next() % 2 ? 600 * r.unit() : -1.0f);
        if (run.waits > 1 || run.stood > s.duelHoldMaxSeconds + 5 || run.nearest < du.enemyReach || run.wentIn < 0) {
            fail("sweep: a duel's wait", std::to_string(n) + ": " + std::to_string(run.waits) + " waits, " + std::to_string(run.stood) + " s"); break;
        }
        ++stages;
        if (closed < 0 || closed > s.holdMaxSeconds + s.bombardMaxSeconds + 2) { fail("sweep: a stand-off not bounded", std::to_string(n) + " " + std::to_string(closed)); break; }
    }
    std::printf("tactics sweep seed %llu: %ld cases, %ld merges, %ld switches, %ld restores, %ld stand-offs: %s\n", static_cast<unsigned long long>(seed), cases,
                merges, switches, restores, stages, g_fail ? "FAIL" : "all invariants hold");
    return g_fail ? 1 : 0;
}

// T21: the bounds of the gun ring. A row without a least range (0) leaves the game's -1000 m alone (right through: ramming, a submarine, passing)
static void ringBounds() {
    namespace tr = game::ai::tactics_range;
    tr::clear();
    if (tr::bound(7, 1.0f, -1000.0f) != -1000.0f) fail("T21 a ship without a row is bounded");
    tr::set(7, 0.0f, 9000.0f, 100.0f);
    if (tr::bound(7, 1.0f, -1000.0f) != -1000.0f) fail("T21 the run right through became", std::to_string(tr::bound(7, 1.0f, -1000.0f)));
    if (tr::bound(7, 1.0f, 12000.0f) != 9000.0f) fail("T21 the most is not kept");
    tr::set(7, 15000.0f, 0.0f, 100.0f);
    if (tr::bound(7, 1.0f, 12000.0f) != 15000.0f || tr::bound(7, 1.0f, 18000.0f) != 18000.0f) fail("T21 the least is not kept");
    if (tr::bound(7, 101.0f, 12000.0f) != 12000.0f) fail("T21 an old row still counts");
    tr::clear();
}

int main(int argc, char** argv) {
    if (argc > 1 && std::strcmp(argv[1], "sweep") == 0) {
        if (argc > 4) g_plant = argv[4];
        return sweep(argc > 2 ? std::atol(argv[2]) : 10000, argc > 3 ? std::strtoull(argv[3], nullptr, 10) : 1);
    }
    if (argc > 1) g_plant = argv[1];
    scriptedEngagement();
    aimsAtUs();
    hysteresis();
    release();
    scriptFirst();
    standoff();
    fleets();
    orders();
    autoMerge();
    onTheWay();
    beyondReach();
    column();
    ring();
    wayBack();
    landOnTheWay();
    bounded();
    duels();
    aircraft();
    retreats();
    ringBounds();
    if (g_fail) { std::printf("tactics: %d failed%s%s\n", g_fail, *g_plant ? " with plant " : "", g_plant); return 1; }
    std::printf("tactics: T1-T21 hold (engagement, aim, hysteresis, release, script first, stand-off, merge/split, orders, auto merge, on the way, land, bounds, duels, aircraft, retreat, column, submarine, ring, bounds of the gun ring)\n");
    return 0;
}
