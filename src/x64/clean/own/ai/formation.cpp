// formation.cpp - how the members of a group keep together: who follows, who is left behind, where the ships stand, and the way around danger.
#include "commands.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "judgement.h"
#include "../exe/addresses.h"

namespace game::ai {

// ---- keeping together
void releaseStragglers(Command* command) {
    Group* group = command->group.get();
    if (group->mayMerge == 0) return;
    const auto straggler = [&]() -> Unit* {                                  // the followers only: the walk starts at the second node, as the exe
        for (auto* node = group->firstNode()->next.get(); node != group->members.head.get(); node = node->next.get()) {
            const Vec3& lead = leaderPoint(group);                          // first the leader's place, then the member's: both may be brought up to date
            const float distance = squareOfDistance(positionOf(node->value.get()), lead);
            const float most = tuning().leaveDistance;                      // asked per member, as A10EC0 (the tuning object is made on first use)
            if (distance > most * most) return node->value.get();
        }
        return nullptr;
    };
    while (Unit* unit = static_cast<u32>(group->members.count) > 1 ? straggler() : nullptr) removeMember(group, unit, true);   // unsigned count test (jbe)
}
template <class Use> static void forFollowers(const Group* group, Use use) { // everybody but the leader
    const Unit* leader = group->leader();
    for (Ref<Unit> unit : group->members) if (unit.get() != leader) use(unit.get());
}
void followLeader(Command* command) {                                       // as the exe: nothing below two members; the walk starts at the second node
    const Group* group = command->group.get();
    if (static_cast<u32>(group->members.count) <= 1) return;
    for (auto* node = group->firstNode()->next.get(); node != group->members.head.get(); node = node->next.get()) {
        Unit* unit = node->value.get();
        if (isShip(unit)) joinFormation(unit, group->firstNode()->value.get());           // the leader read again: the first node
        else if (isKind(unit, kSquadron) && !sendHomeWhenEmpty(static_cast<Squadron*>(unit))) sendTo(unit, &leaderPoint(group));
    }
}

// ---- places in a formation of ships
static void sendPlaces(Unit* leader, const Formation* formation) {
    FormationMessage message;
    fillMessage(&message, formation);
    sendFormation(leader, &message);
    release(message.offsets.get());
    release(message.members.get());
}
static Formation* shipFormation(const Group* group) {                        // null when no ship leads or nobody has joined it yet
    // as A11070 / A11690: front() of the list, the leader read twice; guard: an empty group has none
    return frontMember(group) && isShip(frontMember(group)) ? formationOf(frontMember(group)) : nullptr;
}
template <class NextPlace> static void placeShips(const Group* group, Formation* formation, NextPlace next) {         // next() = right and ahead of the leader, metres
    setFormationShape(formation, 0);
    forFollowers(group, [&](const Unit* unit) {
        FormationPlace* place = isShip(unit) ? placeInFormation(formation, unit) : nullptr;
        if (!place) return;
        const Point at = next();
        place->right = at.x;
        place->ahead = at.y;
    });
    sendPlaces(group->leader(), formation);
}

// Places around the leader, in steps of Formation_UnitDist; whoever comes later stands further out. More ships than places stand further behind.
constexpr Point kBlock[] = {{1, 0}, {-1, 0}, {0, -1}, {1, -1}, {-1, -1}, {0, 1}, {1, 1}, {-1, 1}, {2, 0}, {-2, 0}, {2, -1}, {-2, -1}, {2, 1}, {-2, 1},
    {0, -2}, {1, -2}, {-1, -2}, {2, -2}, {-2, -2}, {0, 2}, {1, 2}, {-1, 2}, {2, 2}, {-2, 2}};
static Point blockPlace(s32 number) {
    constexpr s32 places = static_cast<s32>(std::size(kBlock)), columns = 5;
    if (number < places) return kBlock[number];
    const s32 behind = number - places;
    return {static_cast<float>(behind % columns - 2), static_cast<float>(-3 - behind / columns)};
}
void standInBlock(Command* command) {
    const Group* group = command->group.get();
    Formation* formation = shipFormation(group);
    if (!formation) return;
    const float step = tuning().formationDistance;
    s32 number = 0;
    placeShips(group, formation, [&] { const Point at = blockPlace(number++); return Point{at.x * step, at.y * step}; });
}

// ---- directions
static s32 enemyOf(const Group* group) { return group->side == 0 ? 1 : 0; }
template <class Danger> static Vec3* mostDangerousWay(const Command* command, Vec3* best, Danger danger) {
    constexpr float reach = 750.0f, step = kPi / 6.0f;
    const s32 enemy = enemyOf(command->group.get());
    float most = -1e10f;
    // Each step rounds to float, leaving one last sample just short of a full turn.
    for (float angle = 0.0f; angle < 2.0f * kPi; angle += step) {
        const Vec3 way{static_cast<float>(std::sin(double{angle})) * reach, 0.0f, static_cast<float>(std::cos(double{angle})) * reach};
        const Vec3& from = leaderPoint(command->group.get());
        const float found = danger(Vec3{from.x + way.x, from.y, from.z + way.z}, enemy);
        if (found > most) {
            *best = way;
            most = found;
        }
    }
    return best;
}
static Vec3* writeWayToDanger(const Command* command, Vec3* out) { return mostDangerousWay(command, out, dangerAt); }
static Vec3* writeWayToStrongerEnemy(const Command* command, Vec3* out) { return mostDangerousWay(command, out, netDangerAt); }
Vec3 wayToStrongerEnemy(const Command* command) {
    Vec3 way{};
    return *writeWayToStrongerEnemy(command, &way);
}

// ---- the wedge
static Point unitOf(const Point& way) {
    const float length = std::sqrt(way.x * way.x + way.y * way.y);
    return length > 1e-5f ? Point{way.x / length, way.y / length} : Point{way.x * 1e5f, way.y * 1e5f};
}
static Point turned(const Point& way, float angle) {
    const float c = std::cos(angle), s = std::sin(angle);
    return {c * way.x + s * way.y, c * way.y - s * way.x};
}
struct Wedge {                                                               // row 1 has three places, every row two more: to one side, then to the other
    Point ahead, aside;
    s32 row = 1, number = 0;
    Point next() {
        const float forward = static_cast<float>(row);
        Point at{ahead.x * forward, ahead.y * forward};
        const s32 other = number - row;
        const float steps = static_cast<float>(other > 0 ? other : number), sign = other > 0 ? -1.0f : 1.0f;
        at.x += steps * (sign * aside.x - ahead.x);
        at.y += steps * (sign * aside.y - ahead.y);
        if (++number > 2 * row) {
            ++row;
            number = 0;
        }
        return {-at.x, -at.y};
    }
};
void standInWedge(Command* command) {
    const Group* group = command->group.get();
    Formation* formation = shipFormation(group);
    if (!formation) return;
    // The game takes east and HEIGHT of the way to the danger, not east and north. So only its east part counts; kept, because the battles are tuned with it.
    Vec3 direction{};
    const Point way{writeWayToDanger(command, &direction)->x, 0.0f};
    const Vec3 nose = noseOf(frontMember(group));
    const float heading = std::atan2(nose.x, nose.z), step = tuning().formationDistance;
    Point ahead = unitOf(turned(way, -heading)), aside = unitOf(turned(way, -heading + kPi / 2.0f));
    if (way.x == 0.0f) {                                                     // danger exactly in the north: the game sends all ships to the place of the leader
        ahead = {0.0f, 1.0f};
        aside = {1.0f, 0.0f};
    }
    if (aside.y < 0.0f) aside = {-aside.x, -aside.y};
    Wedge wedge{{ahead.x * step, ahead.y * step}, {aside.x * step, aside.y * step}};
    placeShips(group, formation, [&] { return wedge.next(); });
}

// ---- transports
static const Headquarters* nearestForeignHeadquarters(const Group* group, float reach) {
    const Unit* best = nullptr;
    float least = reach * reach;
    for (const Unit* unit : chainOf(kAllHeadquarters)) {
        if (unit->side == group->side) continue;
        const float square = squareOfDistance(positionOf(unit), leaderPoint(group));
        if (square >= least) continue;
        least = square;
        best = unit;
    }
    return static_cast<const Headquarters*>(best);
}
static const Headquarters* landingGoal(const Group* group, const Group* target) {
    if (!target) return nearestForeignHeadquarters(group, tuning().closeAttackCollect);
    for (Ref<Unit> unit : target->members) if (isKind(unit.get(), kHeadquarters)) return static_cast<const Headquarters*>(unit.get());
    return nullptr;
}
static void sendIntoCircle(Unit* ship, const Headquarters* goal) {           // to where it enters the inner three quarters of the circle
    const Vec3 centre = positionOf(goal), from = positionOf(ship);
    const float way = mapDistance(from, centre), inner = 0.75f * static_cast<float>(goal->captureRadius);
    if (way <= inner) return;
    const Vec3 place{centre.x + (from.x - centre.x) / way * inner, centre.y, centre.z + (from.z - centre.z) / way * inner};
    sendTo(ship, &place);
}
static void tell(Unit* unit, s32 kind, u32 table, Receivers receivers) {
    UnitMessage message;
    beginMessage(&message, kind);
    message.table = table;
    message.unknown04 = 1;
    message.unitId = 0;
    message.isFromGuest = message.unknown1C = 0;
    sendMessage(unit, &message, receivers);
}
void landTroops(Command* command, const Group* target) {
    const Group* group = command->group.get();
    const Headquarters* goal = nullptr;
    bool hasLooked = false;
    for (Ref<Unit> member : group->members) {
        if (!isShip(member.get()) || !carriesTroops(static_cast<Ship*>(member.get()))) continue;
        if (canLandHere(static_cast<Ship*>(member.get()))) {
            tell(member.get(), kLandMessage, ::game::exe::vtable::LandMessage, kHost);
            continue;
        }
        if (!hasLooked) goal = landingGoal(group, target);
        hasLooked = true;
        if (goal) sendIntoCircle(member.get(), goal);
    }
}
void sellFinished(Unit* unit) { tell(unit, kSellMessage, ::game::exe::vtable::SellMessage, kEverybody); }

// ---- attacks
static void allowTorpedoesOfShips(Command* command) {
    for (Ref<Unit> unit : command->group->members) if (isShip(unit.get())) allowTorpedoes(static_cast<Ship*>(unit.get())->weaponSwitches.get());
}

// ---- the route: the straight way in equal parts; at the end of each part it may swing to the side by 0.3 of the whole way, to where the danger is least
constexpr s32 kMostBends = 16;
static Vec3 safestOf(const Vec3& middle, const Vec3& aside, s32 enemy) {
    const Vec3 places[] = {middle, {middle.x + aside.x, middle.y + aside.y, middle.z + aside.z}, {middle.x - aside.x, middle.y - aside.y, middle.z - aside.z}};
    Vec3 best = middle;
    float least = 1e10f;
    for (const Vec3& place : places) {
        const float danger = dangerAt(place, enemy);
        if (danger >= least) continue;
        least = danger;
        best = place;
    }
    return best;
}
static void planRoute(Route* route, const Group* group, const Vec3& goal, Path* path) {
    const s32 parts = std::min(route->attemptsLeft, kMostBends);
    const Vec3 from = leaderPoint(group), way{goal.x - from.x, goal.y - from.y, goal.z - from.z};
    const Vec3 aside{-0.3f * way.z, 0.3f * way.y, 0.3f * way.x};
    --route->attemptsLeft;
    for (s32 i = 1; i < parts; ++i) {
        const float share = static_cast<float>(i) / static_cast<float>(parts);
        const Vec3 bend = safestOf({from.x + way.x * share, from.y + way.y * share, from.z + way.z * share}, aside, enemyOf(group));
        addPoint(path, &bend);
    }
    addPoint(path, &goal);
    route->isRunning = 1;
}
void runRoute(Route* route, const Group* group, const Vec3* goal) {
    Unit* leader = frontMember(group);                                        // A14DD0: front(); guard: an empty group goes nowhere
    if (!leader || !isMobile(leader)) return;
    Path* path = pathOf(leader);
    if (!path || !takesPoints(path) || route->attemptsLeft < 1) return sendTo(leader, goal);
    if (!isUnderWay(path)) route->isRunning = 0;
    if (route->isRunning != 0 && pointsLeft(path) <= 0) return;
    if (isUnderWay(path)) {                                                  // an older way: stop first, plan at the next tick
        giveOrder(leader, ::game::exe::var::ai::stopOrder, Target{});
        route->isRunning = 0;
    } else planRoute(route, group, *goal, path);
}

namespace {
x32::Rep rows[] = {
    {0xA10EC0, "ai_rules", "releaseStragglers", GAME_MEMBER(releaseStragglers)},
    {0xA11F70, "ai_rules", "nonControlTick", GAME_MEMBER(releaseStragglers)},
    {0xA10DC0, "ai_rules", "followLeader", GAME_MEMBER(followLeader)},
    {0xA11070, "ai_rules", "standInBlock", GAME_MEMBER(standInBlock)},
    {0xA11690, "ai_rules", "standInWedge", GAME_MEMBER(standInWedge)},
    {0xA113D0, "ai_rules", "wayToDanger", GAME_MEMBER(writeWayToDanger)},
    {0xA11530, "ai_rules", "wayToStrongerEnemy", GAME_MEMBER(writeWayToStrongerEnemy)},
    {0xA11AF0, "ai_rules", "allowTorpedoesOfShips", GAME_MEMBER(allowTorpedoesOfShips)},
    {0xA11B80, "ai_rules", "landTroops", GAME_MEMBER(landTroops)},
    {0xA14DD0, "ai_rules", "runRoute", GAME_MEMBER(runRoute)},
};
extern "C" const x32::Fn k3a_00A11530 = GAME_MEMBER(writeWayToStrongerEnemy); extern "C" void k3_00A11530(x32::Cpu& c) { k3a_00A11530(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
