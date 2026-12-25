// tactics.h - the rules of fleet tactics (branch aitactics, owner 23.12 after B20.11 / Fiji): pure functions, no game memory. The game side
// is tactics.cpp (module "ai_tactics"); the offline test is tests/tactics (run.py --plant). [aitactics] and [fleet] in bsp_ultra.ini.
//
// (A) Target awareness. A group (a formation: its leader and followers; a ship alone is a group of one) weighs every enemy it knows: ships,
//     shore guns, bases, by THREAT (what it can do to the group now: firepower x health x how deep the group is inside its reach, more when it
//     shoots at one of the group) and WORTH (what it is to sink). The scripted order (e.g. NavigatorAttackMove on an island base) stays the plan:
//     the leader is turned onto a threat only when the threat clearly outscores the scripted target (margin + gain), keeps it at least hold_s, and
//     goes back to the scripted target once the threat is dead or has been quiet (out of reach, not shooting) for release_s. One decision per
//     group, so a formation fights as one: the leader gets the order, the followers' guns are pointed at the same ship (focus fire).
//     Groups that move, follow a path, escort or stand react too (Plan): the threat goes BEFORE their order, which stays in the queue and goes on
//     afterwards. Coast guns on the way are only fired at (ships do not duel a battery they sail past). Time away from the plan is bounded:
//     away_max_s, for a landing / capture / convoy duty duty_max_s, then the plan runs undisturbed for a while (duty_rest_s).
//     Ships that sail together (a ring, a screen, an escort) count as one company: a few of them react to one threat, not all (mayReact), and a
//     submarine is hunted by two destroyers or escorts, never by a heavy ship (mayTurnOnto).
// (A2) Stand-off. Against a defended static target (a base, airfield, fort, shore gun: something with guns on land) the group stops at a ring
//     outside the defences' reach (standoff = max(defence reach, own reach) + margin), waits there until it has gathered and its air cover has
//     arrived (bounded: hold_max_s), then bombards from its own long range (outside the defences when it outranges them), and closes only when
//     the defences are silent or after bombard_max_s. Every wait is bounded, so a scripted capture always goes on (IJN missions stay winnable).
// (A3) Ship against ship (duelStep). A clearly weaker group whose enemy outranges it stays outside the enemy's reach until another group or its
//     own aircraft are there (bounded, once per enemy), then presses home; a clearly stronger one closes to the range where its guns decide.
// (A4) Aircraft near (airStep): torpedo and dive bombers make the formation close up, so that every ship's guns cover its neighbours.
// (A5) Retreat (retreatStep): a badly hurt ship under fire leaves the line towards its own side, bounded, and comes back. Only when it can really get
//     away (escapeSeconds), when the line stands without it (lineSpares), and never from a move or breakthrough order. It goes on firing (retreatAim).
// (B) Fleets. Two friendly groups become one formation: carriers in the centre (the biggest ship leads), cruisers and battleships on an inner
//     ring, destroyers and torpedo boats on the outer screen, transports inside behind the centre; the fleet sails at its slowest ship's speed.
//     A split gives every original group back (its own leader, members that still live). Merging merged fleets keeps every original group.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>

