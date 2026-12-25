// attack_ctl_torpedo_run.cpp - attack_ctl step 3 (docs/proposals/attack_ctl.md, tools/attack_ctl/sim.py NewTorpedo): our torpedo run.
// It stands round the torpedo task's tick (9D4850). For a plane whose class is in attack_ctl_table.h (kTorpedoRows), with attack_ctl=1,
// a torpedo on board and a target, while the task is in one of its attack states (attack run, aim, prepare) the tick does what the exe's
// does (approach update, move-to ranges, transition rule, the tail) but runs our run instead of the state's own tick:
//   - aim at the torpedo intercept point: the ship's position (its target) moved on by its velocity (from successive ticks) x (range /
//     torpedo speed + 1 s);
//   - no pop-up: hold the height at the start of the run, descend on the class slope gammaD to the drop height hDrop, reaching it 300 m
//     before the far edge rHi of the release window; power / brakes toward the drop speed vDrop;
//   - over land (the pilots' ground map under the plane, 2 s and 5 s ahead) at least kLandClearance above the ground, and no release;
//   - release when level (|pitch| < 0.08), height <= hDrop + 5, the range to the intercept point inside [rLo, rHi] and the heading error
//     under 3 degrees; then the task goes away (its go-away state); past the window (range under rLo - kOverrun) it goes away with the
//     torpedo kept.
// The torpedo stays unguided: only the plane's flight and the release moment are ours. Every other plane, state and attack_ctl=0 run the
// row beside ours (the exe's tick as the build has it).
#include <cmath>
#include <mutex>
#include <unordered_map>
#include "attack_ctl_rows.h"
#include "attack_ctl_table.h"
#include "own/shared/attack_trace.h"
#include "own/shared/mission_end.h"
#include "own/shared/game.h"
#include "own/shared/owners.h"
#include "own/shared/exe_frame.h"
#include "units.h"   // game::ai::Game::world (+19CCh)

