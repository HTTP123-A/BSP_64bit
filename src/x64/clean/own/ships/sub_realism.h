// sub_realism.h - the submarine rules of the realism pass (22.12, MOD docs/proposals/SUBMARINE_MODEL_1222.md).
// config/game/bsp_ultra.ini, section [realism]; a missing key = the game's own behaviour:
//   sub_battery=1          the air of a submerged boat is its battery: it runs down by its speed through the water. The game takes
//                          1 / AirRunOutTime per second at any speed (submarineUnit::stepAirSupply); we keep the part
//                          floor + (1 - floor) x share^power of that loss, share = |speed| / submerged top speed (ships/motion.cpp).
//                          So AirRunOutTime is the endurance at full submerged speed and a creeping boat lasts longer
//                          (Gato 600 s at 8.75 kn, ~1,650 s at 4.4 kn, ~3,100 s at 2 kn; history 1 h / ~8 h / 48 h x 0.31, compressed).
//   sub_battery_floor=0.15 the share of the loss at a stop (hotel load, air for the crew; also the cap of the compression)
//   sub_battery_power=2    how fast the loss grows with speed (history ~2.5-3: power goes with the cube, a part is fixed)
//   sub_sensors=1          finding a boat (ships/detection.cpp, row "sensor" of 8048A0): a ship above SonarMaxShipKn hears nothing, a boat nearer than
//                          SonarBlind is lost, sonar range x (0.7 + 0.5 x share of the submerged top speed), a raised periscope is seen at
//                          PeriscopeSeen, sight x OilSlickSpot while an oil slick is fresh
//   sub_flinch=1           a hit or a burst within PeriscopeNear of a boat spoils its periscope attack for PeriscopeFlinch seconds: the torpedo
//                          course is off by up to PeriscopeSpread degrees, x 1.5 above 5 kn at periscope depth (torpedo_crew.h, the player's tubes)
//   sub_oil=1              a submerged boat below OilSlickHp of its health leaves an oil slick every OilSlickEvery seconds (effect 950 SubOilSlick)
//                          and below BubblesHp bubbles (effect 951 SubLeakBubbles) (ships/motion.cpp)
//   sub_ai=1               computer boats creep at CreepShare of their speed within CreepRange of an escort and come to periscope depth only for the
//                          last ScopeSeconds before the shot; escorts close at most at HuntKn, then run in (the last RunInMetres) and drop on the last known place, and
//                          hunt a lost boat for LostSeconds (ai/submarine_attack.cpp, ai/captain_attacks.cpp)
// The numbers: ShipGlobals.RealismSub of the staged data (kNumbers below), every one written with its source by tools/sub/fx/zz_realism_x_sub_numbers.lua
// (scale_release_stage layer 15, tools/sub/install_sub_fx.py); a missing number = the default here (the same values).
// The surfaced boat, a refill, an unlimited boat (AirRunOutTime 36000: nuclear) and the game's warning and must-surface limits are the game's.
// This file reads no game memory and calls nothing of the game. Offline: tests/sub_realism/run.py --plant.
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <iterator>
#include <mutex>
#include <unordered_map>

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void Log(const char*, ...); }

namespace sub_realism {
struct Settings {
    bool battery = false;
    float floor = 0.15f;
    float power = 2.0f;
    bool sensors = false, flinch = false, oil = false, ai = false, shells = false;
    bool any() const { return battery || sensors || flinch || oil || ai || shells; }
};
inline const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        v.battery = ultra::IniInt("realism", "sub_battery", 0) != 0;
        v.floor = std::clamp(ultra::IniFloat("realism", "sub_battery_floor", v.floor), 0.02f, 1.0f);   // a typo cannot stop the loss
        v.power = std::clamp(ultra::IniFloat("realism", "sub_battery_power", v.power), 1.0f, 4.0f);
        v.sensors = ultra::IniInt("realism", "sub_sensors", 0) != 0;
        v.flinch = ultra::IniInt("realism", "sub_flinch", 0) != 0;
        v.oil = ultra::IniInt("realism", "sub_oil", 0) != 0;
        v.ai = ultra::IniInt("realism", "sub_ai", 0) != 0;
        v.shells = ultra::IniInt("realism", "sub_shells", 0) != 0;
        return v;
    }();
    return s;
}

