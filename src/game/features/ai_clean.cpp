// ai_clean.cpp - [ai_clean]: our readable AI (modules/ai/clean) in place of the older copies. This file reads the game's objects into plain structures, asks the
// library and writes the answer back. CHUA THU in game; test: entry_x64/tests/world/ai_clean32.cpp.
//   [ai_clean]
//   avoid=0      ships and planes keep off land, coast and avoid zones         0 = the older copies, 1 = the library (the same for every key)
//   pilot=0      what a pilot does next in an attack run, a rocket run or a dogfight
//   formation=0  planes in a squadron: keep apart, hold the place, catch up (ai_clean_flight.cpp)
//   clocks=0     clocks of paths and strafing runs (ai_clean_flight.cpp)
//   target=0     which ship a gun picks (modules/ai64/adapter32/gun_choice.cpp)
#include "ai_clean.h"
#include <cstring>
#include <vector>
#include "../../modules/ai64/adapter32/ai64_api.h"
#include "../../modules/ai/clean/pilot.h"

namespace ultra::aiclean {
namespace {
using namespace ai::objects;
using ai::Corner; using ai::Segment;
using Point = ai::Vec2;
Switch g_avoid{"avoid", false}, g_pilot{"pilot", false};

// ---- the game's objects as the library wants them
template <class T, int N> class SmallList {                                  // memory from the heap only when it grows long
    T first[N];
    std::vector<T> rest;
    int count = 0;
public:
    void add(const T& v) {
        if (count == N) rest.assign(first, first + N);
        if (count < N) first[count] = v; else rest.push_back(v);
        ++count;
    }
    const T* data() const { return count <= N ? first : rest.data(); }
    int size() const { return count; }
};
ai::TerrainGrid gridOf(const AvoidLayer* l) { return {l->origin, l->cell, l->heightScale, l->size, l->cells, static_cast<uint32_t>(l->cellsEnd - l->cells)}; }
struct CoastCopy {
    SmallList<Segment, 256> segments;
    CoastNode* first;
    explicit CoastCopy(const CoastList* list) : first(list->first) { for (const CoastNode* n = first; n != nullptr; n = n->next()) segments.add(n->segment); }
    operator ai::Coast() const { return {segments.data(), segments.size()}; }
    CoastNode* node(int index) const {                                       // -1 = none
        CoastNode* n = index < 0 ? nullptr : first;
        while (index-- > 0) n = n->next();
        return n;
    }
};
struct ZoneCopy {
    SmallList<Corner, 64> corners;
    const AvoidZone* zone;
    explicit ZoneCopy(const AvoidZone* z) : zone(z) { for (int i = 0; i < z->count; ++i) corners.add(*z->corners[i]); }
    operator ai::Zone() const { return {corners.data(), corners.size(), zone->low, zone->high}; }
};

// ---- land, coast and avoid zones
volatile long g_terrainCalls, g_cellCalls, g_coastCalls, g_hitCalls, g_turnCalls, g_roomCalls, g_insideCalls, g_boundaryCalls, g_wayCalls, g_sideCalls, g_slideCalls;
float __fastcall terrainHeight(AvoidLayer* layer, int, float x, float z) {
    InterlockedIncrement(&g_terrainCalls);
    return ai::terrainHeight(gridOf(layer), {x, z});
}
Point* __fastcall cellAt(AvoidLayer* layer, int, Point* out, float x, float z) {
    InterlockedIncrement(&g_cellCalls);
    *out = ai::cellAt(gridOf(layer), {x, z});
    return out;
}
float __fastcall distanceToCoast(CoastList* list, int, const Point* p) {
    InterlockedIncrement(&g_coastCalls);
    return ai::distanceToCoast(CoastCopy(list), *p);
}
CoastNode* __fastcall firstCoastHit(CoastList* list, int, const Point* from, const Point* to, Point* hit) {
    InterlockedIncrement(&g_hitCalls);
    const CoastCopy coast(list);
    Point at = *hit;
    const int index = ai::firstCoastHit(coast, *from, *to, at);
    *hit = at;
    return coast.node(index);
}
CoastNode* __fastcall limitTurn(CoastList* list, int, const Point* ship, float radius, float now, float* wanted) {
    InterlockedIncrement(&g_turnCalls);
    const CoastCopy coast(list);
    return coast.node(ai::limitTurn(coast, *ship, radius, now, *wanted));
}
float __fastcall turnRoom(CoastList* list, int, const Point* p, float radius, const Point* direction1, const Point* direction2, uint32_t, uint32_t) {
    InterlockedIncrement(&g_roomCalls);
    return ai::turnRoom(CoastCopy(list), *p, radius, *direction1, *direction2);
}
uint32_t __fastcall isInside(AvoidZone* zone, int, const Point* p) {
    InterlockedIncrement(&g_insideCalls);
    return ai::contains(ZoneCopy(zone), *p);
}
void __fastcall nearestBoundary(AvoidZone* zone, int, const Point* p, Point* point, Segment* edge, uint8_t* atCorner, float outside) {
    InterlockedIncrement(&g_boundaryCalls);
    ai::BoundaryPoint found;
    if (!ai::nearestBoundary(ZoneCopy(zone), *p, outside, found)) return;
    *point = found.point;
    *edge = found.edge;
    *atCorner = found.atCorner;
}
float __fastcall distanceToWay(AvoidZone* zone, int, const Point* from, const Point* to) {
    InterlockedIncrement(&g_wayCalls);
    return ai::distance(ZoneCopy(zone), Segment{*from, *to});
}
float __fastcall zoneSide(AvoidZone* zone, int, const Point* p, float margin, Point* direction) {
    InterlockedIncrement(&g_sideCalls);
    const ai::ZoneSide side = ai::zoneSide(ZoneCopy(zone), *p, margin);
    *direction = side.direction;
    return side.distance;
}
struct SlideOut { Point tangent; uint8_t isUsed; };
SlideOut* __fastcall slideAlong(AvoidZone* zone, int, SlideOut* out, const Point* p, float margin) {
    InterlockedIncrement(&g_slideCalls);
    const ai::Slide slide = ai::slideAlong(ZoneCopy(zone), *p, margin);
    out->isUsed = slide.used;
    if (slide.used) out->tangent = slide.tangent;
    return out;      // 41B81A goes on with it
}

// ---- pilots
volatile long g_strafeCalls, g_rocketCalls, g_dogfightCalls;
ai::FireOrder orderOf(const PilotTask* task) { return static_cast<ai::FireOrder>(task->orders->weapons); }
template <int N> int phaseNow(const PilotTask* task, void* const (&phases)[N]) {      // N = none of them
    int i = 0;
    while (i < N && task->phase != phases[i]) ++i;
    return i;
}
template <class Task> void nextAttackPhase(Task* task, bool hasTarget) {
    void* const phases[] = {task->travel, task->follow, task->prepare, &task->approach, &task->aim, &task->breakAway, task->run};      // in the order of AttackPhase
    const int now = phaseNow(task, phases);
    const ApproachPhase& approach = task->approach;
    ai::AttackFacts f{};
    f.now = static_cast<ai::AttackPhase>(now);
    f.order = orderOf(task);
    f.commanded = task->commanded != 0;
    f.hasTarget = hasTarget;
    f.leads = task->plane->wingman == 0;
    f.inPosition = f.now == ai::AttackPhase::kApproach && approach.isArmed != 0 && ai::runCanStart(approach.distance, approach.aim->performance->cruiseSpeed, approach.aim->gunRange);
    f.breakAwayDone = task->breakAway.isDone != 0;
    f.aimDone = task->aim.hasShot != 0 || task->aim.chanceGone != 0;
    const int next = static_cast<int>(ai::nextAttackPhase(f));
    if (next != now) enterPhase(task, phases[next]);
}
void __fastcall strafeRule(StrafeTask* task, int, float) {
    InterlockedIncrement(&g_strafeCalls);
    nextAttackPhase(task, task->orderedTarget != 0 || task->foundTarget != 0);
}
void __fastcall rocketRule(RocketTask* task, int, float) {
    InterlockedIncrement(&g_rocketCalls);
    nextAttackPhase(task, task->foundTarget != 0);
}
void __fastcall dogfightRule(DogfightTask* task, int, float) {
    InterlockedIncrement(&g_dogfightCalls);
    void* const phases[] = {task->travel, task->follow, task->prepare, &task->avoidTurn, &task->maneuver, task->chase, &task->evasionA, &task->evasionB};      // in the order of DogfightPhase
    Maneuver* const maneuver = &task->maneuver;
    ai::DogfightFacts f{};
    f.now = static_cast<ai::DogfightPhase>(phaseNow(task, phases));
    f.order = orderOf(task);
    f.commanded = task->commanded != 0;
    f.hasTarget = task->foundTarget != 0;
    f.leads = task->plane->wingman == 0;
    f.turnThreatened = task->avoidTurn.isThreatened != 0;
    f.turnDone = task->avoidTurn.time > task->avoidTurn.duration;
    f.maneuverDone = f.now == ai::DogfightPhase::kManeuver && ai::maneuverDone(maneuver->aim->closeness, maneuver->aim->errorX, maneuver->aim->errorY);
    f.evasionTimeA = task->evasionA.left;
    f.evasionTimeB = task->evasionB.left;
    f.collisionAhead = ai::looksAhead(f) && collisionAhead(task);
    const ai::DogfightStep step = ai::nextDogfightStep(f);
    void* next = step.next == f.now ? static_cast<void*>(task->phase) : phases[static_cast<int>(step.next)];
    switch (step.start) {
    case ai::DogfightStart::kNothing: break;
    case ai::DogfightStart::kEngage: engage(task); return;
    case ai::DogfightStart::kFreshManeuver: maneuver->chosen = 0; maneuver->timer = 0.0f; break;
    case ai::DogfightStart::kDrawManeuver: drawManeuver(maneuver); break;
    case ai::DogfightStart::kDrawManeuverOrShoot: drawManeuverOrShoot(maneuver); break;
    case ai::DogfightStart::kDrawEvasion: next = drawEvasion(task); break;
    }
    if (next != task->phase) enterPhase(task, next);
}

// ---- installing
#define ROW(VA, FUNCTION, BYTES, GROUP, CALLS) {VA, #FUNCTION, reinterpret_cast<const void*>(&FUNCTION), BYTES, &GROUP, &CALLS}
const Row kRows[] = {
    ROW(::game::exe::fn::planes::groundForPilots, terrainHeight, 8, g_avoid, g_terrainCalls),
    ROW(::game::exe::fn::ai::BSP_AvoidZoneLayer_WorldToCell, cellAt, 12, g_avoid, g_cellCalls),
    ROW(::game::exe::fn::ai::BSP_AvoidZoneSegmentList_PointDistance, distanceToCoast, 4, g_avoid, g_coastCalls),
    ROW(::game::exe::fn::ai::BSP_AvoidZoneSegmentList_NearestHit, firstCoastHit, 12, g_avoid, g_hitCalls),
    ROW(::game::exe::fn::shipAi::refreshZones, limitTurn, 16, g_avoid, g_turnCalls),
    ROW(::game::exe::fn::ai::BSP_AvoidZone_SelectedEndpointClearance_00415D70, turnRoom, 24, g_avoid, g_roomCalls),
    ROW(::game::exe::fn::ai::BSP_AvoidZone_ContainsPoint, isInside, 4, g_avoid, g_insideCalls),
    ROW(::game::exe::fn::ai::BSP_AvoidZone_ClosestOffsetBoundaryPoint, nearestBoundary, 20, g_avoid, g_boundaryCalls),
    ROW(::game::exe::fn::ai::BSP_AvoidZone_MinSegmentBoundaryDistance, distanceToWay, 8, g_avoid, g_wayCalls),
    ROW(::game::exe::fn::ai::BSP_AvoidZone_DistanceAndBoundaryDirection, zoneSide, 12, g_avoid, g_sideCalls),
    ROW(::game::exe::fn::ai::BSP_AvoidZone_SlackTangent, slideAlong, 12, g_avoid, g_slideCalls),
    ROW(::game::exe::fn::ai::BSP_BotTaskStrafe_StateRule, strafeRule, 4, g_pilot, g_strafeCalls),
    ROW(::game::exe::fn::weapons::BSP_BotTaskRocket_Rule, rocketRule, 4, g_pilot, g_rocketCalls),
    ROW(::game::exe::fn::ai::BSP_BotTaskDogfight_UpdateTransitions_Provisiona, dogfightRule, 4, g_pilot, g_dogfightCalls),
};
template <class F> void forEachRow(F f) {
    for (const Row& r : kRows) f(r);
    const Rows flight = FlightRows();
    for (int i = 0; i < flight.count; ++i) f(flight.row[i]);
}
void report(CompStats& s) {
    char line[900] = "";
    int n = 0;
    forEachRow([&](const Row& r) {
        s.calls += static_cast<unsigned long>(*r.calls);
        if (*r.calls != 0 && n < static_cast<int>(sizeof line) - 60) n += snprintf(line + n, sizeof line - static_cast<size_t>(n), " %s=%lu", r.name, static_cast<unsigned long>(*r.calls));
    });
    s.mode = "own";
    Log("ai_clean calls:%s", line);
}
}  // namespace

bool replaceOlderCopy(uintptr_t va, const char* name, const void* function, unsigned stackBytes, volatile long* calls) {
    uintptr_t known = 0;
    const char* const owner = HookOwner(va, &known);
    const auto* const code = reinterpret_cast<const uint8_t*>(va);
    int32_t way;
    std::memcpy(&way, code + 1, 4);
    if (owner == nullptr || code[0] != 0xE9 || va + 5 + static_cast<uintptr_t>(way) != known) { Log("ai_clean: %s left alone, %s", name, owner != nullptr ? "its jump was changed" : "no older copy there"); return false; }
    const void* const target = HookKeepThunk(va, 6, stackBytes, 0xFF, function);      // some callers count on ecx, edx and the xmm registers
    return target != nullptr && HookRetarget(name, va, target, calls);
}
void Install() {
    ai64::InstallSwitch();                                                   // [ai_clean] target
    bool any = false;
    for (Switch* s : {&g_avoid, &g_pilot, &g_formation, &g_clocks}) any |= s->on = IniInt("ai_clean", s->key, 0) != 0;
    if (!any) return;
    int count = 0;
    forEachRow([&count](const Row& r) { if (r.group->on) count += replaceOlderCopy(r.va, r.name, r.function, r.stackBytes, r.calls); });
    CompRegister("ai_clean", "own", &report);
    Log("ai_clean: avoid=%d pilot=%d formation=%d clocks=%d, %d functions on - CHUA THU", g_avoid.on, g_pilot.on, g_formation.on, g_clocks.on, count);
}
}  // namespace ultra::aiclean