namespace tactics {
using u32 = std::uint32_t;

#ifdef TACTICS_PLANTS
bool planted(const char* name);                                             // the offline test breaks one rule on purpose
#else
inline bool planted(const char*) { return false; }
#endif

enum Kind : int { kCarrier, kBattleship, kHeavyCruiser, kLightCruiser, kDestroyer, kTorpedoBoat, kSubmarine, kTransport, kOtherShip, kShoreGun, kBase, kNotShip };
inline const char* kindName(Kind k) {
    static const char* const n[] = {"CV", "BB", "CA", "CL", "DD", "PT", "SS", "AP", "ship", "shore gun", "base", "-"};
    return n[std::clamp(static_cast<int>(k), 0, static_cast<int>(kNotShip))];
}
inline bool isStatic(Kind k) { return k == kShoreGun || k == kBase; }
inline bool isShipKind(Kind k) { return k <= kOtherShip; }

// what a unit can do to a group (per hit of its guns / torpedoes, relative) and what it is worth to sink. Historical order of magnitude:
// a battleship's broadside ~ 3 cruisers ~ 3-4 destroyers' guns; destroyers and PT boats carry torpedoes (their threat is above their guns);
// a carrier's own guns are weak (its planes are threats of their own); a shore battery is a fixed cruiser-size gun; a base ~ a light cruiser.
inline float firepower(Kind k) {
    static const float v[] = {1.5f, 10.0f, 7.0f, 5.5f, 3.5f, 3.0f, 4.0f, 0.3f, 1.0f, 6.0f, 4.0f, 0.0f};
    return v[std::clamp(static_cast<int>(k), 0, static_cast<int>(kNotShip))];
}
inline float worth(Kind k) {
    static const float v[] = {10.0f, 9.0f, 6.5f, 5.5f, 3.5f, 2.0f, 4.0f, 4.5f, 2.0f, 3.0f, 2.5f, 0.0f};
    return v[std::clamp(static_cast<int>(k), 0, static_cast<int>(kNotShip))];
}

struct Settings {
    // (A) target awareness
    float threatWeight = 1.0f, worthWeight = 0.35f;
    float aimBonus = 1.6f;              // x threat when it shoots at one of the group
    float reachSlack = 1.15f;           // a unit threatens inside reach x this
    float engageShare = 1.1f;           // an enemy inside own long range x this may be engaged even when it does not threaten
    float margin = 1.3f, minGain = 1.5f, minScore = 3.0f;      // a switch needs best > max(current x margin, current + minGain) and >= minScore
    float holdSeconds = 20.0f;          // a chosen threat is kept at least this long (no flip-flop)
    float releaseSeconds = 12.0f;       // quiet this long (no threat, out of reach) -> back to the scripted target
    float graceSeconds = 4.0f;          // after a new scripted order, this long before a switch (the script's order is heard first)
    float afterSeconds = 10.0f;         // after going back to the plan: this long before the next threat (a contact on the edge of its reach)
    float awayMaxSeconds = 300.0f, awayRestSeconds = 30.0f;    // longest time away from a plan, then at least this long on it
    float dutyMaxSeconds = 90.0f, dutyRestSeconds = 60.0f;     // the same for a landing, a capture, a convoy or an escort
    int lineShips = 3;                  // from this many ships on a group is a line that keeps its course when
    float lineReachShare = 0.75f;       // so many of its ships reach the enemy already
    // ships that sail together without being one formation of the game (a ring, a screen): one group for reactions
    float companyMetres = 2000.0f;      // from ship to ship
    int huntersMost = 2, reactorsLeast = 2, reactorsShare = 4;       // on one submarine; on another threat: at least so many, else one in reactorsShare
    float huntLeastSeconds = 60.0f;     // a hunt goes on this long at the last known place when the submarine is not seen any more
    float returnNear = 200.0f, returnMaxSeconds = 600.0f;            // back in the company: this near to its place, or after this long (a ring at 10 m/s is hard to catch up)
    // (A2) stand-off
    float standoffMargin = 1500.0f;     // metres outside the larger of defence reach and own reach
    float arriveSlack = 600.0f;         // within standoff + this: the hold begins
    float gatherShare = 0.75f;          // share of members within gatherMetres of the leader
    float gatherMetres = 2500.0f;
    float holdMinSeconds = 15.0f, holdMaxSeconds = 75.0f, airWaitSeconds = 45.0f, bombardMaxSeconds = 150.0f;
    float outrangeMargin = 400.0f;      // own reach beyond the defences' by this: bombard from outside them
    // (A3) ship against ship. Strength = the sum of firepower x health
    float weakShare = 0.6f, evenShare = 0.9f;                  // weaker than weakShare x the enemy: wait; with help from evenShare on: go in
    float strongShare = 1.4f;           // stronger than this x the enemy: close to the deciding range
    float duelMargin = 600.0f;          // metres outside the enemy's reach while waiting
    float runInSeconds = 45.0f;         // the ships start in this long before their bombers are there: a cruiser needs 50 - 100 s to come round (flown)
    float duelArrive = 250.0f;          // this near to that line: the clock of the wait starts
    float duelHoldMinSeconds = 15.0f, duelHoldMaxSeconds = 90.0f;
    // (A4) aircraft
    float airNearMetres = 9000.0f;      // bombers this near (30 km in history x 0.31: radar and lookouts) that come for the group
    float airOverMetres = 4000.0f;      // bombers this near whatever they are ordered to
    float airClearSeconds = 20.0f;      // the sky must be clear this long before the formation opens again
    float closeUp = 0.65f, leastStep = 300.0f;                 // places x this, never nearer than leastStep metres to a neighbour
    // (A5) retreat
    float calmSeconds = 15.0f, leaveMaxSeconds = 150.0f, restMaxSeconds = 120.0f, retreatAgainSeconds = 300.0f;
    float recovered = 0.15f;            // health above the limit by this: fit again
    int retreatsMost = 2;
    float escapeMaxSeconds = 120.0f, escapeTurnSeconds = 20.0f;      // outside every known reach within this, the time to come round included
    int heaviesAway = 1, lightsShare = 3;                      // away from one line at a time: so many heavy ships, one light ship in so many
    // (B) fleets
    float step = 450.0f;                // metres between neighbours (formation distance)
    float speedShare = 0.9f;            // the leader sails at most this x the slowest member's top speed (followers can close up)
};

// ---- (A) target awareness
struct Contact {
    u32 id = 0;
    int side = 0;
    Kind kind = kOtherShip;
    float x = 0, z = 0;                 // map metres (east, north)
    float reach = 0;                    // its gun range, metres (0 = no guns)
    float health = 1;                   // 0 .. 1
    u32 aimsAt = 0;                     // the unit its guns are pointed at (0 = none known)
    bool known = true;                  // the group's side knows where it is
    bool hunts = false;                 // it carries depth charges
    bool barred = false;                // not a choice for this group: not its task, or enough others are on it (mayReact)
};
struct Group {
    std::vector<Contact> members;       // the leader first
    float longRange = 0;                // the longest reach of the group's guns
    int side() const { return members.empty() ? -1 : members[0].side; }
    u32 leader() const { return members.empty() ? 0 : members[0].id; }
};
inline float distance(const Contact& a, const Contact& b) { return std::hypot(a.x - b.x, a.z - b.z); }
inline float nearestMember(const Group& g, const Contact& e) {
    float best = 1e30f;
    for (const Contact& m : g.members) best = std::min(best, distance(m, e));
    return best;
}
// what the enemy can do to the group now: 0 outside its reach
inline float threatOf(const Group& g, const Contact& e, const Settings& s) {
    if (e.reach <= 0.0f || e.health <= 0.0f) return 0.0f;
    const float d = nearestMember(g, e), reach = e.reach * s.reachSlack;
    if (d > reach) return 0.0f;
    const float depth = std::clamp(1.0f - d / reach, 0.0f, 1.0f);
    bool aims = false;
    for (const Contact& m : g.members) aims = aims || (e.aimsAt != 0 && e.aimsAt == m.id);
    float t = firepower(e.kind) * std::max(e.health, 0.2f) * (0.5f + 0.5f * depth);
    if (aims && !planted("noaim")) t *= s.aimBonus;
    return t;
}
// how much the group wants this enemy: -1 = not a choice (unknown, own side, neither threatening nor in reach)
inline float scoreOf(const Group& g, const Contact& e, const Settings& s) {
    if (e.barred || !e.known || e.side == g.side() || e.kind == kNotShip || e.health <= 0.0f) return -1.0f;
    const float d = nearestMember(g, e);
    const bool inReach = d <= g.longRange * s.engageShare;
    const float threat = planted("nearest") ? 0.0f : threatOf(g, e, s);
    if (threat <= 0.0f && !inReach) return -1.0f;
    const float value = worth(e.kind) * (1.15f - 0.15f * std::clamp(e.health, 0.0f, 1.0f));   // a damaged one a little more: finish it
    float sc = threat * s.threatWeight + value * s.worthWeight + (inReach ? 0.5f : 0.0f);
    if (planted("nearest")) sc = 10.0f - d / 1000.0f;                        // plant: the nearest enemy, whatever it is
    return sc;
}
struct Scored { const Contact* contact = nullptr; float score = -1.0f; };
inline Scored bestOf(const Group& g, const std::vector<Contact>& enemies, const Settings& s) {
    Scored b;
    for (const Contact& e : enemies) {
        const float sc = scoreOf(g, e, s);
        if (sc > b.score) b = {&e, sc};
    }
    return b;
}
inline const Contact* find(const std::vector<Contact>& list, u32 id) {
    for (const Contact& c : list) if (c.id == id) return &c;
    return nullptr;
}

// what the group was told to do: the order in its leader's queue
enum PlanKind : int { kNoPlan, kAttackPlan, kMovePlan, kEscortPlan, kIdlePlan };              // move: to a place, a unit or along a path
struct Plan {
    PlanKind kind = kNoPlan;
    u32 order = 0, target = 0;          // the game's order, the unit it names (0 = none)
    float x = 0, z = 0;                 // the place it names
    bool duty = false;                  // a landing, a capture, a convoy or an escort: short absences only
    bool hasGoal = false;               // it goes somewhere: there now (a moving goal does not make a new plan)
    float goalX = 0, goalZ = 0;
};
inline bool samePlan(const Plan& a, const Plan& b) {
    return a.kind == b.kind && a.order == b.order && a.target == b.target && std::hypot(a.x - b.x, a.z - b.z) < 5.0f;
}
// the enemy lies behind a group that goes somewhere (more than 100 degrees off its way): it is leaving or passing by, and is not drawn back
inline bool isBehind(const Plan& p, const Group& g, const Contact& e) {
    if (p.kind != kMovePlan || !p.hasGoal || g.members.empty() || planted("drawnback")) return false;
    const float wx = p.goalX - g.members[0].x, wz = p.goalZ - g.members[0].z, ex = e.x - g.members[0].x, ez = e.z - g.members[0].z;
    const float n = std::hypot(wx, wz) * std::hypot(ex, ez);
    return n > 1.0f && (wx * ex + wz * ez) / n < -0.17f;
}
// A line of ships on its way whose guns reach the enemy already gains nothing by turning at him: it only masks its own guns and crosses its own
// torpedoes. Flown at Savo Island: the Japanese column turned and sank its own flagship. History: Mikawa's column kept its course and fired
inline bool keepsLine(const Plan& p, const Group& g, const Contact& e, const Settings& s) {
    if (p.kind == kAttackPlan || static_cast<int>(g.members.size()) < s.lineShips || planted("breakline")) return false;
    int reach = 0;
    for (const Contact& m : g.members) reach += m.reach > 0.0f && distance(m, e) <= m.reach;
    return static_cast<float>(reach) >= s.lineReachShare * static_cast<float>(g.members.size());
}
// How many ships of the group may point their guns at one enemy. With an attack order all (the order names the target). In a reaction the fire is
// spread, each ship its opposite number, and doubled only when the group outnumbers the enemies in its reach (the fire distribution of both navies)
inline int shootersMost(const Group& g, const std::vector<Contact>& enemies, bool attacks) {
    if (attacks || planted("allonone")) return 1000;
    int own = 0, others = 0;
    for (const Contact& m : g.members) own += m.reach > 0.0f && m.health > 0.0f;
    for (const Contact& e : enemies)
        others += e.known && e.side != g.side() && isShipKind(e.kind) && e.reach > 0.0f && e.health > 0.0f && nearestMember(g, e) <= g.longRange;
    others = std::max(others, 1);
    return std::max((own + others - 1) / others, 1);
}
// A heavy ship is never turned onto a submarine: only destroyers and smaller escorts with depth charges hunt one, two of them at the most, so a
// formation with a heavy ship in it or with more ships stays on its way. Also for the formation code (ng2_formation)
inline bool huntsSubmarine(const Contact& c) {
    return planted("heavyhunts") || (c.hunts && (c.kind == kDestroyer || c.kind == kTorpedoBoat || c.kind == kOtherShip));
}
inline bool mayTurnOnto(const Group& g, const Contact& e, const Settings& s) {
    if (e.kind != kSubmarine) return true;
    if (static_cast<int>(g.members.size()) > s.huntersMost) return false;
    for (const Contact& m : g.members) if (!huntsSubmarine(m)) return false;
    return !g.members.empty();
}
// one group of the game as its neighbours see it
struct Peer {
    Contact c;                          // its leader
    float reach = 0;                    // its longest guns
    int ships = 1;
    bool attacks = false;               // it has an attack order: not part of a company
    bool ready = false;                 // it could react now: led by the computer, may fire and move, not resting, not retreating
    bool hunter = false;                // mayTurnOnto a submarine
    u32 follows = 0;                    // the ship it was told to follow / escort
    u32 chosen = 0;                     // the threat it reacts to now
    Kind chosenKind = kNotShip;
};
// the company of every group: own groups on their way linked from ship to ship, or by a follow order (a ring of 32 single ships is one)
inline std::vector<int> companiesOf(const std::vector<Peer>& peers, const Settings& s) {
    std::vector<int> company(peers.size(), -1);
    int next = 0;
    for (std::size_t i = 0; i < peers.size(); ++i) {
        if (company[i] >= 0) continue;
        std::vector<std::size_t> open = {i};
        company[i] = next;
        while (!open.empty()) {
            const Peer& a = peers[open.back()];
            open.pop_back();
            for (std::size_t k = 0; k < peers.size(); ++k) {
                const Peer& b = peers[k];
                if (company[k] >= 0 || a.c.side != b.c.side || a.attacks || b.attacks) continue;
                if (distance(a.c, b.c) > s.companyMetres && a.follows != b.c.id && b.follows != a.c.id) continue;
                company[k] = next;
                open.push_back(k);
            }
        }
        ++next;
    }
    return company;
}
// May this group react to e? The reactions to one threat are counted over the side. A submarine: two hunters, the nearest ones, and never more than
// half of the screen of a company away at once. Another threat: a quarter of the company (at least two groups); a group alone or with an attack
// order is free. Flown in the Sibuyan Sea: 30 single ships of a ring turned onto one submarine and the ring broke up
inline bool mayReact(const std::vector<Peer>& peers, const std::vector<int>& company, std::size_t self, const Contact& e, const Settings& s) {
    const Peer& me = peers[self];
    const bool isBoat = e.kind == kSubmarine;
    if (isBoat && !me.hunter) return false;
    if (planted("alljoin") || me.chosen == e.id) return true;
    std::vector<int> size(peers.size(), 0), screen(peers.size(), 0), away(peers.size(), 0);     // per company
    int taken = 0;
    for (std::size_t i = 0; i < peers.size(); ++i) {
        const Peer& p = peers[i];
        const auto at = static_cast<std::size_t>(company[i]);
        ++size[at];
        if (p.hunter) screen[at] += p.ships;
        if (p.hunter && p.chosen != 0 && p.chosenKind == kSubmarine) away[at] += p.ships;
        if (p.c.side == me.c.side && p.chosen == e.id) taken += isBoat ? p.ships : 1;
    }
    const int mine = size[static_cast<std::size_t>(company[self])];
    if (!isBoat && (me.attacks || mine < 2)) return true;
    const int most = isBoat ? s.huntersMost : std::max(s.reactorsLeast, (mine + s.reactorsShare - 1) / s.reactorsShare);
    std::vector<std::size_t> nearest;                                          // who could go, the nearest first
    for (std::size_t i = 0; i < peers.size(); ++i) {
        const Peer& p = peers[i];
        if (p.c.side != me.c.side || !p.ready || p.chosen != 0 || (isBoat && !p.hunter)) continue;
        if (i != self && distance(p.c, e) > std::max(e.reach, p.reach) && e.aimsAt != p.c.id) continue;
        nearest.push_back(i);
    }
    std::stable_sort(nearest.begin(), nearest.end(), [&](std::size_t a, std::size_t b) { return distance(peers[a].c, e) < distance(peers[b].c, e); });
    for (const std::size_t i : nearest) {
        const auto at = static_cast<std::size_t>(company[i]);
        const int ships = isBoat ? peers[i].ships : 1;
        if (taken + ships > most) { if (i == self) return false; continue; }
        if (isBoat && size[at] > 1 && (away[at] + ships) * 2 > screen[at] && !planted("emptyscreen")) { if (i == self) return false; continue; }
        if (i == self) return true;
        taken += ships;
        if (isBoat) away[at] += ships;
    }
    return false;
}
// The way back to the place in the company. guide: a neighbour that stayed; along / right: the ship's place seen from it before it left.
// Flown in the Sibuyan Sea: destroyers that hunted for 6 s sailed on alone ahead of the ring, 1 km after 200 s, and were sunk there one by one
struct Place { float x = 0, z = 0; };
struct Homeward { Place aim; float speed = 0; bool isThere = false; };
inline Homeward homeward(const Place& me, const Place& guide, float noseX, float noseZ, float guideSpeed, float along, float right, float topSpeed, const Settings& s) {
    const float ex = guide.x + noseX * along + noseZ * right - me.x, ez = guide.z + noseZ * along - noseX * right - me.z;
    Homeward h;
    h.isThere = std::hypot(ex, ez) <= s.returnNear || planted("strays");
    if (guideSpeed < 1.0f) { h.aim = {me.x + ex, me.z + ez}; h.speed = topSpeed; return h; }
    // the place moves: steer for a point ahead of it, never one behind the ship, and make up or wait for the distance on the way
    const float ahead = ex * noseX + ez * noseZ, side = ex * noseZ - ez * noseX, lead = std::max(guideSpeed * 40.0f, 300.0f), go = std::max(ahead + lead, 600.0f);
    h.aim = {me.x + noseX * go + noseZ * side, me.z + noseZ * go - noseX * side};
    h.speed = std::clamp(guideSpeed * std::hypot(lead, side) / lead + ahead / 40.0f, 0.4f * guideSpeed, std::max(topSpeed, guideSpeed));
    return h;
}
// one group's memory between decisions
struct Pick {
    Plan plan;                          // what the script (or the player) ordered
    u32 scripted = 0;                   // its target
    u32 chosen = 0;                     // the threat the group fights now (0 = none: the plan runs)
    bool gunsOnly = false;              // chosen is only fired at: the group sails on
    float scriptedAt = -1e9f, chosenAt = -1e9f, quietSince = -1.0f, awaySince = -1.0f, restUntil = -1e9f;
};
enum Action { kKeep, kSwitch, kRestore };
struct Decision { Action action = kKeep; u32 target = 0; bool gunsOnly = false; float best = -1, current = -1; const char* why = ""; };
// plan: the order as it stands; when the queue shows our own attack on the threat, the caller passes the plan it replaced (p.plan).
// running: the unit the leader attacks now without an order of the script (the game's own choice of an idle ship), 0 = none.
// mayTurn: the leader may leave its course (a carrier, a transport, a ship told to hold its place may not: its group only fires)
inline Decision decide(Pick& p, const Group& g, const std::vector<Contact>& enemies, const Plan& plan, u32 running, bool mayTurn, float now, const Settings& s) {
    Decision d;
    if (!samePlan(plan, p.plan)) {                                          // somebody gave an order: that is the new plan
        p = Pick{};
        p.plan = plan;
        p.scripted = plan.target;
        p.scriptedAt = now;
    }
    p.plan.hasGoal = plan.hasGoal; p.plan.goalX = plan.goalX; p.plan.goalZ = plan.goalZ;
    const bool attacks = p.plan.kind == kAttackPlan;
    if (!attacks && planted("onlyattack")) { d.why = "no attack order"; return d; }
    // a group on its way leaves it only for an enemy within reach (its or ours, without the slack) or that shoots at it: a flight showed a
    // screen drawn off its course by a cruiser 11 km away that could not reach it
    const auto isEngaged = [&](const Contact& e) {
        if (attacks || planted("overreach")) return true;
        for (const Contact& m : g.members) if (e.aimsAt != 0 && e.aimsAt == m.id) return true;
        return nearestMember(g, e) <= std::max(e.reach, g.longRange);
    };
    // a hunter goes to a submarine or leaves it alone: guns do nothing to a boat below
    const auto isHunted = [&](const Contact& e) { return e.kind != kSubmarine || (mayTurn && mayTurnOnto(g, e, s) && !isBehind(p.plan, g, e)); };
    const auto isChoice = [&](const Contact& e) { return isHunted(e) && isEngaged(e) && (!p.plan.duty || planted("noduty") || threatOf(g, e, s) > 0.0f); };   // on a duty only what can hurt it
    // ships before land: a group on its way turns against ships only
    Scored best;
    for (int pass = attacks ? 1 : 0; pass < 2 && best.score < s.minScore; ++pass)
        for (const Contact& e : enemies) {
            if (pass == 0 && isStatic(e.kind)) continue;
            const float sc = isChoice(e) ? scoreOf(g, e, s) : -1.0f;
            if (sc > best.score) best = {&e, sc};
        }
    d.best = best.score;
    const Contact* scripted = find(enemies, attacks ? p.scripted : running != p.chosen ? running : 0);
    float planScore = scripted ? scoreOf(g, *scripted, s) : -1.0f;
    if (scripted && attacks) planScore = std::max(planScore, worth(scripted->kind) * s.worthWeight);
    const u32 planTarget = scripted ? scripted->id : 0;
    const auto beats = [&](float cur) { return best.contact && best.score >= s.minScore && best.score > std::max(cur * s.margin, cur + s.minGain); };
    const auto take = [&](const char* why) {
        if (p.chosen == 0) p.awaySince = now;
        p.chosen = best.contact->id; p.chosenAt = now; p.quietSince = -1.0f;
        p.gunsOnly = !mayTurn || (!attacks && isStatic(best.contact->kind) && !planted("duelfort")) || isBehind(p.plan, g, *best.contact) ||
                     keepsLine(p.plan, g, *best.contact, s);
        d.action = kSwitch; d.target = p.chosen; d.gunsOnly = p.gunsOnly; d.why = why;
    };
    const auto goBack = [&](const char* why, float rest) {
        d.gunsOnly = p.gunsOnly;
        p.chosen = 0; p.quietSince = p.awaySince = -1.0f; p.gunsOnly = false; p.restUntil = now + rest;
        d.action = kRestore; d.target = p.scripted; d.why = why;
    };
    if (p.chosen == 0) {
        d.current = planScore;
        if (now - p.scriptedAt < s.graceSeconds) { d.why = "grace after a new order"; return d; }
        if (now < p.restUntil) { d.why = "just back on the plan"; return d; }
        if (best.contact && best.contact->id != planTarget && beats(planScore)) take(attacks ? "threat outscores the scripted target" : "threat on the way");
        return d;
    }
    const Contact* chosen = find(enemies, p.chosen);
    const float chosenScore = chosen ? scoreOf(g, *chosen, s) : -1.0f;
    d.current = chosenScore;
    if (!p.gunsOnly && p.plan.kind != kIdlePlan && !planted("forever")) {   // every absence is bounded: the mission needs the plan
        const bool isShort = p.plan.duty || (chosen && chosen->kind == kSubmarine && !planted("longhunt"));       // the screen needs its hunters back
        const float most = isShort ? s.dutyMaxSeconds : s.awayMaxSeconds;
        if (now - p.awaySince >= most) { goBack("long enough away from the plan", isShort ? s.dutyRestSeconds : s.awayRestSeconds); return d; }
    }
    if (!chosen || chosen->health <= 0.0f || chosen->barred) {                              // the threat is gone: the next one, or back to the plan
        if (best.contact && best.contact->id != planTarget && beats(planScore)) { take("threat gone, the next threat"); return d; }
        goBack("threat gone", 0.0f);
        return d;
    }
    // a submarine out of sight is looked for where it was last seen (the captain's search), then given up
    if (chosen->kind == kSubmarine && !chosen->known) {
        if (now - p.chosenAt >= (planted("quickhunt") ? 0.0f : s.huntLeastSeconds)) goBack("the submarine is lost", s.afterSeconds);
        return d;
    }
    if (now - p.chosenAt >= s.holdSeconds || planted("flipflop")) {
        const bool better = planted("flipflop") ? best.score > chosenScore : beats(chosenScore);
        if (best.contact && best.contact->id != p.chosen && better) { take("a bigger threat"); return d; }
    }
    const bool quiet = threatOf(g, *chosen, s) <= 0.0f && nearestMember(g, *chosen) > g.longRange * s.engageShare;
    if (!quiet) { p.quietSince = -1.0f; return d; }
    if (p.quietSince < 0.0f) p.quietSince = now;
    if (now - p.quietSince >= s.releaseSeconds && now - p.chosenAt >= s.holdSeconds) goBack("threat quiet", s.afterSeconds);
    return d;
}
// a plain attack (isAttack) or move order; orderTarget is the target of the order that runs, ours or the script's
inline Decision decide(Pick& p, const Group& g, const std::vector<Contact>& enemies, u32 orderTarget, bool isAttack, float now, const Settings& s) {
    Plan plan;
    plan.kind = isAttack ? kAttackPlan : kMovePlan; plan.order = isAttack ? 2 : 1; plan.target = orderTarget;
    if (p.chosen != 0 && orderTarget == p.chosen) plan = p.plan;
    return decide(p, g, enemies, plan, 0, true, now, s);
}

// ---- (A2) stand-off, then close in stages
enum Stage : int { kFree, kApproach, kHold, kBombard, kClose };
inline const char* stageName(Stage s) { static const char* const n[] = {"free", "approach", "hold", "bombard", "close"}; return n[s]; }
struct StageState { Stage stage = kFree; float since = 0; u32 target = 0; };
struct StageInput {
    u32 target = 0;
    bool targetIsStatic = false;        // a base, airfield, fort or shore gun
    float distance = 0;                 // leader to target, metres
    float ownLongRange = 0;             // the group's longest gun reach
    float defenceReach = 0;             // the longest reach of the live enemy guns on land around the target (0 = none)
    int defencesLive = 0;               // how many of them still shoot
    float gathered = 1;                 // share of the members within gatherMetres of the leader
    bool airPending = false;            // own aircraft are on their way to the target
    float now = 0;
};
struct StageOut { Stage stage = kFree; float minRange = 0; float standoff = 0; };     // minRange: the gun ring keeps at least this (0 = the game's choice)
inline StageOut stageStep(StageState& st, const StageInput& in, const Settings& s) {
    StageOut o;
    // not a defended static target (now): the game's way. The state is kept, so that after a threat the group goes on where it was
    if (!in.targetIsStatic || in.target == 0 || in.defenceReach <= 0.0f || in.ownLongRange <= 0.0f) return o;
    if (in.target != st.target) st = StageState{kApproach, in.now, in.target};
    o.standoff = std::max(in.defenceReach, in.ownLongRange) + s.standoffMargin;
    const float held = in.now - st.since;
    const auto go = [&](Stage next) { st.stage = next; st.since = in.now; };
    switch (st.stage) {
    case kApproach:
        if (in.distance <= o.standoff + s.arriveSlack || planted("nohold")) go(planted("nohold") ? kClose : kHold);
        break;
    case kHold: {
        const bool ready = in.gathered >= s.gatherShare && (!in.airPending || held >= s.airWaitSeconds) && held >= s.holdMinSeconds;
        if (ready || held >= s.holdMaxSeconds) go(kBombard);
        break;
    }
    case kBombard:
        if (in.defencesLive == 0 || held >= s.bombardMaxSeconds) go(kClose);
        break;
    default: break;
    }
    o.stage = st.stage;
    if (st.stage == kApproach || st.stage == kHold) o.minRange = o.standoff;
    else if (st.stage == kBombard) {
        const bool outranges = in.ownLongRange > in.defenceReach + s.outrangeMargin;
        o.minRange = outranges ? std::min(in.defenceReach + s.outrangeMargin * 0.5f + 0.5f * (in.ownLongRange - in.defenceReach - s.outrangeMargin), in.ownLongRange * 0.95f)
                               : in.ownLongRange * 0.9f;
    }
    return o;
}

// ---- (A3) ship against ship
// The part of its gun reach at which a kind decides a fight it is winning. History (x 0.31 in the game, and so are the guns' reaches):
// battleships 15-20 km of 35-40 (Denmark Strait ended at 14-18 km, Surigao Strait 21 km), cruisers 10-14 km of 28 (River Plate, Komandorski),
// destroyers under 8 km by day; by night 3-6 km for everybody, destroyers in to torpedo range (Tassafaronga, Cape Esperance, Vella Gulf)
inline float decidingShare(Kind k, bool night) {
    const float day = k == kBattleship || k == kHeavyCruiser || k == kLightCruiser ? 0.45f : k == kDestroyer ? 0.40f : k == kTorpedoBoat ? 0.30f : 0.60f;
    return night ? day * 0.65f : day;
}
inline float strengthOf(const Contact& c) { return c.reach > 0.0f && c.health > 0.0f ? firepower(c.kind) * std::max(c.health, 0.2f) : 0.0f; }
enum DuelStage : int { kNoDuel, kWait, kPress, kCloseIn };
inline const char* duelName(DuelStage s) { static const char* const n[] = {"free", "stand off", "press home", "close in"}; return n[s]; }
struct DuelState { DuelStage stage = kNoDuel; float since = 0; u32 target = 0; bool waited = false, forAir = false, atLine = false; };
struct DuelInput {
    u32 target = 0;                     // the enemy ship the leader attacks (0 = none)
    Kind leader = kOtherShip;
    float distance = 0, ownReach = 0, enemyReach = 0;                       // enemyReach: the longest of the enemies round the target
    float ownStrength = 0, enemyStrength = 0, helpStrength = 0;            // help: other own groups at the same enemy or near this one
    bool airPending = false;            // own bombers on their way to the enemy that can be there before the wait ends
    bool night = false, duty = false;
    float now = 0;
};
struct DuelOut { DuelStage stage = kNoDuel; float minRange = 0, maxRange = 0; const char* why = ""; };    // the gun ring's range between these (0 = free)
inline DuelOut duelStep(DuelState& st, const DuelInput& in, const Settings& s) {
    DuelOut o;
    if (in.target == 0 || in.ownReach <= 0.0f || in.enemyStrength <= 0.0f) { st.stage = kNoDuel; return o; }
    if (in.target != st.target) {                                           // the wait is once per enemy, and a new enemy near in time is no new wait
        const bool waited = st.waited && in.now - st.since < 120.0f;
        st = DuelState{}; st.target = in.target; st.since = in.now; st.waited = waited;
    }
    const float ratio = in.ownStrength / in.enemyStrength, helped = (in.ownStrength + in.helpStrength) / in.enemyStrength, held = in.now - st.since;
    const auto go = [&](DuelStage next, const char* why) { st.stage = next; st.since = in.now; o.why = why; };
    switch (st.stage) {
    case kNoDuel: {
        if (in.distance > std::max(in.enemyReach, in.ownReach) + s.duelMargin + 1500.0f) break;                                // still far off
        const bool weak = ratio < s.weakShare && helped < s.evenShare && in.enemyReach > in.ownReach * 1.05f;
        const bool air = in.airPending && ratio < s.strongShare && in.distance > in.ownReach * 0.7f;
        if ((weak || air) && !st.waited && !in.duty) { st.waited = true; st.forAir = !weak; st.atLine = false; go(kWait, weak ? "weaker and outranged" : "own bombers on the way"); }
        else if (ratio >= s.strongShare) go(kCloseIn, "stronger");
        break;
    }
    case kWait: {
        const float most = planted("waitforever") ? 1e9f : s.duelHoldMaxSeconds;
        const bool help = helped >= s.evenShare && !in.airPending;
        // the clock of the wait starts at the line: the way there is no wait (a flight showed the whole wait used up while still closing)
        if (!st.atLine && !planted("earlyclock") && in.distance > in.enemyReach + s.duelMargin + s.duelArrive) {
            if (help) go(kPress, st.forAir ? "the bombers are near (or lost)" : "help has come");
            break;
        }
        if (!st.atLine) { st.atLine = true; if (!planted("earlyclock")) { st.since = in.now; break; } }
        if (held >= s.duelHoldMinSeconds && help) go(kPress, st.forAir ? "the bombers are near (or lost)" : "help has come");
        else if (held >= most) go(kPress, "waited long enough");
        break;
    }
    case kPress: if (ratio >= s.strongShare && held >= s.holdSeconds) go(kCloseIn, "stronger now"); break;
    case kCloseIn: if (ratio < 1.0f && held >= s.holdSeconds) go(kPress, "no longer stronger"); break;
    }
    o.stage = st.stage;
    if (st.stage == kWait) o.minRange = (planted("insidereach") ? 0.7f * in.enemyReach : in.enemyReach + s.duelMargin);
    if (st.stage == kCloseIn) o.maxRange = std::max(in.ownReach * decidingShare(in.leader, in.night), 900.0f);
    return o;
}

// ---- (A4) aircraft that come for a group: the formation closes up while they are near
struct Aircraft { u32 id = 0; int side = 0; float x = 0, z = 0; bool drops = false; u32 aimsAt = 0; };   // a squadron; drops: bombs or torpedoes on board
struct AirState { bool alarm = false; float since = -1e9f, seenAt = -1e9f; };
// the change of the alarm: +1 it begins, -1 it ends, 0 as before. nearest: the squadron that matters most (0 = none)
inline int airStep(AirState& st, const Group& g, const std::vector<Aircraft>& air, float now, const Settings& s, u32* nearest = nullptr) {
    float best = 1e30f;
    if (nearest) *nearest = 0;
    for (const Aircraft& a : air) {
        if (a.side == g.side() || (!a.drops && !planted("fighters"))) continue;
        Contact c; c.x = a.x; c.z = a.z;
        const float d = nearestMember(g, c);
        bool ours = false;
        for (const Contact& m : g.members) ours = ours || (a.aimsAt != 0 && a.aimsAt == m.id);
        if (d > (ours ? s.airNearMetres : s.airOverMetres) || d >= best) continue;
        best = d;
        if (nearest) *nearest = a.id;
    }
    if (best < 1e30f) st.seenAt = now;
    const float clear = planted("airflick") ? 0.0f : s.airClearSeconds;
    if (!st.alarm && best < 1e30f) { st.alarm = true; st.since = now; return 1; }
    if (st.alarm && now - st.seenAt > clear) { st.alarm = false; st.since = now; return -1; }
    return 0;
}
// places of a closed-up formation: x closeUp, but no pair (the leader stands at 0, 0) nearer than leastStep; an already tight one stays
struct Slot { u32 id = 0; float right = 0, ahead = 0; };
inline float closeUpShare(const std::vector<Slot>& places, const Settings& s) {
    float least = 1e30f;
    for (std::size_t i = 0; i < places.size(); ++i) {
        least = std::min(least, std::hypot(places[i].right, places[i].ahead));
        for (std::size_t j = i + 1; j < places.size(); ++j) least = std::min(least, std::hypot(places[i].right - places[j].right, places[i].ahead - places[j].ahead));
    }
    if (places.empty() || least >= 1e30f) return 1.0f;
    if (planted("tooclose")) return s.closeUp;
    return least <= s.leastStep ? 1.0f : std::max(s.closeUp, s.leastStep / least);
}

// ---- (A5) retreat of a badly hurt ship
// Below this share of its health a ship leaves the line. Big ships were worth saving and slow to replace; a crippled one (it cannot keep up)
// goes earlier. History: Seydlitz after Jutland, Prince of Wales in the Denmark Strait, Hiei was lost because she could not; destroyers stayed
inline float retreatLimit(Kind k, bool crippled) {
    switch (k) {
    case kCarrier: case kBattleship: return crippled ? 0.50f : 0.35f;
    case kHeavyCruiser: case kLightCruiser: return crippled ? 0.40f : 0.30f;
    case kDestroyer: return crippled ? 0.30f : 0.25f;
    default: return 0.0f;                                                   // boats, transports, submarines: never by this rule
    }
}
enum RetreatStage : int { kInLine, kLeaving, kResting };
struct RetreatState { RetreatStage stage = kInLine; float since = 0, firstAt = 0, calmAt = 0, endedAt = -1e9f; int count = 0; };
struct RetreatInput {
    Kind kind = kOtherShip;
    float health = 1;
    bool crippled = false;
    bool threatened = false;            // inside (almost) the reach of an armed enemy
    bool mayLeave = false;              // led by the computer, not steered by the player, and fit ships of its side stay in the fight
    bool canEscape = false;             // a way free of land out of every reach in time (escapeSeconds)
    bool isSpared = false;              // the line stands without it (lineSpares)
    bool onItsWay = false;              // its group was told to go somewhere: a breakthrough is not left
    float now = 0;
};
enum RetreatMove { kStay, kLeaveLine, kRest, kComeBack };
inline RetreatMove retreatStep(RetreatState& st, const RetreatInput& in, const Settings& s) {
    const float limit = retreatLimit(in.kind, in.crippled);
    const auto go = [&](RetreatStage next) { st.stage = next; st.since = in.now; };
    switch (st.stage) {
    case kInLine:
        if (!in.mayLeave && !planted("lastgoes")) break;
        if (in.health >= limit && !planted("healthygoes")) break;
        if ((!in.canEscape && !planted("noescape")) || (!in.isSpared && !planted("linebreaks")) || (in.onItsWay && !planted("breaksoff"))) break;
        if (!in.threatened || st.count >= s.retreatsMost || in.now - st.endedAt < s.retreatAgainSeconds) break;
        ++st.count; st.firstAt = st.calmAt = in.now;
        go(kLeaving);
        return kLeaveLine;
    default:
        if (in.threatened) st.calmAt = in.now;
        if ((in.now - st.firstAt >= s.leaveMaxSeconds + s.restMaxSeconds && !planted("goneforever")) || in.health >= retreatLimit(in.kind, false) + s.recovered ||
            (st.stage == kResting && in.now - st.since >= s.restMaxSeconds && !planted("goneforever"))) {
            go(kInLine);
            st.endedAt = in.now;
            return kComeBack;
        }
        if (st.stage == kLeaving && in.now - st.calmAt >= s.calmSeconds) { go(kResting); return kRest; }
        if (st.stage == kResting && in.threatened) { go(kLeaving); return kLeaveLine; }
        break;
    }
    return kStay;
}
// where to: away from the threats (the nearer and stronger, the more), leaning towards the nearest own force, until the last one no longer reaches
inline Place retreatPlace(const Contact& ship, const std::vector<Contact>& threats, const Place* home, float turn, float halfMap) {
    float ax = 0, az = 0, need = 3000.0f;
    for (const Contact& e : threats) {
        const float dx = ship.x - e.x, dz = ship.z - e.z, d = std::max(std::hypot(dx, dz), 1.0f), w = strengthOf(e) / d;
        ax += dx / d * w; az += dz / d * w;
        need = std::max(need, e.reach + 1500.0f - d);
    }
    float n = std::hypot(ax, az);
    if (n > 0.0f) { ax /= n; az /= n; }
    if (planted("towards")) { ax = -ax; az = -az; }
    if (home) {
        const float hx = home->x - ship.x, hz = home->z - ship.z, h = std::hypot(hx, hz);
        if (h > 1.0f && ax * hx / h + az * hz / h > -0.5f) { ax += 0.6f * hx / h; az += 0.6f * hz / h; }   // not when home lies behind the enemy
    }
    n = std::max(std::hypot(ax, az), 1e-3f);
    const float c = std::cos(turn), sn = std::sin(turn), ux = (ax * c + az * sn) / n, uz = (az * c - ax * sn) / n, go = std::min(need, 9000.0f);
    return {std::clamp(ship.x + ux * go, -halfMap, halfMap), std::clamp(ship.z + uz * go, -halfMap, halfMap)};
}

// seconds until the ship is outside the reach of every threat on the straight way to the place, at the speed it can still make; 1e9 = not on this way
inline float escapeSeconds(const Contact& ship, const std::vector<Contact>& threats, const Place& to, float speed, const Settings& s) {
    const float wx = to.x - ship.x, wz = to.z - ship.z, way = std::hypot(wx, wz);
    if (speed < 0.5f || way < 1.0f) return 1e9f;
    float clear = 0.0f;                                                      // metres on the way after which the last one no longer reaches
    for (const Contact& e : threats) {
        const float ox = ship.x - e.x, oz = ship.z - e.z, b = (ox * wx + oz * wz) / way, c = ox * ox + oz * oz - e.reach * e.reach, q = b * b - c;
        if (e.reach <= 0.0f || e.health <= 0.0f || q <= 0.0f) continue;      // the way does not touch its circle
        clear = std::max(clear, -b + std::sqrt(q));
    }
    return clear > way ? 1e9f : clear / speed + s.escapeTurnSeconds;
}
inline bool escapes(float seconds, const Settings& s) { return seconds <= s.escapeMaxSeconds; }
inline bool isHeavy(Kind k) { return k == kCarrier || k == kBattleship || k == kHeavyCruiser; }
// may one more ship leave? awayHeavy, awayLight: already away from this line; lights: its cruisers and destroyers, those away and this one included
inline bool lineSpares(Kind k, int awayHeavy, int awayLight, int lights, const Settings& s) {
    return isHeavy(k) ? awayHeavy < s.heaviesAway : (awayLight + 1) * s.lightsShare <= lights;
}
// what a ship on its way out fires at: its target as long as it is there, else the worst enemy in the reach of its guns; 0 = none
inline u32 retreatAim(const Contact& ship, float longRange, const std::vector<Contact>& enemies, u32 last) {
    if (planted("ceasefire")) return 0;
    const Contact* best = nullptr;
    float most = -1.0f;
    for (const Contact& e : enemies) {
        if (!e.known || e.side == ship.side || e.health <= 0.0f || e.kind == kSubmarine || e.kind == kNotShip) continue;
        if (e.id == last) return last;
        const float d = distance(ship, e), w = strengthOf(e) + (e.aimsAt == ship.id ? 5.0f : 0.0f) - d / 5000.0f;
        if (d <= longRange && (!best || w > most)) { best = &e; most = w; }
    }
    return best ? best->id : 0;
}

// ---- (B) fleets: merge, places by class, split
struct Ship { u32 id = 0; Kind kind = kOtherShip; float topSpeed = 0; };
inline int centrePriority(Kind k) {                                         // who leads (stands in the centre)
    switch (k) { case kCarrier: return 6; case kBattleship: return 5; case kHeavyCruiser: return 4; case kLightCruiser: return 3; case kTransport: return 2; default: return 1; }
}
enum Ring { kCentre, kInner, kScreen, kInside };
inline Ring ringOf(Kind k) {
    switch (k) {
    case kCarrier: return kCentre;
    case kBattleship: case kHeavyCruiser: case kLightCruiser: case kOtherShip: return kInner;
    case kDestroyer: case kTorpedoBoat: return kScreen;
    default: return kInside;                                                // transports, submarines on the surface
    }
}
// the leader of a merged fleet: the highest centre priority; a tie keeps `keep` (the leader of the group merged into)
inline u32 pickLeader(const std::vector<Ship>& all, u32 keep) {
    const Ship* best = nullptr;
    for (const Ship& sh : all) if (sh.id == keep) best = &sh;
    for (const Ship& sh : all) if (!best || centrePriority(sh.kind) > centrePriority(best->kind)) best = &sh;
    return best ? best->id : 0;
}
// right / ahead of the leader, metres. Carriers abreast of the leader; the inner ring at 1.6 steps (wider when crowded), starting 45 degrees off
// the bow; the screen at 2.8 steps (wider when crowded) from the bow; transports and the rest in rows behind the centre.
inline std::vector<Slot> slotsByClass(const std::vector<Ship>& all, u32 leader, float step) {
    constexpr float kPi = 3.14159265f;
    std::vector<Slot> out;
    std::vector<const Ship*> centre, inner, screen, inside;
    for (const Ship& sh : all) {
        if (sh.id == leader) continue;
        switch (planted("onering") ? kInner : ringOf(sh.kind)) {
        case kCentre: centre.push_back(&sh); break;
        case kInner: inner.push_back(&sh); break;
        case kScreen: screen.push_back(&sh); break;
        default: inside.push_back(&sh); break;
        }
    }
    out.push_back({leader, 0.0f, 0.0f});
    for (std::size_t i = 0; i < centre.size(); ++i) {                       // +1.2, -1.2, +2.4, -2.4 ... steps abreast
        const float k = static_cast<float>(i / 2 + 1) * 1.2f * step;
        out.push_back({centre[i]->id, (i % 2 == 0 ? k : -k), 0.0f});
    }
    const float centreHalf = centre.empty() ? 0.0f : static_cast<float>((centre.size() + 1) / 2) * 1.2f * step;
    const auto ringOut = [&](const std::vector<const Ship*>& ring, float radius, float first) {
        const std::size_t n = ring.size();
        if (!n) return;
        const float r = std::max(radius, step * static_cast<float>(n) / (2.0f * kPi) * 1.25f);       // neighbours on the ring at least ~1.25 steps apart
        for (std::size_t i = 0; i < n; ++i) {
            const float a = first + 2.0f * kPi * static_cast<float>(i) / static_cast<float>(n);
            out.push_back({ring[i]->id, r * std::sin(a), r * std::cos(a)});
        }
    };
    const float innerR = std::max(1.6f * step, centreHalf + step);
    ringOut(inner, innerR, kPi / 4.0f);
    const float innerMost = inner.empty() ? innerR : std::max(innerR, step * static_cast<float>(inner.size()) / (2.0f * kPi) * 1.25f);
    ringOut(screen, std::max(2.8f * step, innerMost + 1.1f * step), 0.0f);
    // transports (and the rest) inside the inner ring, behind the centre first: the free point of a 0.75-step grid nearest to the place
    // (0, -0.8 step) that keeps 0.65 steps from every place given; when the inside is full, further behind the screen
    const auto isFree = [&](float x, float y) {
        for (const Slot& o : out) if (std::hypot(o.right - x, o.ahead - y) < 0.65f * step) return false;
        return true;
    };
    for (const Ship* sh : inside) {
        float bx = 0, by = 0, bestCost = 1e30f;
        for (int gx = -6; gx <= 6; ++gx)
            for (int gy = -6; gy <= 6; ++gy) {
                const float x = gx * 0.75f * step, y = gy * 0.75f * step;
                if (std::hypot(x, y) > innerR - 0.65f * step || !isFree(x, y)) continue;
                const float cost = std::hypot(x, y + 0.8f * step) + (y > 0.0f ? step : 0.0f);
                if (cost < bestCost) { bestCost = cost; bx = x; by = y; }
            }
        if (bestCost == 1e30f) {                                            // no room inside: a column behind everything
            by = -(std::max(innerMost, 2.8f * step) + 1.6f * step);
            while (!isFree(0.0f, by)) by -= 0.8f * step;
            bx = 0.0f;
        }
        out.push_back({sh->id, bx, by});
    }
    if (planted("lost") && out.size() > 2) out.pop_back();
    return out;
}
inline float fleetSpeed(const std::vector<Ship>& all, const Settings& s) {
    float least = 1e30f;
    for (const Ship& sh : all) if (sh.topSpeed > 0.0f) least = std::min(least, sh.topSpeed);
    return least < 1e30f ? least * (planted("fastest") ? 1.5f : s.speedShare) : 0.0f;
}
// every ship has one place, the leader at (0, 0), no two places nearer than 0.6 steps
inline bool slotsValid(const std::vector<Slot>& slots, const std::vector<Ship>& all, u32 leader, float step, char* why, std::size_t whySize) {
    auto say = [&](const char* text, u32 id) { if (why) std::snprintf(why, whySize, "%s (unit %u)", text, id); return false; };
    if (slots.size() != all.size()) return say("places != ships", static_cast<u32>(slots.size()));
    for (const Ship& sh : all) {
        int n = 0;
        for (const Slot& sl : slots) n += sl.id == sh.id;
        if (n != 1) return say("a ship without exactly one place", sh.id);
    }
    for (const Slot& sl : slots) if (sl.id == leader && (sl.right != 0.0f || sl.ahead != 0.0f)) return say("the leader off the centre", leader);
    for (std::size_t i = 0; i < slots.size(); ++i)
        for (std::size_t j = i + 1; j < slots.size(); ++j)
            if (std::hypot(slots[i].right - slots[j].right, slots[i].ahead - slots[j].ahead) < 0.6f * step) return say("two places too near", slots[j].id);
    return true;
}

// a merged fleet remembers the groups it was made of (each: its leader first, then its members), so that a split gives them back
struct Fleet {
    u32 leader = 0;
    std::vector<std::vector<u32>> originals;
    bool has(u32 id) const { for (const auto& g : originals) for (u32 m : g) if (m == id) return true; return false; }
    std::size_t count() const { std::size_t n = 0; for (const auto& g : originals) n += g.size(); return n; }
};
// a group that was never merged is a fleet of one original group
inline Fleet single(const std::vector<u32>& group) { Fleet f; f.leader = group.empty() ? 0 : group[0]; f.originals.push_back(group); return f; }
// b joins a (a stays the one merged into); the new leader by centre priority (kindOf answers each id's kind)
template <class KindOf> Fleet merge(const Fleet& a, const Fleet& b, KindOf kindOf) {
    Fleet f = a;
    for (const auto& g : b.originals) if (!(planted("dropgroup") && a.originals.size() >= 2)) f.originals.push_back(g);   // plant: a second merge loses the group
    std::vector<Ship> all;
    for (const auto& g : f.originals) for (u32 m : g) all.push_back({m, kindOf(m), 0.0f});
    f.leader = pickLeader(all, a.leader);
    return f;
}
// the original groups that still have a living member; a dead original leader passes the lead to its first living member
template <class Alive> std::vector<std::vector<u32>> split(const Fleet& f, Alive alive) {
    std::vector<std::vector<u32>> out;
    for (const auto& g : f.originals) {
        std::vector<u32> live;
        for (u32 m : g) if (alive(m)) live.push_back(m);
        if (!live.empty()) out.push_back(live);
        if (planted("onegroup") && out.size() > 1) { out[0].insert(out[0].end(), out.back().begin(), out.back().end()); out.pop_back(); }
    }
    return out;
}
// an order given to one ship of a fleet: who must get it so that the whole fleet follows it (the leader; the others keep their places)
inline u32 orderReceiver(const Fleet& f, u32 orderedShip) {
    if (planted("noprop")) return orderedShip;
    return f.has(orderedShip) ? f.leader : orderedShip;
}
// two friendly groups that should sail as one (auto merge, [fleet] auto_merge): leaders near, the same order target (or both none)
struct GroupView { u32 leader = 0; int side = 0; float x = 0, z = 0; u32 orderTarget = 0; bool hasPlayer = false; };
inline bool shouldAutoMerge(const GroupView& a, const GroupView& b, float within) {
    if (a.leader == b.leader || a.side != b.side || a.hasPlayer || b.hasPlayer) return false;
    if (a.orderTarget != b.orderTarget) return false;
    return std::hypot(a.x - b.x, a.z - b.z) <= within;
}
}  // namespace tactics