// ---- the numbers: metres of the machine, seconds, knots, shares. Written once from ShipGlobals.RealismSub before the first shot (racks/launch.cpp)
struct Numbers {
    float shellDepth = 6.0f, shellDepthFalloff = 0.5f;
    float oilHp = 0.6f, oilEvery = 20.0f, oilLife = 120.0f, oilSpot = 1.5f, oilFresh = 30.0f, bubblesHp = 0.3f;
    float flinchSeconds = 15.0f, flinchDegrees = 4.0f, flinchNear = 150.0f, flinchFast = 1.5f, flinchFastKn = 5.0f;
    float sonarBlind = 60.0f, sonarMostKn = 18.0f, noiseLeast = 0.7f, noiseBySpeed = 0.5f, periscopeSeen = 620.0f;
    float creepRange = 1200.0f, creepShare = 1.0f / 3.0f, scopeSeconds = 60.0f, huntKn = 17.0f, lostSeconds = 60.0f;   // huntKn: a knot below the deaf speed;
                                                                             // creepRange 1200 (B20.6, was 3000): silent running inside the screen
    float runIn = 450.0f;                                                    // metres: the escort's attack run at full speed (section 5)
};
struct NumberKey { const char* name; float Numbers::*at; float least, most; };   // outside least .. most = a typo: the default stays
inline constexpr NumberKey kNumbers[] = {
    {"ShellDepth", &Numbers::shellDepth, 0.5f, 30.0f}, {"ShellDepthFalloff", &Numbers::shellDepthFalloff, 0.0f, 1.0f},
    {"OilSlickHp", &Numbers::oilHp, 0.05f, 1.0f}, {"OilSlickEvery", &Numbers::oilEvery, 1.0f, 600.0f}, {"OilSlickLife", &Numbers::oilLife, 1.0f, 3600.0f},
    {"OilSlickSpot", &Numbers::oilSpot, 1.0f, 5.0f}, {"OilSlickFresh", &Numbers::oilFresh, 1.0f, 600.0f}, {"BubblesHp", &Numbers::bubblesHp, 0.01f, 1.0f},
    {"PeriscopeFlinch", &Numbers::flinchSeconds, 1.0f, 120.0f}, {"PeriscopeSpread", &Numbers::flinchDegrees, 0.1f, 30.0f}, {"PeriscopeNear", &Numbers::flinchNear, 1.0f, 2000.0f},
    {"SonarBlind", &Numbers::sonarBlind, 1.0f, 1000.0f}, {"SonarMaxShipKn", &Numbers::sonarMostKn, 1.0f, 60.0f}, {"PeriscopeSeen", &Numbers::periscopeSeen, 10.0f, 10000.0f},
    {"SonarNoiseLeast", &Numbers::noiseLeast, 0.1f, 2.0f}, {"SonarNoiseBySpeed", &Numbers::noiseBySpeed, 0.0f, 2.0f},
    {"CreepRange", &Numbers::creepRange, 100.0f, 30000.0f}, {"CreepShare", &Numbers::creepShare, 0.1f, 1.0f}, {"ScopeSeconds", &Numbers::scopeSeconds, 5.0f, 600.0f},
    {"HuntKn", &Numbers::huntKn, 5.0f, 60.0f}, {"LostSeconds", &Numbers::lostSeconds, 5.0f, 600.0f}, {"RunInMetres", &Numbers::runIn, 50.0f, 3000.0f}};
inline Numbers& numbers() { static Numbers n; return n; }
inline void takeNumber(const NumberKey& key, float value) { if (value >= key.least && value <= key.most) numbers().*key.at = value; }
constexpr float kKnot = 0.514444f;                                          // metres per second

