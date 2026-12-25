// hydro.cpp - the water and the ship: buoyancy, drag, flooding and lean (water forces), the dive of a submarine, the engine and the rudder.
// One module for what was three ways before (the translation, own/motion.cpp motion_ships, BSP_Source modules/physics [shipphys]).
//
//   force function of a controller (slot 0 of its table), void thiscall(HullBody*, float seconds), once per fixed step of a ship:
//     0x9329C0  waterForces           every ship: per element of the hull buoyancy and drag, then the water in the hull, then lean and wave roll
//     0x937440  torpedoBoatForces     leans into its turn, then waterForces
//     0x936DC0  submarineForces       waterForces, then the dive towards the depth of its level
//     0x937630  landingShipForces     waterForces, or held still while it lands its troops
//   0x92D300  drive(HullBody*, float speed wanted, float seconds)      the engine: the speed along the hull goes towards the one wanted
//   0x92E8C0  applySteering(HullBody*, float rudder wanted, float seconds)   the rudder follows the helm, the ship turns at the rate its class allows
//
// Heel laws and wave roll: heel.cpp. Turn loss ([turnloss] enabled=1, off unless set): a ship that turns hard aims at a lower speed (turn_loss.h).
// Engine by displacement and shaft power ([realism] accel_power=1, off unless set): drive follows accel_power.h instead of the class's two fixed rates.
// Sinking ([sinking] physics=1, off unless set, needs [heel] model=1): the water in the hull no longer turns the ship by its weight where it came in
// (the game's flood torque, still stored for whoever reads it); sinking.h says the list and trim it gives, the crew counter-floods and pumps, and at
// death the ship's fate (even, capsize, bow or stern first) is decided once; heel2 stands the hull at that pose and a flooded ship loses speed in drive.
// A submarine under water keeps the game's flood torque (its dive owns the pitch there).
// Precision: plain float; the exe computes in x87 (24 or 53 bits). Proof: tests/ships/hydro_test.cpp against the exe, within a small tolerance.
#include "own/shared/mission_end.h"
#include "hydro.h"
#include "leak_curve.h"
#include "../shared/geometry.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "site_types.h"
#include "turn_loss.h"
#include "yaw_law.h"
#include "accel_power_table.h"
#include "../shared/owners.h"
#include "repair_orders.h"
#include <cstdio>
#include <cstring>
#ifdef _MSC_VER
#include <share.h>   // _SH_DENYNO; on Linux compat_gcc.h has it
#endif

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void Log(const char*, ...); }