namespace ai_attack_ctl_torpedo_run {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;

struct PlaneClass { u8 unknown00[0x70]; u32 id; };                                    // 70 the class number (vehicleclasses.lua)
static_assert(offsetof(PlaneClass, id) == 0x70);
struct Squadron { u8 unknown000[0x34C]; u32 ground; };                                // 34C the pilots' ground heights (planes::groundForPilots)
static_assert(offsetof(Squadron, ground) == 0x34C);
struct Plane {
    u8 unknown00[0xC8]; u8 worldFresh; u8 unknownC9[0x33]; float x, y, z;              // C8 0 = the world matrix is stale; FC, 100, 104
    u8 unknown108[0x430]; Ref<PlaneClass> cls;                                         // 538 the plane class
    u8 unknown53C[0x1F0]; u8 stores[4];                                                // 72C an object with a table: slot 14 (the exe's tail test)
    u8 unknown730[0x2A4]; Ref<Squadron> squadron;                                      // 9D4
    u8 unknown9D8[0x144]; float speed;                                                 // B1C m/s
    u8 unknownB20[0x144]; float pitch; float roll; float heading;                      // C64 (nose down < 0), C68, C6C (direction (sin, cos) in (x, z))
};
static_assert(offsetof(Plane, worldFresh) == 0xC8 && offsetof(Plane, x) == 0xFC && offsetof(Plane, z) == 0x104 && offsetof(Plane, cls) == 0x538);
static_assert(offsetof(Plane, stores) == 0x72C && offsetof(Plane, squadron) == 0x9D4 && offsetof(Plane, speed) == 0xB1C);
static_assert(offsetof(Plane, pitch) == 0xC64 && offsetof(Plane, heading) == 0xC6C);
struct Target { u8 unknown00[0xC8]; u8 worldFresh; u8 unknownC9[0x33]; float x, y, z; };   // the ship the run is against
static_assert(offsetof(Target, worldFresh) == 0xC8 && offsetof(Target, x) == 0xFC && offsetof(Target, z) == 0x104);
struct Steering {
    u8 unknown000[0x278]; float throttle; u8 throttleSet; u8 unknown27D[0x2B]; float brake; u8 brakeSet; u8 unknown2AD[0xF];   // 278, 27C, 2A8, 2AC
    float pitch; float heading; u8 unknown2C4[8]; s32 headingMode; s32 pitchMode;                                            // 2BC, 2C0, 2CC, 2D0
};
static_assert(offsetof(Steering, throttle) == 0x278 && offsetof(Steering, throttleSet) == 0x27C && offsetof(Steering, brake) == 0x2A8);
static_assert(offsetof(Steering, brakeSet) == 0x2AC && offsetof(Steering, pitch) == 0x2BC && offsetof(Steering, heading) == 0x2C0);
static_assert(offsetof(Steering, headingMode) == 0x2CC && offsetof(Steering, pitchMode) == 0x2D0);
struct Approach {                                                                      // BotApproachTorpedo, inside the task at 3F8
    u32 table; Ref<Plane> plane; u8 unknown08[0x10]; Ref<Steering> steering; u32 controls;   // 4, 18, 1C
    u8 unknown20[0xC]; s32 rounds;                                                     // 2C drops pending: the exe's aim state sets it, the tail drops (0 otherwise)
    u8 unknown30[0x44]; float range74, range78, rangeFar, rangeNear;                    // 74, 78, 7C, 80 (the move-to ranges)
    u8 unknown84[0x20]; s32 phase;                                                     // A4 (the task shows it at 2E4)
    u8 unknownA8[0x24]; Ref<Target> target;                                            // CC the ship of the target reference
    u8 unknownD0[0x64]; float rangeChoice;                                             // 134 under kNearChoice: the near range
    u8 unknown138[0x14];
};
static_assert(offsetof(Approach, plane) == 4 && offsetof(Approach, steering) == 0x18 && offsetof(Approach, controls) == 0x1C);
static_assert(offsetof(Approach, rounds) == 0x2C && offsetof(Approach, range74) == 0x74 && offsetof(Approach, rangeNear) == 0x80);
static_assert(offsetof(Approach, phase) == 0xA4 && offsetof(Approach, target) == 0xCC && offsetof(Approach, rangeChoice) == 0x134);
static_assert(sizeof(Approach) == 0x14C);
struct TorpedoTask {                                                                   // BotTaskTorpedo (9D3050)
    u8 unknown000[0x268]; float groundBlend; u8 unknown26C[0x78];                      // 268 the pilot's ground: 0 its avoid-zone map, 1 the world's
    s32 phaseShown; u8 unknown2E8[0x28]; u32 state;                                    // 2E4, 310 the state that runs now (its address)
    u8 unknown314[0xE4]; Approach approach;                                            // 3F8
    u8 moveTo[0x3C]; u8 unknown580[0x134];                                             // 544 moveto
    u8 attackRun[0x24]; u8 goAway[0x38]; u8 aim[0x30]; u8 prepare[4];                  // 6B4 attackrun, 6D8 goaway, 710 aim, 740 prepare
};
static_assert(offsetof(TorpedoTask, groundBlend) == 0x268);
static_assert(offsetof(TorpedoTask, phaseShown) == 0x2E4 && offsetof(TorpedoTask, state) == 0x310 && offsetof(TorpedoTask, approach) == 0x3F8);
static_assert(offsetof(TorpedoTask, moveTo) == 0x544 && offsetof(TorpedoTask, attackRun) == 0x6B4 && offsetof(TorpedoTask, goAway) == 0x6D8);
static_assert(offsetof(TorpedoTask, aim) == 0x710 && offsetof(TorpedoTask, prepare) == 0x740);

constexpr char kModule[] = "ai_attack_ctl_torpedo_run";   // the module of our row (the row beside it is another module's)
constexpr int kTickSlot = 3, kStoresSlot = 14;                  // table slots: a state's tick (+C); the stores' test of the tail (+38)
constexpr s32 kPhaseNone = 255;                                  // the exe's tick writes it before the approach update
constexpr double kNearChoice = 15.0;                             // the exe's 15 (CF3F20): rangeChoice under it takes the near range
constexpr double kPi = 3.141592653589793, kTorpedoSpeedDefault = 51.444, kLeadExtraSeconds = 1.0;
constexpr double kSettle = 300.0, kHeightGainSeconds = 3.0, kDiveSlack = 0.05, kClimbMost = 0.1, kClimbOverLand = 0.3;
constexpr double kLevel = 0.08, kDropSlack = 5.0, kHeadingMost = 3.0 * kPi / 180.0, kOverrun = 100.0;
constexpr double kLandClearance = 80.0, kLandAbove = 1.0, kAheadNear = 2.0, kAheadFar = 5.0, kDampSeconds = 0.8;
constexpr double kAboveSlope = 20.0, kCatchUp = 0.2, kSeaGuard = 10.0;
constexpr float kGroundMap = 0.0f, kGroundWorld = 1.0f;
constexpr s32 kAvoidGround = 1, kAvoidVehicles = 2;                              // the task's avoid flags (+2E4 from approach+A4): 1 ground, 2 vehicles, 4 gunfire
constexpr float kPowerFull = 1.0f, kPowerLow = 0.2f, kBrakeOn = 0.6f, kSpeedSlack = 3.0f;
constexpr s32 kModeSet = 2;

const attack_ctl::TorpedoRow* rowOf(const Plane* plane) {
    static const bool on = x32::rep_on("attack_ctl");
    const PlaneClass* cls = plane ? plane->cls.get() : nullptr;
    if (!on || !cls) return nullptr;
    for (const auto& row : attack_ctl::kTorpedoRows) if (row.cls == cls->id) return &row;
    return nullptr;
}
bool attacking(const TorpedoTask* task, u32 state) {
    return state == addressOf(task->attackRun) || state == addressOf(task->aim) || state == addressOf(task->prepare);
}
// a torpedo on board (the plane's stores). Not approach->rounds: that is the exe's count of drops it has decided and not yet made, 0
// through the whole run (flights ATK_B20 / ATK_B23: rounds=0 on every torpedo sample), so B20.0-B20.3 never ran our torpedo run
bool aboard(const Approach* approach) {
    return approach->plane.get() && call<s32>(fn::other::BSP_Unit_CountRemainingOrdnanceRounds, approach->plane) > 0;
}
template <class T> T* fresh(T* thing) {
    if (thing->worldFresh == 0) call(fn::entity::refreshWorld, thing);
    return thing;
}
struct Memo { float time, x, z, vx, vz, h0; };
std::mutex memoLock;
std::unordered_map<const TorpedoTask*, Memo>& memos() { static std::unordered_map<const TorpedoTask*, Memo> m; return m; }
const ::game::mission_end::Registered kMissionEnd("torpedo run", nullptr, +[] {
    std::lock_guard<std::mutex> hold(memoLock);
    memos().clear();
});

struct GroundAsk { Vec3 point; float ground; };                             // planes::groundHeight's point and answer, on the game's stack

// the highest ground of the world under the plane and kAheadNear / kAheadFar seconds ahead. Not the pilots' map (groundForPilots,
// the avoid-zone layer, bilinear and spread out around islands): ATK_B24c, the REF scene's ships off Midway, read 62-76 m above
// the sea from it over open water, so every Kate / PBY run held 80 m over that "land", never came down and never released
double groundAhead(const Plane* plane, double sea) {
    const ai::Game* const theGame = owners::game<Ref<ai::Game>>().get();
    void* const world = theGame ? theGame->world.get() : nullptr;
    if (!world) return sea;
    double most = sea;
    for (double ahead : {0.0, kAheadNear, kAheadFar}) {
        const double reach = plane->speed * ahead;
        ExeFrame frame(16);                                     // the point and the answer on the game's stack (host locals have no game address)
        const u32 at = cpu().esp;
        GroundAsk& ask = frameWord<GroundAsk>(at, 0);                   // the frame just made: the point, then the answer
        ask.point = Vec3{float(plane->x + reach * std::sin(plane->heading)), float(plane->y), float(plane->z + reach * std::cos(plane->heading))};
        ask.ground = float(sea);
        if (call<bool>(fn::planes::groundHeight, world, {at, at + u32(offsetof(GroundAsk, ground))})) most = std::fmax(most, double(ask.ground));
    }
    return most;
}

// one tick of our run; returns false when the task should go away (released, or past the window)
bool runTick(TorpedoTask* task, const attack_ctl::TorpedoRow& row) {
    Approach* approach = &task->approach;               // the game's object inside the task
    Plane* plane = fresh(approach->plane.get());
    Target* ship = fresh(approach->target.get());
    const float now = global<float>(::game::exe::var::gameTime);
    Memo memo;
    {
        std::lock_guard<std::mutex> hold(memoLock);
        auto& all = memos();
        if (all.size() > 4096) all.clear();
        const auto it = all.find(task);
        const bool first = it == all.end() || now < it->second.time || now - it->second.time > 1.0f;
        memo = first ? Memo{now, ship->x, ship->z, 0.0f, 0.0f, plane->y - ship->y} : it->second;
        const float dt = now - memo.time;
        if (!first && dt > 0.05f) {
            memo.vx = (ship->x - memo.x) / dt;
            memo.vz = (ship->z - memo.z) / dt;
            memo.time = now; memo.x = ship->x; memo.z = ship->z;
        }
        all[task] = memo;
    }
    const double v = plane->speed, height = double(plane->y) - ship->y;
    double torpedoSpeed = callFloat(fn::weapons::BSP_WeaponController_TorpedoRunValue, plane);
    if (!(torpedoSpeed > 1.0)) torpedoSpeed = kTorpedoSpeedDefault;
    const double toShip = std::hypot(ship->x - plane->x, ship->z - plane->z);
    const double lead = toShip / torpedoSpeed + kLeadExtraSeconds;
    const double aimX = ship->x + memo.vx * lead, aimZ = ship->z + memo.vz * lead;
    const double range = std::hypot(aimX - plane->x, aimZ - plane->z);
    double bearing = std::atan2(aimX - plane->x, aimZ - plane->z);                    // 0 = along z, clockwise, as the plane's heading
    const double headingError = std::remainder(bearing - plane->heading, 2.0 * kPi);
    if (bearing < 0.0) bearing += 2.0 * kPi;
    // the height to hold: the start height, the slope down to hDrop, at least kLandClearance over land
    const double start = double(row.rHi) + kSettle, slope = std::tan(double(row.gammaD));
    double wanted = std::fmin(row.hDrop + std::fmax(range - start, 0.0) * slope, double(memo.h0));
    const bool onSlope = range > start && wanted < memo.h0;
    const double ground = groundAhead(plane, ship->y);
    const bool land = ground > ship->y + kLandAbove;
    if (land) wanted = std::fmax(wanted, ground - ship->y + kLandClearance);
    // the pilot's own ground avoidance (99F1C0) keeps the plane a margin over its avoid-zone map, which is spread around islands and
    // reads 60-80 m over open water off the REF scene's targets (ATK_B27b: a PBY held 90 m from 1400 to 750 m against our full nose-down
    // command, a Kate 86 m in ATK_B26b); over water it takes the world's ground for the run (the blend the pilot already has), over land
    // its map as before
    task->groundBlend = land ? kGroundMap : kGroundWorld;
    // the height error less what the climb / sink now will make of it within kDampSeconds: without it the flying boats (H6K, H8K) swung
    // +-15 m about the drop height with a ~6 s period (ATK_B24c) and were never low and level inside the window at the same time
    const double coming = v * std::sin(double(plane->pitch)) * kDampSeconds;
    double pitch = (onSlope ? -double(row.gammaD) : 0.0) + (wanted - height - coming) / std::fmax(v * kHeightGainSeconds, 1.0);
    // high above the slope (the run begins where the exe's approach hands over, ATK_B27b PBY 261 m at 2.7 km on a 0.07 slope) it may
    // descend at kCatchUp to come down onto it
    const double steepest = height - wanted > kAboveSlope ? std::fmax(double(row.gammaD) + kDiveSlack, kCatchUp) : double(row.gammaD) + kDiveSlack;
    pitch = std::fmin(std::fmax(pitch, -steepest), land ? kClimbOverLand : kClimbMost);
    const float vDrop = row.vDrop * attack_ctl::kSpeedScale;
    Steering* steering = approach->steering.get();
    steering->heading = float(bearing);
    steering->headingMode = kModeSet;
    steering->pitch = float(pitch);
    steering->pitchMode = kModeSet;
    steering->throttle = plane->speed < vDrop ? kPowerFull : kPowerLow;
    steering->throttleSet = 1;
    steering->brake = plane->speed > vDrop + kSpeedSlack ? kBrakeOn : 0.0f;
    steering->brakeSet = 1;
    const float pitchTarget = callFloat(fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, steering);
    const float heading = callFloat(fn::ai::BSP_BotTask_CommandedHeading, steering);
    call(fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, approach->controls, {heading, pitchTarget});
    const bool level = std::fabs(plane->pitch) < kLevel, low = height <= row.hDrop + kDropSlack;
    const bool inWindow = range >= row.rLo && range <= row.rHi, aimed = std::fabs(headingError) < kHeadingMost;
    // on the final run (level at the drop height toward the window) the pilot does not climb over its own target: its vehicle avoidance
    // (99C8B0, avoid flag 2) lifted an H8K from 49 to 60 m between 600 and 330 m out (ATK_B28b) against our nose-down command, so it was
    // never low inside the window; terrain avoidance stays, gunfire's is the state's (the exe's aim state clears it in the last 2 s)
    if (range < start) approach->phase &= ~kAvoidVehicles;
    // nor holds its ground margin over the sea there: the margin grows with the plane (99F1C0: size, dive, roll; an 8.6 s climb reach at
    // the flying boats' pitch rate) and held an H6K at 35-58 m, over its 34 m drop height, from 540 m out with our nose-down command
    // (ATK_B29b). Over land, or under kSeaGuard m, the pilot's ground avoidance stays on
    if (range < start && !land && height > kSeaGuard) approach->phase &= ~kAvoidGround;
    const bool release = level && low && inWindow && aimed && !land && aboard(approach);
    const bool past = range < row.rLo - kOverrun;
    if (attack_trace::listener)
        attack_trace::listener->event(reinterpret_cast<uintptr_t>(plane), "event=gate gate=torp class=%u height=%.9g range=%.9g wanted=%.9g pitch_cmd=%.9g speed=%.9g heading_error=%.9g ship_v=%.9g ground=%.9g test.level=%d test.low=%d test.window=%d test.aimed=%d land=%d release=%d past=%d",
            row.cls, height, range, wanted, pitch, v, headingError, std::hypot(memo.vx, memo.vz), ground - ship->y, level, low, inWindow, aimed, land, release, past);
    if (release) {
        call<s32>(fn::planes::releaseOrdnance, plane);
    }
    if (release || past) {
        task->groundBlend = kGroundMap;
        std::lock_guard<std::mutex> hold(memoLock);
        memos().erase(task);
        return false;
    }
    return true;
}

// 9D4850 the torpedo task's tick
void torpedoTaskTick(TorpedoTask* self, float seconds) {
    static const x32::Fn beside = attack_ctl::rowBeside(fn::weapons::BSP_BotTaskTorpedo_TickArm, kModule);
    Approach* approach = &self->approach;               // the game's object inside the task
    const attack_ctl::TorpedoRow* row = rowOf(approach->plane.get());
    if (!row || !attacking(self, self->state) || !aboard(approach) || !approach->target.get()) {
        if (row) self->groundBlend = kGroundMap;               // out of our run the pilot keeps its map (BotTask_Construct: 0)
        attack_ctl::callRow(beside, self, {seconds});
        return;
    }
    // as the exe's tick: the approach, the move-to ranges, the transition rule
    approach->phase = kPhaseNone;
    call(fn::weapons::BSP_BotApproachTorpedo_Update, approach, {seconds});
    const float rangeTo = float(double(approach->range78) + approach->range74);
    const float rangeOut = kNearChoice > approach->rangeChoice ? approach->rangeNear : approach->rangeFar;
    call(fn::other::BSP_BotStateMoveTo_SetRanges, self->moveTo, {rangeTo, rangeTo, rangeOut});
    call(fn::weapons::BSP_BotTaskTorpedo_TransitionRule, self, {seconds});
    // the state's own tick, then our run over it while the task attacks: the exe's attack-run / aim ticks also set what the pilot under
    // the commands uses (the controls' gain, the cruise height, the command flags; ATK_B26b: without them a Kate held 86 m, the avoid
    // layer's 76 m + 10, against our full nose-down command, and a flying boat climbed from 32 to 60 m near the ship); our heading,
    // pitch, power and release are written after it and win
    callVirtual(x32::gp<u32>(self->state), kTickSlot, {seconds});
    if (attacking(self, self->state) && aboard(approach) && approach->target.get()) {
        if (!runTick(self, *row)) call(fn::network::BotTaskTorpedo_SetState, self, {addressOf(self->goAway)});
    } else {
        self->groundBlend = kGroundMap;                         // out of our run the pilot keeps its map (BotTask_Construct: 0)
    }
    // the exe's tail: a task that still has rounds to drop outside its attack states drops one
    self->phaseShown = approach->phase;
    Plane* plane = approach->plane.get();
    if (approach->rounds > 0 && plane && callVirtual<bool>(plane->stores, kStoresSlot) && !attacking(self, self->state)) {
        call<s32>(fn::planes::releaseOrdnance, plane);
        --approach->rounds;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BotTaskTorpedo_TickArm), "ai_attack_ctl_torpedo_run", "torpedoTaskTick", GAME_MEMBER(torpedoTaskTick)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace ai_attack_ctl_torpedo_run