// ---- what we remember of a boat (by the address of its unit; times of the mission). A time before the last one = another mission: forgotten
struct Boat { float seen = 0.0f, shakenAt = -1e9f, slickAt = -1e9f;
              float escortNear = 1e9f, escortLookedAt = -1e9f; };          // 5: metres to the nearest enemy escort, and when it was looked for
struct Boats { std::mutex lock; std::unordered_map<const void*, Boat> of; };
inline Boats& boats() { static Boats b; return b; }
inline Boat boatAt(const void* unit, float now) {                            // a copy; an unknown boat = nothing happened to it
    std::lock_guard g(boats().lock);
    const auto it = boats().of.find(unit);
    return it != boats().of.end() && now >= it->second.seen ? it->second : Boat{};
}
inline void forgetUnits() { std::lock_guard g(boats().lock); boats().of.clear(); }
template <class Change> void changeBoat(const void* unit, float now, Change change) {
    std::lock_guard g(boats().lock);
    Boat& b = boats().of[unit];
    if (now < b.seen) b = Boat{};
    b.seen = now;
    change(b);
}

// ---- event lines (B20.8): what the rules did, in bsp_ultra.log "sub_realism: <event> #n at <t> s: ...", for the 1st, 2nd, 10th, 100th, 1000th ...
// of each kind in a mission (a game time that went back = a new mission: the counts start again). Cheap: one atomic add per event, a line rarely.
enum Event : int { kEvOil, kEvBubbles, kEvShaken, kEvFlinchShot, kEvSonarDeaf, kEvSonarBlind, kEvSonarHeard, kEvCreep, kEvScopeUp, kEvHunt,
                   kEvBattery, kEvO2, kEvents };
inline constexpr const char* kEventNames[kEvents] = {"oil slick", "leak bubbles", "shaken", "flinch shot", "sonar deaf (ship too fast)",
                                                     "sonar blind (boat under the keel)", "sonar heard", "creep", "periscope up", "escort hunts slowly",
                                                     "battery", "O2"};
inline bool isToldCount(unsigned n) {                                       // 1, 2, 10, 100, 1000 ...
    if (n == 0) return false;
    if (n <= 2) return true;
    while (n % 10 == 0) n /= 10;
    return n == 1;
}
struct EventCounts { std::atomic<unsigned> count[kEvents]; std::atomic<float> last{-1.0f}; std::mutex reset; };
inline EventCounts& eventCounts() { static EventCounts c; return c; }
// the count of this event in the mission, this one included
inline unsigned countEvent(int e, float now) {
    if (e < 0 || e >= kEvents) return 0;
    EventCounts& c = eventCounts();
    const float last = c.last.load(std::memory_order_relaxed);
    if (now + 1.0f < last) {                                                // a new mission (1 s of slack: threads see the clock a step apart)
        std::lock_guard<std::mutex> g(c.reset);
        if (now + 1.0f < c.last.load(std::memory_order_relaxed)) { for (auto& k : c.count) k.store(0, std::memory_order_relaxed); c.last.store(now, std::memory_order_relaxed); }
    } else if (now > last) c.last.store(now, std::memory_order_relaxed);
    return c.count[e].fetch_add(1, std::memory_order_relaxed) + 1;
}
inline void tell(int e, float now, const char* format, ...) {
    const unsigned n = countEvent(e, now);
    if (!isToldCount(n)) return;
    char text[200];
    va_list a;
    va_start(a, format);
    std::vsnprintf(text, sizeof text, format, a);
    va_end(a);
    ultra::Log("sub_realism: %s #%u at %.0f s: %s", kEventNames[e], n, now, text);
}
inline unsigned addressBits(const void* p) { return static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(p)); }
// a level crossed from above (battery, O2): 0.5, 0.25, 0.1; 0 = none
inline float levelCrossed(float before, float after) {
    for (const float level : {0.1f, 0.25f, 0.5f})
        if (before >= level && after < level) return level;
    return 0.0f;
}