namespace ships::hydro {
namespace {
template <class T> u32 logId(const T* ship) { return addressOf(ship); }   // the ship in the log lines: its game address
constexpr u32 kBodyHeld = 4;                                                 // body flag: held by its owner (no water forces)
constexpr float kBoatMass = 100.0f;                                          // lighter than this: a boat (planes on the water, square depth power)
constexpr float kWaterWeight = 10.0f;                                        // force per unit of water in the hull (and per tonne in the drag)
constexpr float kRudderSpeed = 0.5f;                                         // per second
constexpr float kTurnChange = 2.0f;                                          // radians per second per second: how fast the turn rate follows
constexpr float kBoatMostPitch = 0.2617994f;                                 // 15 degrees: a torpedo boat is pushed back beyond this nose up or down
constexpr float kBoatPitchSpring = 10.0f;
constexpr float kSlowSpeed = 3.0f;                                           // m/s: below it a ship that is too fast stops with twice its acceleration

void setSpeed(Body* body, const Vec3& v) { thiscall<void, ::game::exe::fn::physics::setSpeed>(body, &v); }
void setSpin(Body* body, const Vec3& v) { thiscall<void, ::game::exe::fn::physics::setSpin>(body, &v); }
void addForce(Body* body, const Vec3& v) { thiscall<void, ::game::exe::fn::physics::addForce>(body, &v); }
void addTorque(Body* body, const Vec3& v) { thiscall<void, ::game::exe::fn::physics::addTorque>(body, &v); }
float healthOf(Ship* ship) { return thiscall<float, ::game::exe::fn::entity::health>(ship); }
float towards(float now, float wanted, float step) {                        // math::stepTowards 0x42AC60
    if (step > std::fabs(now - wanted)) return wanted;
    return wanted > now ? now + step : now - step;
}
template <class T> T* rowsOf(const Ref<T>& first, const Ref<T>& end, s32& count) { count = first ? static_cast<s32>(end.get() - first.get()) : 0; return first.get(); }

// ---- the water in the hull (0x74F930 and 0x74F2E0). Returns the torque of its weight
Vec3 flood(Ship* ship, float seconds) {
    auto& leaks = curveOf(&ship->leaks);
    float* const rate = leaks.leak;
    float* const water = leaks.water;
    float rateSum = 0.0f, total = 0.0f;
    for (s32 i = 0; i < leaks.count; ++i) {
        if (0.001f > rate[i]) rate[i] = 0.0f;                                // a leak this small has closed
        rateSum += rate[i];
        water[i] += std::min(rate[i], leaks.mostPerSecond) * seconds;
    }
    for (s32 i = 0; i < leaks.count; ++i) total += water[i];
    if (total > 0.0f && !ship->isDead) {                                     // the hull holds only so much: the more damaged, the more
        const float room = (1.0f - healthOf(ship)) * settings().floodedShare * leaks.displacement / total;
        if (1.0f > room) {
            for (s32 i = 0; i < leaks.count; ++i) { water[i] *= room; rate[i] = 0.0f; }
            total *= room;
        }
    }
    leaks.waterSum = total;
    leaks.leakSum = rateSum;
    leaks.hasWater = total > 0.01f;
    Vec3 torque{};
    if (leaks.count == 0) return torque;
    const Matrix& m = ship->matrix();
    const Vec3* const places = leaks.places;
    for (s32 i = 0; i < leaks.count; ++i) {                                  // the weight of the water where it came in, turned with the ship
        const Vec3& p = places[i];
        const float x = m.up[0] * p.y + m.right[0] * p.x + m.forward[0] * p.z, z = m.right[2] * p.x + m.up[2] * p.y + m.forward[2] * p.z;
        torque.x += water[i] * z * kWaterWeight;
        torque.z -= water[i] * x * kWaterWeight;
    }
    return torque;
}

// ---- [sinking] physics=1: the water of the game (leaks.cpp) as list, trim and fate (sinking.h). State per ship
constexpr s32 kMostZones = 64;                                               // leaks.cpp makes 6; more than this: the game's own flood torque
struct SinkingState {
    sinking::Attitude now, atDeath;                                          // of the last step, and of the step the ship died
    sinking::Fate fate;
    float deadSeconds;                                                       // game seconds since its death
    s32 unitKind;
    bool wasDead;
    float traceAt, counterSum, pumpSum;                                      // fix2010 [sinking] trace=1: next line (game s), counter-flood / pumps so far
};
ShipMemory<SinkingState> sinkingStates;
bool sinkingIsOn() { return sinkingSettings().isOn && heelLaw().isOn; }
SinkingState& sinkingStateOf(HullBody* controller, Ship* ship) {
    bool isNew;
    SinkingState& state = sinkingStates.of(controller, ship, simulationStep(), isNew);
    if (isNew) {                                                             // dead before we saw it (a slot taken again): it goes down the game's way
        state = {};
        state.unitKind = kindOf(ship);
        state.wasDead = ship->isDead != 0;
        state.fate = state.wasDead ? sinking::kEven : sinking::kAfloat;
    }
    return state;
}
// one step after flood(): damage control on the water, then the pose the water gives. False: the game's own flood torque for this ship
bool sinkingPoseOf(HullBody* controller, Ship* ship, const BuildingClass& kind, bool isSub, float seconds, sinking::Pose& pose) {
    LeakCurve& leaks = curveOf(&ship->leaks);
    if (leaks.count < 0 || leaks.count > kMostZones || (leaks.count > 0 && !leaks.water)) return false;
    const sinking::Settings& s = sinkingSettings();
    SinkingState& state = sinkingStateOf(controller, ship);
    const s32 count = leaks.count;
    float side[kMostZones], along[kMostZones];
    sinking::layoutOf(count, kind.length, side, along);
    const sinking::Hull hull{leaks.displacement, settings().floodedShare * leaks.displacement, kind.length, kind.width, sinkingKindOf(state.unitKind, isSub, kind.length)};
    const bool isDead = ship->isDead != 0;
    if (!isDead && kind.canRepair && count > 0) {                            // the crew against the list: counter-flooding and pumps
        const float crewSpeed = waterCrewSpeed(ship);
        const float room = (1.0f - healthOf(ship)) * settings().floodedShare * leaks.displacement - leaks.waterSum;   // what the game's cap by health still allows
        const sinking::Control c = sinking::damageControl(hull, leaks.water, side, along, count, room, crewSpeed, seconds, s);
        state.counterSum += c.added; state.pumpSum += c.pumped;
        if (c.added > 0.0f || c.pumped > 0.0f) {                             // the sums as flood() keeps them
            float total = 0.0f;
            for (s32 i = 0; i < count; ++i) total += leaks.water[i];
            leaks.waterSum = total;
            leaks.hasWater = total > 0.01f;
        }
    }
    state.now = sinking::attitudeOf(hull, leaks.water, side, along, count, s, !isDead);
    if (isDead && !state.wasDead) {                                          // dies now: its way down is decided once, from how it lies
        state.atDeath = sinking::attitudeOf(hull, leaks.water, side, along, count, s, true);   // as it lay alive (list held below capsize), the attitude the fate rule is tested on
        state.fate = sinking::fateOf(state.atDeath, s.kinds[hull.kind]);
        state.deadSeconds = 0.0f;
        ultra::Log("sinking: ship %08X dies: list %.1f trim %.1f share %.2f -> %s", logId(ship), state.atDeath.list / sinking::kDegree, state.atDeath.trim / sinking::kDegree,
                   state.atDeath.share, sinking::kFateNames[state.fate]);
    }
    state.wasDead = isDead;
    if (isDead) state.deadSeconds += seconds;
    pose = sinking::poseOf(isDead, state.fate, state.now, state.atDeath, state.deadSeconds, s);   // fix2010: dead kEven no longer follows the rising water
    // fix2010 (23.12): [sinking] trace=1 (off by default): one line per ship with water every 5 game s, for the SINK flights (list toward the hit,
    // trim, the crew's counter-flooding, the fate and pose of the dead)
    static const bool trace = ultra::IniInt("sinking", "trace", 0) != 0;
    if (trace && state.now.water > 0.0f) {
        state.traceAt -= seconds;
        if (state.traceAt <= 0.0f) {
            state.traceAt = 5.0f;
            float l = 0.0f, r = 0.0f;
            for (s32 i = 0; i < count; ++i) (side[i] < 0.0f ? l : r) += leaks.water[i] > 0.0f ? leaks.water[i] : 0.0f;
            ultra::Log("sinking trace: ship %08X kind %d %s list %.1f trim %.1f pose %.1f/%.1f share %.2f water L %.0f R %.0f counter %.0f pumped %.0f capsize at %.0f%s%s", logId(ship),
                       static_cast<int>(hull.kind), isDead ? "DEAD" : "alive", state.now.list / sinking::kDegree, state.now.trim / sinking::kDegree, pose.list / sinking::kDegree, pose.trim / sinking::kDegree, state.now.share, l, r,
                       state.counterSum, state.pumpSum, s.kinds[hull.kind].capsizeDegrees, isDead ? " fate " : "", isDead ? sinking::kFateNames[state.fate] : "");
        }
    }
    return true;
}
float sinkingSpeedFactor(HullBody* controller, Ship* ship) { return sinkingStateOf(controller, ship).now.speedFactor; }

// ---- turn loss: state per ship
// The shipped [turnloss] lives in clean\\replace.ini (the player's bsp_ultra.ini has no such section), as before the module was made own: a line there
// wins over bsp_ultra.ini. B10.40 read bsp_ultra.ini only: not one "turnloss:" line in the closeout run although enabled=1 and log=1 were set.
int replaceIniInt(const char* key, int fallback) {
    FILE* file = _fsopen("clean\\replace.ini", "r", _SH_DENYNO);   // as replace.cpp reads it: _fsopen of Linux takes the "\\" (std::fopen did not: no turn loss on Linux until 24.12)
    if (!file) return fallback;
    char line[200], name[64] = "";
    bool inside = false;
    int value = fallback;
    while (std::fgets(line, sizeof line, file)) {
        const char* at = line + std::strspn(line, " \t");
        if (*at == '[') { std::sscanf(at, "[%63[^]]]", name); inside = !_stricmp(name, "turnloss"); continue; }
        if (!inside || *at == ';') continue;
        const size_t length = std::strlen(key);
        if (_strnicmp(at, key, length) != 0) continue;
        const char* equals = at + length + std::strspn(at + length, " \t");
        int number;
        if (*equals == '=' && std::sscanf(equals + 1, " %d", &number) == 1) value = number;
    }
    std::fclose(file);
    return value;
}
struct TurnLossState { float factor, logSeconds; turn_loss::Ship ship; };
ShipMemory<TurnLossState> turnLossStates;
struct TurnLossSetup { bool isOn; bool log; turn_loss::Tune tune; };
const TurnLossSetup& turnLossSetup() {
    static const TurnLossSetup s = [] {
        TurnLossSetup t{replaceIniInt("enabled", ultra::IniInt("turnloss", "enabled", 0)) != 0, replaceIniInt("log", ultra::IniInt("turnloss", "log", 0)) != 0, {}};
        t.tune.c_scale = ultra::IniFloat("turnloss", "c_scale", t.tune.c_scale);
        t.tune.drift = ultra::IniFloat("turnloss", "drift", t.tune.drift);
        t.tune.pt = ultra::IniFloat("turnloss", "pt", t.tune.pt);
        t.tune.floor = ultra::IniFloat("turnloss", "floor", t.tune.floor);
        t.tune.tau_ratio = ultra::IniFloat("turnloss", "recover", t.tune.tau_ratio);
        if (t.isOn) ultra::Log("turnloss: on: c x %.2f (PT x %.2f), out x %.2f, floor %.1f m/s, drift %.2f", t.tune.c_scale, t.tune.pt, t.tune.tau_ratio, t.tune.floor, t.tune.drift);
        return t;
    }();
    return s;
}
float afterTurnLoss(HullBody* controller, Ship* ship, float wanted, float seconds) {
    const TurnLossSetup& setup = turnLossSetup();
    if (controller->isHeld || ship->isDead) return wanted;
    bool isNew;
    TurnLossState& state = turnLossStates.of(controller, ship, simulationStep(), isNew);
    const BuildingClass& kind = *ship->shipClass.get();
    if (isNew) state = {1.0f, 0.0f, turn_loss::ShipOf(kind.length, kind.width, kind.topSpeed, static_cast<u32>(kindOf(ship)), setup.tune)};
    const Body* const body = bodyOf(controller);
    const Turn& axes = body->pose.turn;
    const Vec3 v = body->motion->speed, w = body->motion->spin;
    const float flat = std::sqrt(axes.front.x * axes.front.x + axes.front.z * axes.front.z);
    const float fx = flat > 1e-6f ? axes.front.x / flat : 0.0f, fz = flat > 1e-6f ? axes.front.z / flat : 0.0f;
    const float forward = v.x * fx + v.z * fz, turn = std::fabs(dot(w, axes.up));
    float share = 0.0f, drift = 0.0f;
    if (wanted >= setup.tune.floor && forward >= 0.0f) {                     // slow, stopped, astern: no loss, the factor recovers
        const float hardest = std::fabs(yaw::rateOf(ship, 1.0f, forwardSpeed(controller)));   // not yawRateNow: with the helm at 1 it answers for the real rudder
        share = hardest > 1e-5f ? turn_loss::Clamp(turn / hardest, 0.0f, 1.0f) : 0.0f;
        if (setup.tune.drift > 0.0f) {
            const float sx = v.x - fx * forward, sz = v.z - fz * forward, side = sx * sx + sz * sz, all = side + forward * forward;
            drift = all > 1e-4f ? side / all : 0.0f;
        }
    }
    state.factor = turn_loss::Step(state.factor, state.ship, share, drift, seconds, setup.tune);
    const float aim = turn_loss::Target(wanted, state.factor, setup.tune);
    if (setup.log && (state.logSeconds += seconds) >= 0.5f) {
        state.logSeconds = 0.0f;
        if (share > 0.05f || state.factor < 0.995f)
            ultra::Log("turnloss: ship %08X L %.0f B %.0f c %.2f: forward %.1f kn, wanted %.1f -> %.1f kn, share %.2f, factor %.3f", logId(ship), kind.length, kind.width,
                       state.ship.c, forward * 1.943844f, wanted * 1.943844f, aim * 1.943844f, share, state.factor);
    }
    return aim;
}

// ---- engine by displacement and shaft power ([realism] accel_power=1, accel_power.h; J3 owner 21/12)
const accel_power::Tune& accelSetup() {
    static const accel_power::Tune s = [] {
        accel_power::Tune t;
        t.isOn = ultra::IniInt("realism", "accel_power", 0) != 0;
        t.coasts = ultra::IniInt("realism", "accel_coast", 1) != 0;
        t.log = ultra::IniInt("realism", "accel_log", 0);
        t.timeF = accel_power::Clamp(ultra::IniFloat("realism", "accel_time_f", t.timeF), 0.05f, 1.0f);
        if (t.isOn) ultra::Log("accel: on: time x %.2f, %d classes, player coasts %d", t.timeF, static_cast<int>(std::size(accel_power::kClassPower)), t.coasts ? 1 : 0);
        return t;
    }();
    return s;
}
struct AccelState { accel_power::Fit surfaced, submerged; float submergedShare, lastSet, logSeconds; bool hasSet, isSub; };
ShipMemory<AccelState> accelStates;
AccelState accelOf(const BuildingClass& kind, Ship* ship) {
    const accel_power::Tune& t = accelSetup();
    const s32 id = *reinterpret_cast<const s32*>(reinterpret_cast<const u8*>(&kind) + 0x70);   // Class.ID (VehicleClass +70h, motion.cpp classIdOf)
    AccelState s{};
    for (const accel_power::ClassPower& row : accel_power::kClassPower) {
        if (row.id != id) continue;
        s.surfaced = accel_power::fitOf(row.tonnes, row.shp, row.kn, row.length, row.hull, false, t);
        if (row.subKn > 0.0f) {
            s.submerged = accel_power::fitOf(row.subTonnes, row.subShp, row.subKn, row.length, row.hull, true, t);
            s.submergedShare = kind.topSpeed > 0.1f ? row.subKn * accel_power::kKnot / kind.topSpeed : row.subKn / row.kn;   // of the class as it is: five keep the game's MaxSpeed (realism.h sub_speed)
            s.isSub = true;
        }
        break;
    }
    if (!(s.surfaced.tau > 0.0f))                                            // no row: the class's own MaxAccel says how long it takes
        s.surfaced = accel_power::fitOfClass(kind.topSpeed, kind.speedingUp, kind.length, ship->is(kTorpedoBoat) ? accel_power::kPlaning : accel_power::kDisplacement, t);
    if (!(s.submerged.tau > 0.0f)) { s.submerged = s.surfaced; s.submergedShare = 1.0f; }
    return s;
}
// the drive with the engine model; false: no numbers for this class (the game's drive runs)
bool drivePower(HullBody* controller, Ship* ship, float aim, float now, float seconds, float& out) {
    const accel_power::Tune& t = accelSetup();
    if (controller->isHeld) return false;
    bool isNew;
    AccelState& state = accelStates.of(controller, ship, simulationStep(), isNew);
    const BuildingClass& kind = *ship->shipClass.get();
    if (isNew) state = accelOf(kind, ship);
    if (!(state.surfaced.tau > 0.0f)) return false;
    const bool submerged = state.isSub && ship->is(Kind::Submarine) && ship->place().y < -3.0f;   // as ships/motion.cpp drive
    const accel_power::Fit& fit = submerged ? state.submerged : state.surfaced;
    float top = kind.topSpeed * (submerged ? state.submergedShare : 1.0f);
    if (top < std::fabs(aim)) top = std::fabs(aim);                          // a boost or another factor above the class: that is full power
    if (!(top > 0.1f)) return false;
    const bool isSub = ship->is(Kind::Submarine);
    const HullKind hull = isSub ? kSubmarineHull : kind.mass < kBoatMass ? kBoatHull : kShipHull;
    const float most = settings().waterDrag[hull].aheadLinear * kWaterWeight * std::fabs(state.lastSet) * seconds * 1.5f + 0.02f;
    const float base = state.hasSet ? accel_power::baseSpeed(now, state.lastSet, most) : now;
    const bool engineRuns = !ship->isDead && !ship->engineIsJammed && ship->enginePower != 0.0f;
    const bool isPlayer = static_cast<const void*>(ship) == owners::playerObject<Ref<void>>().get();
    const float floor = isPlayer ? 0.0f : accelerationOf(ship);             // the AI: the game's braking at least (ship_avoidance plans on it)
    accel_power::Mode mode;
    out = accel_power::step(fit, base, aim, top, seconds, engineRuns, t.coasts && isPlayer, floor, t, &mode);
    state.lastSet = out;
    state.hasSet = true;
    if ((t.log > 1 || (t.log == 1 && isPlayer)) && (state.logSeconds += seconds) >= 2.0f) {
        state.logSeconds = 0.0f;
        if (mode != accel_power::kHold)
            ultra::Log("accel: ship %08X class %d%s %s: %.1f -> %.1f kn (aim %.1f, top %.1f), tau %.1f s, %s", logId(ship),
                       *reinterpret_cast<const s32*>(reinterpret_cast<const u8*>(&kind) + 0x70), submerged ? " submerged" : "", isPlayer ? "player" : "ai",
                       now * 1.943844f, out * 1.943844f, aim * 1.943844f, top * 1.943844f, fit.tau, accel_power::kModeNames[mode]);
    }
    return true;
}

// ---- the dive of a submarine (after its water forces): towards the depth of its level, nose down or up while it goes
float curve(float x0, float y0, float x1, float y1, float x) {               // 0x419010: y0 .. y1 between x0 and x1, never beyond
    return ::game::interpolateClamped(x0, y0, x1, y1, x);
}
bool needsTheSurface(Submarine* sub) {                                       // out of air, or carries a plane that it must launch on the surface
    return sub->needsAir || thiscall<bool, ::game::exe::fn::sceneFile::catapultNeedsSurface>(sub);
}
bool knowsTheGround(Submarine* sub) {                                        // ? a pilot whose leader is of kind 8 or a computer player keeps away from the sea floor
    const u8* const pilot = static_cast<const u8*>(sub->pilot.get());
    if (!pilot) return false;
    const u32 leader = *reinterpret_cast<const u32*>(pilot + 0x50);
    const u32 kind = *x32::gp<const u32>(leader + 0x1B0);
    return kind == 8 || thiscall<bool, ::game::exe::fn::entity::isComputerPlayer>(x32::gp<void>(leader), kind);
}
void dive(HullBody* controller, Submarine* sub, const Vec3& speedBefore, const Vec3& spinBefore, float seconds) {
    Body* const body = bodyOf(controller);
    const BuildingClass& kind = *sub->shipClass.get();
    const Turn& axes = body->pose.turn;
    HelmOrder& order = controlsOf(sub).pending();
    order.throttleMax = 2.0f;                                                // no limits on the engine, unless the floor is near
    order.throttleMin = -1.0f;
    s32 level = sub->depthLevel;
    const bool mustSurface = needsTheSurface(sub);
    if (mustSurface && !(kind.shallowLimitA > 0.0f) && !(kind.shallowLimitB > 0.0f)) level = kSurface;
    if (sub->isDead) level = kDeepest;
    if (sub->headsForSurface && level != kSurface) sub->headsForSurface = 0;
    float target = sub->depths[level & 3], gain = 1.0f;
    const float height = sub->place().y;
    if (knowsTheGround(sub) && sub->lowestHeight > target) {                 // the floor is higher than the depth of its level
        target = sub->lowestHeight > 0.0f ? 0.0f : sub->lowestHeight;
        gain = 1.5f;
    }
    const float vy = speedBefore.y, error = target - height;
    float rise;                                                              // the vertical speed it aims at
    if (level == kSurface && error > 1.0f) rise = 0.0f;
    else {
        sub->headsForSurface = level == kSurface;
        const float v = error >= 0.0f ? std::max(vy, 0.05f) : std::min(vy, -0.05f);
        const float closeness = curve(0.5f, 0.0f, kind.diveSettleSeconds, 1.0f, error * gain / v);
        const float goal = error >= 0.0f ? vy - kind.riseSpeed : vy + kind.diveSpeed;
        rise = (goal - vy) * closeness + vy;
    }
    if (gain > 1.0f) {                                                       // near the floor: dive planes limit the engine
        order.throttleMax = curve(0.5f, 1.0f, 3.0f, 0.0f, sub->riseAhead);
        order.throttleMin = -curve(0.5f, 1.0f, 3.0f, 0.0f, sub->riseBehind);
    }
    if (sub->diveRestarts) {
        rise = -vy;
        sub->diveForce = rise;
        sub->unknown1274 = 0.0f;
        sub->diveRestarts = 0;
    }
    const s32 way = std::fabs(error) < 2.0f ? 0 : error < 0.0f ? -1 : error > 0.0f ? 1 : 0;
    const Vec3 nowSpeed = body->motion->speed;
    const float forwardShare = dot(nowSpeed, axes.front) / referenceSpeed(sub) / 10.0f * static_cast<float>(way);
    controller->divePitch = towards(controller->divePitch, forwardShare * -1.5f, seconds * 0.5f);
    const float k = seconds * -2.0f;
    Vec3 spin = spinBefore;
    spin = spin - axes.right * ((axes.front.y + controller->divePitch) * k);  // pitch towards divePitch
    spin = axes.front * (k * axes.right.y) + spin;                           // and no roll
    if (0.0f > rise) rise = 0.0f;
    const float sinking = sub->diveForce;
    if (sinking >= rise) sub->diveForce = std::max(rise, sinking - seconds * kind.diveAcceleration * gain);
    else sub->diveForce = std::min(rise, sinking + seconds * kind.diveAcceleration);
    Vec3 speed = speedBefore;
    speed.y -= sub->diveForce;
    setSpeed(body, speed);
    setSpin(body, spin);
}
}  // namespace

// ---- 0x9329C0
void waterForces(HullBody* controller, float seconds) {
    Ship* const ship = shipOf(controller);
    Body* const body = bodyOf(controller);
    if (controller->isHeld) {
        setSpeed(body, {});
        setSpin(body, {});
        body->flags |= kBodyHeld;
        controller->pendingForce = controller->pendingTorque = nowhere();   // as 933B40: the "nowhere" vector, not a literal 0
        return;
    }
    const BuildingClass& kind = *ship->shipClass.get();
    s32 count;
    const HullElement* const elements = rowsOf(reinterpret_cast<const HullList&>(kind).first, reinterpret_cast<const HullList&>(kind).end, count);
    const bool isSub = ship->is(Kind::Submarine);
    const HullKind hull = isSub ? kSubmarineHull : kind.mass < kBoatMass ? kBoatHull : kShipHull;
    const WaterDrag& drag = settings().waterDrag[hull];
    const float power = hull == kBoatHull ? 2.0f : drag.depthPower;
    const float waterInside = curveOf(&ship->leaks).waterSum;
    float weight = kind.mass + waterInside;
    if (1.0f > weight) weight = 1.0f;
    const Pose& pose = body->pose;
    const Turn& axes = pose.turn;
    const Vec3 speed = body->motion->speed, spin = body->motion->spin;
    const float perElement = 1.0f / static_cast<float>(count), mostBack = -perElement;
    thread_local std::vector<float> heights;
    heights.resize(static_cast<size_t>(count));
    Vec3 force = controller->pendingForce, torque = controller->pendingTorque;
    float sumAbove = 0.0f, sumHeight = 0.0f, share = 0.0f;
    for (s32 i = 0; i < count; ++i) {
        const HullElement& e = elements[i];
        const Vec3 at = pose.toWorld(e.place), arm = axes.apply({e.place.x, 0.0f, e.place.z});
        const float water = heights[i] = waterHeight(at.x, at.z);
        const float above = at.y - water, height = e.deck - e.keel;
        sumAbove += above; sumHeight += height;
        float dry = above > height ? height : above;
        if (0.0f > dry) dry = 0.0f;
        const float depth = height - dry, full = e.waterline - e.keel;
        const float mixing = ship->is(Kind::Submarine) ? 0.0f : 0.5f;         // asked for every element, as 932E2F
        const float lift = e.strength * (depth * (depth / full * mixing + (1.0f - mixing)));
        const Vec3 moving = cross(spin, arm) + speed;                        // the speed of this point of the hull
        const float speed2 = dot(moving, moving), pointSpeed = std::sqrt(speed2);
        Vec3 push{};
        if (depth > 0.0f && speed2 != 0.0f) {                                // drag: the deeper, the more
            const float part = depth / height;
            if (power == 1.0f) share = part; else if (power == 2.0f) share = part * part; else if (power == 0.5f) share = std::sqrt(part);
            const float tonnes = kind.mass * perElement * share * kWaterWeight;
            const float length = speed2 > 1.0842022e-10f ? pointSpeed : 1.0e-5f;
            const Vec3 way{moving.x / length, moving.y / length, moving.z / length};
            const bool down = 0.0f > way.y;
            const float side = (speed2 * drag.sideSquare + pointSpeed * drag.sideLinear) * tonnes, ahead = pointSpeed * drag.aheadLinear * tonnes;
            const float vertical = (down ? speed2 * drag.downSquare + pointSpeed * drag.downLinear : speed2 * drag.upSquare + pointSpeed * drag.upLinear) * tonnes;
            push = Vec3{} - axes.right * (dot(axes.right, way) * side) - axes.front * (dot(axes.front, way) * ahead) - axes.up * (dot(axes.up, way) * vertical);
        }
        // no element may turn its own movement round within this step: its change of speed along each axis is at most 1 / count of that speed
        const float stepShare = seconds / weight;
        const Vec3 change = push * stepShare;
        float ahead = dot(axes.front, change), side = dot(axes.right, change), up = dot(axes.up, change);
        const float aheadNow = dot(axes.front, moving), sideNow = dot(axes.right, moving), upNow = dot(axes.up, moving);
        if (mostBack > ahead / aheadNow) ahead = mostBack * aheadNow;
        if (mostBack > side / sideNow) side = mostBack * sideNow;
        if (mostBack > up / upNow) up = mostBack * upNow;
        const Vec3 f = axes.front * (ahead / stepShare) + axes.right * (side / stepShare) + axes.up * (up / stepShare) + Vec3{0.0f, lift, 0.0f};
        if (!ship->isDead && i == count - 1 && hull == kBoatHull && dot(axes.front, speed) > 0.0f) {   // a boat planes: its bow rises with speed
            const Vec3 rise = axes.up * (kind.width * kind.length * depth / height * dot(axes.front, speed)), half = axes.front * (kind.length * 0.5f);
            torque = torque - cross(rise, half);
        }
        force += f;
        torque += cross(arm, f);
    }
    controller->floodTorque = flood(ship, seconds) + Vec3{0.0f, 0.0f, 0.0f};
    controller->floodForce = {0.0f, 0.0f - waterInside * kWaterWeight, 0.0f};                  // 0 - x: no -0 when the hull is dry, as the exe
    force += controller->floodForce;
    HullInWater inWater{&pose, speed, spin, kind.mass, kind.length, kind.width, seconds, isSub, elements, heights.data(), count, sumAbove * perElement, sumHeight * perElement};
    if (sinkingIsOn() && !(isSub && ship->place().y < -3.0f)) {              // [sinking]: heel2 stands the hull at the list and trim of the water
        sinking::Pose flooded{};
        if (sinkingPoseOf(controller, ship, kind, isSub, seconds, flooded)) { inWater.floodList = flooded.list; inWater.floodTrim = flooded.trim; inWater.hasFlood = true; }
    }
    const HeelLaw& law = heelLaw();
    if (!law.isOn) torque += oldHeel(inWater);
    if (!(law.isOn && law.sea)) torque += waveRoll(inWater, addressOf(controller) >> 6 & 255, law.isOn && law.subFade);   // sea=1: heel2 does the waves
    if (!inWater.hasFlood) torque += controller->floodTorque;
    if (law.isOn) torque += heel2(controller, ship, inWater);
    addForce(body, force);
    addTorque(body, torque);
    controller->pendingForce = controller->pendingTorque = nowhere();   // as 933B40: the "nowhere" vector, not a literal 0
}

// ---- 0x937440
void torpedoBoatForces(HullBody* controller, float seconds) {
    Ship* const ship = shipOf(controller);
    if (!ship->isDead) {                                                     // leans into the turn, more the faster it goes
        Body* const body = bodyOf(controller);
        const float speedShare = dot(body->motion->speed, body->pose.turn.front) / referenceSpeed(ship);
        const float mass = ship->shipClass->mass;
        const Matrix& m = ship->matrix();
        const float lean = (1.0f - std::fabs(m.right[1])) * std::fabs(speedShare) * controlsOf(ship).rudder * settings().boatTurnHeel;
        addTorque(body, axis(m.forward) * (lean * (mass * mass) / 10000.0f));
    }
    waterForces(controller, seconds);
}

// ---- 0x936DC0
void submarineForces(HullBody* controller, float seconds) {
    const Vec3 speed = motionOf(controller)->speed, spin = motionOf(controller)->spin;
    waterForces(controller, seconds);
    dive(controller, static_cast<Submarine*>(static_cast<Ship*>(shipOf(controller))), speed, spin, seconds);
}

// ---- 0x937630
void landingShipForces(HullBody* controller, float seconds) {
    Ship* const ship = shipOf(controller);
    if (!static_cast<LandingShip*>(ship)->standsStill) return waterForces(controller, seconds);   // held at the beach while the troops land
    Body* const body = bodyOf(controller);
    setSpeed(body, {});
    setSpin(body, {});
    controlsOf(ship).pending().throttle = 0.0f;
}

// ---- 0x92D300
void drive(HullBody* controller, float wanted, float seconds) {
    Ship* const ship = shipOf(controller);
    if (turnLossSetup().isOn) wanted = afterTurnLoss(controller, ship, wanted, seconds);
    if (sinkingIsOn() && !ship->isDead && !controller->isHeld) wanted *= sinkingSpeedFactor(controller, ship);   // [sinking]: water and list slow it
    Body* const body = bodyOf(controller);
    const Vec3& front = body->pose.turn.front;
    const Vec3 speed = body->motion->speed;
    const float flat = std::sqrt(front.x * front.x + front.z * front.z);
    const Vec3 along{front.x / flat, 0.0f / flat, front.z / flat};           // the hull's direction on the water (0 / flat: as the exe, no number when it points straight up)
    const float now = dot(speed, along), aim = (1.0f - std::fabs(front.y)) * wanted;
    const Vec3 aside = speed - along * now;
    float power;
    if (accelSetup().isOn && drivePower(controller, ship, aim, now, seconds, power)) return setSpeed(body, along * power + aside);   // [realism] accel_power
    const BuildingClass& kind = *ship->shipClass.get();
    float rate = accelerationOf(ship);                                       // losing speed
    if (now > aim) { if (kSlowSpeed > std::fabs(now)) rate = kind.speedingUp + kind.speedingUp; else if (!(now > 0.0f)) rate = kind.speedingUp; }
    else if (!(0.0f > now)) rate = kind.speedingUp;
    setSpeed(body, along * towards(now, aim, rate * seconds) + aside);
}

// ---- 0x92E8C0
// [helm] real_rudder=1: the real rudder (the drawn one, yaw_law.h) turns the ship from the first moment. The patch RUDDER_LAG does so only once the
// game's quick rudder has reached the helm: until then (2 s from midships to hard over) the quick one turned the ship, then its yaw fell back to what
// the real rudder gave (King George V: -2.7, then -1.3, then slowly -2.4 degrees per second), and the same again on the way back.
// A ship of another machine and a helm that does not reach the rudder (jammed: `wanted` is not the ordered rudder) go on as they were.
bool realRudderIsOn() { static const bool on = ultra::IniInt("helm", "real_rudder", 0) != 0; return on; }
float yawOfHelm(HullBody* controller, Ship* ship, float wanted) {
    if (realRudderIsOn() && !yaw::isRemote(ship) && wanted == yaw::orderedRudder(ship)) return yaw::rateOf(ship, yaw::realRudder(ship), forwardSpeed(controller));
    return yawRateNow(ship, controller->rudder);
}
// The spin set here is not the one the hull moves with: within the same step the world damps it (1 per second) and the water drags on it, and it is damped
// once more afterwards (physics/integrate.cpp). The class's turn rate is meant as what comes out; every ship turned 8 - 13 % slower, the more the longer the
// step (= the fewer frames per second). So the share that is left of what was set is measured per ship, and the spin is set that much higher.
struct SpinState { float set, share; };
ShipMemory<SpinState> spinStates;
const ::game::mission_end::Registered kHydroEnd("hull motion", nullptr, +[] {
    sinkingStates.clear();
    turnLossStates.clear();
    accelStates.clear();
    spinStates.clear();
});
float spinFor(HullBody* controller, Ship* ship, float left, float wanted, float seconds) {
    constexpr float kLeastShare = 0.75f, kLeastSpin = 0.003f, kLearnRate = 2.0f;   // a ship that something holds (a shore, another hull) does not push harder and harder
    const float damping = *reinterpret_cast<const float*>(reinterpret_cast<const u8*>(bodyOf(controller)->motion.get()) + 188);   // hex 0xBC: spinDamping of the physics' Motion
    const float moved = left / std::max(1.0f - damping * seconds, 0.5f);     // the rate it turned with in the last step
    bool isNew;
    SpinState& state = spinStates.of(controller, ship, simulationStep(), isNew);
    if (isNew) state = {0.0f, 1.0f};
    if (std::fabs(state.set) > kLeastSpin) state.share += (std::clamp(moved / state.set, kLeastShare, 1.0f) - state.share) * std::min(seconds * kLearnRate, 1.0f);
    state.set = towards(moved, wanted, seconds * kTurnChange) / state.share;
    return state.set;
}
void applySteering(HullBody* controller, float wanted, float seconds) {
    Ship* const ship = shipOf(controller);
    Body* const body = bodyOf(controller);
    controller->rudder = towards(controller->rudder, wanted, seconds * kRudderSpeed);
    const float turnWanted = assistedTurn(ship, -yawOfHelm(controller, ship, wanted));
    const Turn& axes = body->pose.turn;
    const Vec3 spin = body->motion->spin;
    float turn = dot(axes.up, spin), nod = dot(axes.right, spin);
    const float roll = dot(axes.front, spin);
    if (ship->is(kTorpedoBoat)) {                                            // not more than 15 degrees nose up or down
        const float pitch = std::asin(std::clamp(axes.front.y, -1.0f, 1.0f));
        if (std::fabs(pitch) > kBoatMostPitch) nod -= ((pitch < 0.0f ? -kBoatMostPitch : kBoatMostPitch) - pitch) * (seconds * kBoatPitchSpring);
    }
    turn = realRudderIsOn() ? spinFor(controller, ship, turn, turnWanted, seconds) : towards(turn, turnWanted, seconds * kTurnChange);
    setSpin(body, axes.up * turn + axes.front * roll + axes.right * nod);
}

namespace {
x32::Rep rows[] = {
    {0x9329C0, "ship_hydro", "waterForces", GAME_MEMBER(waterForces)},
    {0x937440, "ship_hydro", "torpedoBoatForces", GAME_MEMBER(torpedoBoatForces)},
    {0x936DC0, "ship_hydro", "submarineForces", GAME_MEMBER(submarineForces)},
    {0x937630, "ship_hydro", "landingShipForces", GAME_MEMBER(landingShipForces)},
    {0x92D300, "ship_hydro", "drive", GAME_MEMBER(drive)},
    {0x92E8C0, "ship_hydro", "applySteering", GAME_MEMBER(applySteering)},
};
extern "C" const x32::Fn k3a_0092D300 = GAME_MEMBER(drive); extern "C" void k3_0092D300(x32::Cpu& c) { k3a_0092D300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092E8C0 = GAME_MEMBER(applySteering); extern "C" void k3_0092E8C0(x32::Cpu& c) { k3a_0092E8C0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships::hydro