// ---- 1. finding a boat (sub_sensors)
// The game (Recon_EvaluateSensors 8048A0) keeps a contact while distance^2 / factors <= Dist^2 of an entry; factors = ReconModifier^2 of the target
// (squared at load, VehicleClass +B8h) x power-up and mission multipliers^2. Here: the Dist^2 an entry keeps against a submerged boat.
// Which entries exist (reconclasses.lua, zz_realism_x_recon.lua): a submerged boat has VISION entries only in SubjectPeriscopeOut (raised
// periscope); SubjectPeriscopeIn / SubjectUnderwater are sonar only, and SubjectDeepUnderwater has no entry at all (a very deep boat is never found).
// So the slick lengthens only the sighting of a raised periscope: a boat with its periscope down is not seen by eye, slick or not.
enum BoatSeen : int { kBoatSurfaced = 1, kScopeDown = 2, kScopeUp = 3, kBoatUnder = 4, kBoatDeep = 5 };   // ships/submarine.cpp visibilityOf
enum Sense : int { kEyes = 0, kRadio = 1, kSound = 2 };                     // RawType of an entry (+10h)
struct Hunt {                                                               // one observer and one boat, known once per call
    int state = kBoatSurfaced;
    bool byShip = false;                                                    // the observer is a surface ship (its sonar is active; a boat only listens)
    float observerSpeed = 0.0f;                                             // metres per second over the water
    float share = 0.0f;                                                     // |speed| / submerged top speed of the boat
    bool slick = false;                                                     // its oil slick is fresh
    float metresSq = 0.0f;                                                  // horizontal distance^2, true metres
    float signature = 1.0f;                                                 // ReconModifier^2 of the boat: Dist^2 x this = true range^2
    float now = 0.0f;                                                       // game time of the call (the event lines)
};
// what one observer's sensors meet in this boat (ships/motion.cpp: game memory); state as visibilityOf, metresSq horizontal, signature ReconModifier^2
Hunt huntOf(const void* observer, const void* boat, int state, float metresSq, float signature);
inline bool slickIsFresh(float now, float slickAt, const Numbers& n) { return now >= slickAt && now - slickAt <= n.oilFresh; }
// the Dist^2 of an entry against this boat; -1 = no contact. A surfaced boat and radar entries: the game's
inline float boatDistSq(int raw, float distSq, const Hunt& h, const Numbers& n) {
    if (h.state == kBoatSurfaced) return distSq;
    if (raw == kSound) {
        if (h.byShip && h.observerSpeed > n.sonarMostKn * kKnot) return -1.0f;   // the flow noise of a fast ship
        if (h.byShip && h.metresSq < n.sonarBlind * n.sonarBlind) return -1.0f;   // under the keel: the beam passes over it
        const float share = h.share > 0.0f ? std::min(h.share, 1.0f) : 0.0f;     // NaN: as a stop
        const float noise = n.noiseLeast + n.noiseBySpeed * share;              // a creeping boat is quiet, a fast one loud
        return distSq * noise * noise;
    }
    if (raw != kEyes) return distSq;
    if (h.state == kScopeUp && h.signature > 0.0f) distSq = std::min(distSq, n.periscopeSeen * n.periscopeSeen / h.signature);   // never longer
    return h.slick ? distSq * n.oilSpot * n.oilSpot : distSq;
}

// the event line of one sonar entry against a submerged boat (ships/detection.cpp): distSq from boatDistSq, inRange = it holds the boat
inline void tellSonar(int raw, float distSq, bool inRange, const Hunt& h, const Numbers& n) {
    if (raw != kSound || h.state == kBoatSurfaced) return;
    const float metres = std::sqrt(h.metresSq > 0.0f ? h.metresSq : 0.0f);
    if (distSq < 0.0f) {
        const bool deaf = h.byShip && h.observerSpeed > n.sonarMostKn * kKnot;
        tell(deaf ? kEvSonarDeaf : kEvSonarBlind, h.now, "observer at %.1f kn, boat %.0f m away", h.observerSpeed / kKnot, metres);
    } else if (inRange) {
        tell(kEvSonarHeard, h.now, "%s at %.1f kn hears a boat %.0f m away running at %.0f %% of its top speed%s", h.byShip ? "a ship" : "a boat",
             h.observerSpeed / kKnot, metres, 100.0f * h.share, h.slick ? ", fresh slick" : "");
    }
}

// ---- 3. a spoiled periscope attack (sub_flinch)
// A hit (ships/hits.cpp takeHit), or a burst or splash within flinchNear (weapons/shots/impact.cpp finish; weapons/parts/world_lists.cpp: a
// depth charge that goes off at its depth ends there, not in finish) shakes a boat: shakenAt of its Boat. Only the host or a game alone
// decides (shakeNear). For flinchSeconds a torpedo it fires leaves off course by a random angle within +-spread: the computer's
// (weapons/torpedo_crew.h aimAndLaunch, on top of its skill error) and the player's (weapons/gun_fire.h createShot: the heading of the order).
// Only an attack by periscope: a surfaced boat and the boats that fire by sonar keep the game's course.
constexpr int kSonarShooters[] = {885, 987, 974, 986};                      // Class.ID: Type XXI, Kilo, Typhoon, Akula (VehicleClass +70h)
constexpr float kScopeMargin = 2.0f;                                        // metres above periscope depth that still count as at it
constexpr float kSurfaced = -3.0f;                                          // a boat above this height is on the surface (ships/motion.cpp drive)
// what ends near a boat and shakes it: shells, bombs, torpedoes, depth charges, piloted bombs, rockets, missiles (ShotClass kind, shots_types.h).
// Not machine-gun rounds (1..3), flak (16), a crashing plane (17), paratroopers (15) or the dummies
constexpr int kShakingKinds[] = {4, 5, 6, 7, 9, 10, 11, 13, 18, 20};
inline bool shakes(int shotKind) { return std::find(std::begin(kShakingKinds), std::end(kShakingKinds), shotKind) != std::end(kShakingKinds); }
inline bool isNear(float dx, float dy, float dz, const Numbers& n) { return dx * dx + dy * dy + dz * dz <= n.flinchNear * n.flinchNear; }
inline bool isShaken(const Boat& b, float now, const Numbers& n) { return now >= b.shakenAt && now - b.shakenAt < n.flinchSeconds; }
inline bool isShaken(const void* unit, float now) { return isShaken(boatAt(unit, now), now, numbers()); }
inline void shake(const void* unit, float now) {
    changeBoat(unit, now, [now](Boat& b) { b.shakenAt = now; });
    tell(kEvShaken, now, "boat %08X: its periscope attack is spoiled for %.0f s", addressBits(unit), numbers().flinchSeconds);
}
inline bool firesBySonar(int classId) { return std::find(std::begin(kSonarShooters), std::end(kSonarShooters), classId) != std::end(kSonarShooters); }
// height and periscopeDepth: metres, below 0 (Submarine +1204h)
inline bool atPeriscopeDepth(float height, float periscopeDepth) { return height <= periscopeDepth + kScopeMargin && height < kSurfaced; }
// the largest angle off course (degrees) of a shaken boat; speed through the water in metres per second
inline float spread(float degrees, float speed, bool atPeriscope, const Numbers& n) {
    return atPeriscope && speed > n.flinchFastKn * kKnot ? degrees * n.flinchFast : degrees;
}
// the game part (ships/hits.cpp): every boat of the world's submarine list within flinchNear of this place is shaken now
void shakeNear(float x, float y, float z);

// ---- 4. oil and bubbles (sub_oil)
// A living submerged boat below oilHp of its health starts an oil slick on the water above it: the first one at once, then one every
// oilEvery seconds (slickAt of its Boat, read by section 1). Below bubblesHp air bubbles come at the same beat. Only something to see:
// no random numbers of the simulation, nothing is sent; every machine does it for every boat (a guest has the health from the host, 1/256).
// The effects are data of tools/sub/fx (autoload/zz_realism_x_sub_fx.lua + particles/sub*.pes, staged by tools/sub/install_sub_fx.py) and are kept
// for every mission (effects/kept_effects.h).
inline constexpr int kOilSlickEffect = 950;                                 // Effects[950] "SubOilSlick": a dull film, lives ~oilLife seconds
inline constexpr int kLeakBubblesEffect = 951;                              // Effects[951] "SubLeakBubbles": a short burst of bubbles
struct Leak { bool oil = false, bubbles = false; };
// what this boat starts now; health = share of its full health, submerged = alive and below the surface limit
inline Leak leakNow(const Boat& boat, float now, float health, bool submerged, const Numbers& n) {
    if (!submerged || !(health < n.oilHp) || !(now - boat.slickAt >= n.oilEvery)) return {};   // a NaN starts nothing
    return {true, health < n.bubblesHp};
}

// ---- 5. the computer (sub_ai)
// An escort: an enemy destroyer (kind 7) or torpedo boat (kind 14, the small craft with depth charges) in the world, not the boat's own
// target (its attack has its own rules) and not a merchant, cruiser or battleship (no depth charges in the game). Heard by hydrophone,
// so the whole unit list counts, not only what the side sees; looked for once a second (Boat::escortNear).
// RunInMetres 450: the sonar ring of the escort (all-round contact, detection.py 450-1200 m); from there a Fletcher goes from 17 to ~30 kn
// in the 25-30 s of the run and is over the boat when charges that sink 3 m/s reach 50-80 m: closer is too late to reach full speed.
constexpr float kScopeHold = 20.0f;                                         // seconds: once up it stays up 20 s longer (no bobbing)
// the throttle of a computer boat: at most CreepShare (either sign) while submerged and an escort is within CreepRange; a lower one stays
inline float creep(float throttle, float nearestEscort, bool submerged) {
    const Numbers& n = numbers();
    if (!submerged || !(nearestEscort < n.creepRange) || !(std::fabs(throttle) > n.creepShare)) return throttle;      // NaN: as it is
    return throttle < 0.0f ? -n.creepShare : n.creepShare;
}
// seconds to turn the bearing error away. The rate never counts below 1.2 rad (the game's window to come up) per ScopeSeconds,
// so a boat that the game would bring up comes up at the latest then: no state in which it never shoots
inline float turnSeconds(float error, float turnRate) {
    const float least = 1.2f / numbers().scopeSeconds;
    return std::fabs(error) / (turnRate > least ? turnRate : least);
}
// seconds until it can shoot: the tube, the turn and the way into torpedo range (reach), whichever is last
inline float secondsToShot(float tubeSeconds, float error, float turnRate, float range, float reach, float speed) {
    const float run = range > reach ? (range - reach) / std::max(std::fabs(speed), 0.5f) : 0.0f;
    return std::max({tubeSeconds, turnSeconds(error, turnRate), run});
}
// periscope depth only for the last ScopeSeconds (they include the rise from 50 m); a number that cannot be worked out: up, as the game
inline bool comesUp(float secondsToShot, bool isUp) { return !(secondsToShot > numbers().scopeSeconds + (isUp ? kScopeHold : 0.0f)); }
// the most throttle of an escort that closes on a deep boat: HuntKn of its top speed (m/s) while farther than runFrom, full in the run
inline float huntThrottle(float range, float topSpeed, float runFrom) {
    if (!(range > runFrom) || !(topSpeed > 0.1f)) return 1.0f;
    return std::min(numbers().huntKn * kKnot / topSpeed, 1.0f);
}
// seconds that escorts hunt a boat they lost (the game: ShipGlobals SubAttack.SubmarineLostTime); a longer one of the game stays
inline float lostTime(float game) { return game > numbers().lostSeconds ? game : numbers().lostSeconds; }

// ---- 2. shells into the water (sub_shells)
// An ordinary gun shell (ShotClass kind 4-7, shots_types.h: artillery, light, medium, heavy; not machine-gun rounds, flak, bombs, torpedoes or depth
// charges) ends at the water in the game (ExplWaterHit; the step 84BF00 sweeps only its own way, so a hull below the splash is met only if that way
// reaches it). With sub_shells the host (or a game alone) looks on from the splash along the shell's way until it is shellDepth below the surface
// (at most the stopping way of fx/water_rounds.h) with the game's own sweep (weapons/shots/impact.cpp finishBelow, ships/hits.cpp boatBelow). If the
// first thing met is a submerged boat (or a part of it) whose hull top is at most shellDepth deep, the shell hits it there instead of the water:
// one shell, one hit. Every hit of such a shell on a submarine (the game's sweep, this one, a burst nearby) is worth shellDamageShare of the damage
// (ships/hits.cpp takeHit): x1 at the surface down to x shellDepthFalloff at shellDepth, nothing deeper. Hull top = height of the place + class
// Height / 2: a Gato (Height 4) at PeriscopeDepth 12.8 has it 10.8 m down, out of reach; only a boat that surfaces or dives is hit.
inline bool isGunShell(int shotKind) { return shotKind >= 4 && shotKind <= 7; }
// metres of the hull top below the surface (below 0: above it); height = y of the boat's place, hullHeight = class Height (BuildingClass +A8h)
inline float hullTopDepth(float height, float hullHeight) { return -(height + 0.5f * hullHeight); }
inline bool shellReaches(float depth, const Numbers& n) { return !(depth > n.shellDepth); }    // NaN: as the game
// the share of a shell's damage on a boat with its hull top this deep; at or above the surface, or a number that cannot be worked out: all of it
inline float shellDamageShare(float depth, const Numbers& n) {
    if (!(depth > 0.0f)) return 1.0f;
    if (!shellReaches(depth, n)) return 0.0f;
    return 1.0f - (1.0f - n.shellDepthFalloff) * depth / n.shellDepth;
}
// metres along the way under the water that are looked at: until shellDepth below the surface, at most `most`; down = -y of the way (length 1)
inline float wayBelow(float down, float most, const Numbers& n) {
    if (!(down > 0.0f) || !(most > 0.0f)) return 0.0f;                      // a way that does not go down meets nothing below
    return std::min(n.shellDepth / down, most);
}
// the game part (ships/hits.cpp). boatBelow: the game's sweep from .. to (metres) into found (a zeroed hit record of the game, 54h bytes) for the
// shot of this shooter; the submarine met first if its hull top is below the surface and within reach, else null. found is the game's: hand it to
// letGoHit after its use, met or not.
void* boatBelow(const float* from, const float* to, const void* shooter, void* shot, void* found);
void letGoHit(void* found);

// ---- battery (sub_battery)
// the part of the game's loss that a boat at this share of its submerged top speed keeps (1 at full speed and above)
inline float batteryLoss(float share, float floor, float power) {
    if (!(share > 0.0f)) share = 0.0f;                                       // NaN: as a stop
    share = std::min(share, 1.0f);
    return floor + (1.0f - floor) * std::pow(share, power);
}
// share of the submerged top speed; top <= 0 (no class speed): full loss
inline float shareOf(float speed, float top) { return top > 0.1f ? std::fabs(speed) / top : 1.0f; }
// the air after the game's step: only a loss is changed, a refill and an unlimited boat stay the game's
inline float airAfter(float before, float after, float share, bool unlimited) {
    const Settings& s = settings();
    if (!s.battery || unlimited || !(after < before)) return after;
    return std::clamp(before + (after - before) * batteryLoss(share, s.floor, s.power), 0.0f, before);
}
}  // namespace sub_realism
