// heel.cpp - how a ship leans and rolls: the two heel laws (the first one of the exe patch HEEL, and HEEL2), and the roll in the waves (exe patch WAVEROLL).
// Called by hydro.cpp inside the water forces of one step; their torques go to the body with the others.
//
//   oldHeel   patch HEEL (cave 0xCE1220): leans every ship out of its turn by (turn rate x forward speed), the same for all kinds; ends at 15 degrees.
//   heel2     [heel] model=1 (the player's setting): a ship leans like a real one of its kind.
//               a        = kv^2 V r - inward L/8 dr/dt                 the push to the side; V forward speed, r turn rate (at most the turn the rudder allows)
//               kv       = 1 - speed_loss |rudder|                     a real ship loses speed in a turn, the game's does not
//               tan phi  = scale (a / g) (KG - T/2) / GM               the lean it settles at (arm_b / gm_b of its kind), capped
//               phi_c    follows phi with the ship's own roll period (IMO: T = 2 C B / sqrt(GM)) through a damped filter
//               torque   = S_ff sin(phi_c) + S_fb (sin phi_c - sin phi) - c (roll rate - dphi_c/dt), about the forward axis
//                 S_ff   = the stiffness of the game's own buoyancy (from the elements): the ship stands at phi_c
//                 S_fb   = for a diving submarine, which has no buoyancy that rights it in the game: a torque of its own
//             Only + - * / and sqrt: the same numbers on every machine and with every x87 setting.
//   waveRoll  patch WAVEROLL (cave 0xCE19C0): rolls and pitches every ship with the waves of the mission; the clock is the real time of the computer.
//             The patch is used outside the water forces too (4EC1AA, 4EC1D0, 4ECA9E): it stays in the exe file.
//   sea       [heel] sea=1 (needs model=1): instead of waveRoll, heel2 adds the roll the sea gives this hull (sea_motion.h) to phi_c, and a pitch
//             torque the same way about the side axis: own periods, hull size against wave length, heading to the waves, game time.
//   spray     [heel] spray=1 (needs sea=1): the sea pitch of heel2 asks for a bow spray (sea_motion.h spraysNow); heel2 runs in the physics jobs, so
//             the ask is queued and startBowSprays makes the effect on the main step (scene/step_jobs.cpp, after the buoyancy step).
//   green     [sea_fx] green_water=1: a wave that stands above the deck at the stem comes over the bow (green_water.h); asked and started the same way.
//   sinking   [sinking] physics=1 (needs model=1; read here, sinkingSettings): hydro.cpp no longer adds the game's flood torque but hands heel2 the
//             list and trim the water gives (sinking.h). heel2 adds the list to phi_c and stands the hull at the trim with the game's own pitch buoyancy,
//             as it does the sea; both are slewed (kFloodSlew) so a sudden change, a counter-flood or the start of a capsize, never kicks the hull.
#include "own/shared/mission_end.h"
#include "hydro.h"
#include "green_water.h"
#include "../ocean/sea_state.h"
#include "../shared/game.h"
#include "../effects/kept_effects.h"
#include "../effects/effect_parts.h"                                    // World / Target: the unit the player steers
#include <atomic>
#include <mutex>

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void IniString(const char*, const char*, const char*, char*, unsigned); void Log(const char*, ...); }

namespace weapons::missile::aam { bool playEffect(::game::s32 effect, const ::game::Vec3& where, const ::game::Vec3& along); }   // aam_lock.cpp

namespace ships::hydro {
namespace {
template <class T> u32 seedOf(const T* controller) { return addressOf(controller); }   // a fixed number per ship (its game address): sea phase, plunge seed
constexpr float kGravity = 9.81f;
constexpr s32 kGreenWaterEffect = 1100;                                      // Effects[1100] "GreenWaterBow": the water that falls on the forecastle, upright
constexpr s32 kGreenSprayEffect = 1101;                                      // Effects[1101] "GreenWaterSpray": a fan of it thrown to one side, leaning
constexpr float kGreenLife = 2.5f;                                           // s a started one is counted alive (tools/sea/green_water_layer.py: its longest particle)
constexpr float kFloodSlew = 4.0f * (kPi / 180.0f);                          // [sinking]: rad per second the flood list and trim may move
constexpr s32 kBowSprayEffect = 952;                                         // Effects[952] "SeaSprayBow" (effects/kept_effects.h, tools/sea/green_water_layer.py)
static_assert(kBowSprayEffect >= ::effects::kFeatureEffectFirst && kBowSprayEffect <= ::effects::kFeatureEffectLast, "a feature's own row");

// ---- patch HEEL: its numbers in the cave (0xCE1200 .. 0xCE1210)
constexpr float kOldHeelStrength = 11.0f;                                    // torque per tonne of the ship
constexpr float kOldHeelMostTurn = 2.0f;                                     // turn rate x forward speed is counted up to this, both ways
constexpr float kOldHeelLeanLimit = 3.8637033f;                              // 1 / sin(15 degrees): the push is gone at 15 degrees of lean

// ---- patch WAVEROLL: its numbers in the cave (0xCE1980 .. 0xCE19B4)
constexpr float kWaveFromHeight = 0.005f;                                    // size = height x this x sqrt(choppiness x kWaveFromChop)
constexpr float kWaveFromChop = 0.6666667f;
constexpr float kWaveInRain = 1.5f;
constexpr float kWaveCalm = 0.8f;                                            // taken off: smaller waves do not roll a ship
constexpr float kWaveMost = 3.0f;
constexpr float kRollStrength = 3.0f, kPitchStrength = 1.2f;                 // times the size and the mass
constexpr double kRollPerTick = 7.853981633974483e-08;                       // radians per 100 ns of the clock: a roll takes 8 s
constexpr double kPitchPerTick = 9.973310011396168e-08;                      // a pitch 6.3 s
constexpr double kRollPerPhase = 0.02454369328916073;                        // 2 pi / 256: ships do not roll together (phase = their address)
constexpr double kPitchPerPhase = 0.041724275797605515;
constexpr u32 kComputerClock = 0x7FFE0008;                                   // InterruptTime of the Windows shared page, 100 ns since start: the clock the patch reads

float clamped(float x, float low, float high) { return x < low ? low : (x > high ? high : x); }
float mix(float a, float b, float t) { return a + (b - a) * t; }
bool isNumber(float x) { return x == x && x - x == 0.0f; }
// atan and sin from + - * / only (HEEL2 gives the same numbers everywhere)
float steadyAtan(float x) {                                                  // error below 1e-7 rad
    const float size = std::fabs(x);
    const bool inverted = size > 1.0f;
    float t = inverted ? 1.0f / size : size;
    const bool reduced = t > 0.26794919f;                                    // tan(pi / 12)
    if (reduced) t = (t * 1.7320508f - 1.0f) / (t + 1.7320508f);
    const float t2 = t * t;
    float r = t * (1.0f + t2 * (-0.33333333f + t2 * (0.2f + t2 * (-0.14285714f + t2 * 0.11111111f))));
    if (reduced) r += 0.52359878f;
    if (inverted) r = 1.5707963f - r;
    return x < 0.0f ? -r : r;
}
float steadySin(float x) {                                                   // |x| <= pi / 2, error below 4e-6
    x = clamped(x, -1.5707963f, 1.5707963f);
    const float x2 = x * x;
    return x * (1.0f - x2 / 6.0f * (1.0f - x2 / 20.0f * (1.0f - x2 / 42.0f * (1.0f - x2 / 72.0f))));
}

// ---- HEEL2 by kind of ship. Ratios of a typical ship of the kind (sources: REPORT.md of the job ship_heel_physics_1211)
enum HeelKind : s32 { kHeelBB, kHeelCA, kHeelCL, kHeelDD, kHeelCV, kHeelAP, kHeelLS, kHeelPT, kHeelSS, kHeelDiving, kHeelKinds };
struct HeelKindData {
    float gmToBeam;                                                          // GM / B; of a diving submarine BG / B
    float armToBeam;                                                         // (KG - T/2) / B; below 0 = leans into the turn (planing boat)
    float radiusToLength;                                                    // steady turn at full rudder: radius / length
    float mostDegrees;
    float rollSeconds;                                                       // 0: from the IMO formula
};
struct HeelSettings {
    float scale = 1.0f;                                                      // times tan(phi)
    float inward = 1.0f;                                                     // times the inward lean when the rudder is first put over
    float speedLoss = 0.25f;
    float commandDamping = 0.5f, bodyDamping = 0.1f;
    float feedback = 0.0f;                                                   // extra righting torque of a ship on the water (a diving submarine always has it)
    bool limitTurn = true;                                                   // the turn rate counted is at most V |rudder| / (radiusToLength L)
    HeelKindData kinds[kHeelKinds] = {
        //  gm/B    arm/B   R/L  most  roll s
        {0.080f, 0.200f, 1.8f, 8.0f, 0.0f},                                  // BB  Iowa: B 33 m, GM 2.82 m, KG - T/2 ~ 6.6 m
        {0.070f, 0.190f, 2.2f, 10.0f, 0.0f},                                 // CA  Baltimore, New Orleans: B 21 m, GM ~1.5 m
        {0.070f, 0.210f, 2.4f, 12.0f, 0.0f},                                 // CL  (a cruiser under 170 m)
        {0.080f, 0.240f, 2.8f, 14.0f, 0.0f},                                 // DD  Fletcher: B 12 m, GM ~1.0 m, KG ~5 m, T 4.1 m
        {0.080f, 0.240f, 2.2f, 10.0f, 0.0f},                                 // CV  Essex: B 28 m at the waterline, KG high
        {0.050f, 0.190f, 1.8f, 10.0f, 0.0f},                                 // AP  Liberty: B 17.3 m, GM 0.6-1.0 m
        {0.120f, 0.120f, 2.0f, 8.0f, 0.0f},                                  // LS  LST, LSM: flat and wide, large GM
        {0.100f, -0.040f, 2.5f, 8.0f, 0.0f},                                 // PT  planing V hull: leans INTO the turn
        {0.055f, 0.200f, 2.5f, 5.0f, 0.0f},                                  // SS  on the water: GM 0.38-0.50 m / B 8.3 m (Gato, Balao)
        {0.040f, -0.024f, 2.5f, 0.5f, 12.0f},                                // diving: BG / B ~0.3 m / 8 m, arm / BG = -0.6 (the tower)
    };
};
struct HeelSetup { HeelLaw law; HeelSettings settings; sea::SeaSettings waves; sea::SpraySettings spray; int greenQuality; };
HeelSetup readHeelSetup() {                                                  // [heel] of bsp_ultra.ini, once
    HeelSetup s;
    HeelSettings& p = s.settings;
    s.law.isOn = ultra::IniInt("heel", "model", 1) != 0;
    s.law.subFade = ultra::IniInt("heel", "sub_waveroll", 1) != 0;
    p.scale = ultra::IniFloat("heel", "scale", p.scale);
    p.inward = ultra::IniFloat("heel", "inward", p.inward);
    p.speedLoss = ultra::IniFloat("heel", "speed_loss", p.speedLoss);
    p.commandDamping = ultra::IniFloat("heel", "zeta_cmd", p.commandDamping);
    p.bodyDamping = ultra::IniFloat("heel", "zeta_body", p.bodyDamping);
    p.feedback = ultra::IniFloat("heel", "fb", p.feedback);
    p.limitTurn = ultra::IniInt("heel", "turn_limit", 1) != 0;
    sea::SeaSettings& w = s.waves;
    w.isOn = s.law.isOn && ultra::IniInt("heel", "sea", 0) != 0;
    w.hsPerSize = ::game::ocean::sea_state::hsPerSize();                     // [heel] sea_hs, the same number the picture uses ([ocean] sea_match)
    w.slopeShare = ultra::IniFloat("heel", "sea_slope", w.slopeShare);
    w.scale = ultra::IniFloat("heel", "sea_scale", w.scale);
    w.rollZeta = sea::clampedTo(ultra::IniFloat("heel", "sea_zeta_roll", w.rollZeta), 0.02f, 2.0f);
    w.pitchZeta = sea::clampedTo(ultra::IniFloat("heel", "sea_zeta_pitch", w.pitchZeta), 0.02f, 2.0f);
    w.mostRollDegrees = sea::clampedTo(ultra::IniFloat("heel", "sea_most_roll", w.mostRollDegrees), 0.0f, 45.0f);
    w.mostPitchDegrees = sea::clampedTo(ultra::IniFloat("heel", "sea_most_pitch", w.mostPitchDegrees), 0.0f, 20.0f);
    s.law.sea = w.isOn;
    s.greenQuality = ultra::IniInt("sea_fx", "green_water", 1)
        ? std::clamp(ultra::IniInt("sea_fx", "green_water_q", 2), 0, 2) : -1;
    s.spray.isOn = w.isOn && ultra::IniInt("heel", "spray", 0) != 0;
    static const char* const kKeys[kHeelKinds] = {"type_BB", "type_CA", "type_CL", "type_DD", "type_CV", "type_AP", "type_LS", "type_PT", "type_SS", "type_SSDIVE"};
    for (int k = 0; k < kHeelKinds; ++k) {                                   // type_DD=gm_b,arm_b,r_l,cap_deg[,t_roll]
        char text[96] = {};
        ultra::IniString("heel", kKeys[k], "", text, sizeof text);
        if (!text[0]) continue;
        HeelKindData& d = p.kinds[k];
        float f[5] = {d.gmToBeam, d.armToBeam, d.radiusToLength, d.mostDegrees, d.rollSeconds};
        const int n = std::sscanf(text, "%f,%f,%f,%f,%f", &f[0], &f[1], &f[2], &f[3], &f[4]);
        if (n >= 4 && f[0] > 0 && f[2] > 0 && f[3] >= 0) d = {f[0], f[1], f[2], f[3], n == 5 ? f[4] : d.rollSeconds};
        else ultra::Log("heel2: [heel] %s='%s' ignored (need gm_b,arm_b,r_l,cap_deg[,t_roll])", kKeys[k], text);
    }
    ultra::Log("hydro: heel %s, sub_waveroll %d, scale %.2f inward %.2f speed_loss %.2f zeta %.2f/%.2f fb %.2f turn_limit %d", s.law.isOn ? "HEEL2" : "of the exe patch",
               s.law.subFade, p.scale, p.inward, p.speedLoss, p.commandDamping, p.bodyDamping, p.feedback, p.limitTurn);
    ultra::Log("hydro: sea %s, hs %.2f/size slope %.2f scale %.2f zeta %.2f/%.2f most %.0f/%.0f deg", w.isOn ? "by hull (sea_motion.h)" : "of the exe patch WAVEROLL",
               w.hsPerSize, w.slopeShare, w.scale, w.rollZeta, w.pitchZeta, w.mostRollDegrees, w.mostPitchDegrees);
    const sea::SpraySettings& b = s.spray;
    ultra::Log("hydro: sea spray %d (needs sea=1): bow down > %.1f m/s, ahead > %.0f m/s, cos < %.1f, one per ship per %.0f s, within %.0f m of the player's unit, at most %d alive, effect %d",
               b.isOn, b.leastBowSpeed, b.leastForward, b.mostHeadingCos, b.leastGap, b.reach, sea::kMostSprays, kBowSprayEffect);
    return s;
}
HeelSetup& setup() { static HeelSetup s = readHeelSetup(); return s; }

// ---- [sinking] of bsp_ultra.ini, once. Off unless physics=1, and only with HEEL2: the old heel law has nothing that could stand the hull at a list.
sinking::Settings readSinkingSetup() {
    sinking::Settings s;
    const bool wanted = ultra::IniInt("sinking", "physics", 0) != 0;
    if (wanted && !setup().law.isOn) {
        ultra::Log("sinking: [sinking] physics=1 needs [heel] model=1: off");
        return s;
    }
    s.isOn = wanted;
    s.listScale = clamped(ultra::IniFloat("sinking", "list_scale", s.listScale), 0.0f, 4.0f);
    s.trimScale = clamped(ultra::IniFloat("sinking", "trim_scale", s.trimScale), 0.0f, 4.0f);
    s.counterFlood = ultra::IniInt("sinking", "counter_flood", s.counterFlood ? 1 : 0) != 0;
    s.counterRate = clamped(ultra::IniFloat("sinking", "counter_rate", s.counterRate), 0.0f, 0.1f);
    s.pumpRate = clamped(ultra::IniFloat("sinking", "pump_rate", s.pumpRate), 0.0f, 0.1f);
    s.counterStartDegrees = clamped(ultra::IniFloat("sinking", "counter_start_deg", s.counterStartDegrees), 0.0f, 45.0f);
    s.fateSeconds = clamped(ultra::IniFloat("sinking", "fate_seconds", s.fateSeconds), 1.0f, 600.0f);
    s.capsizeFinalDegrees = clamped(ultra::IniFloat("sinking", "capsize_final_deg", s.capsizeFinalDegrees), 0.0f, 85.0f);   // heel2 commands at most 1.5 rad
    s.plungeFinalDegrees = clamped(ultra::IniFloat("sinking", "plunge_final_deg", s.plungeFinalDegrees), 0.0f, 60.0f);
    static const char* const kKeys[sinking::kKinds] = {"type_BB", "type_CA", "type_CL", "type_DD", "type_CV", "type_AP", "type_LS", "type_PT", "type_SS"};
    for (int k = 0; k < sinking::kKinds; ++k) {                              // type_DD=gm_b,gml_l,arm_b,free_surface,capsize_deg,plunge_deg,least_share,lost_speed
        char text[160] = {};
        ultra::IniString("sinking", kKeys[k], "", text, sizeof text);
        if (!text[0]) continue;
        float f[8] = {};
        const int n = std::sscanf(text, "%f,%f,%f,%f,%f,%f,%f,%f", &f[0], &f[1], &f[2], &f[3], &f[4], &f[5], &f[6], &f[7]);
        const bool fits = n == 8 && f[0] > 0.0f && f[1] > 0.0f && f[2] >= 0.0f && f[3] >= 0.0f && f[3] <= 1.0f && f[4] > 0.0f && f[4] < 90.0f && f[5] > 0.0f &&
                          f[5] < 90.0f && f[6] >= 0.0f && f[6] <= 1.0f && f[7] >= 0.0f && f[7] <= 1.0f;
        if (fits) s.kinds[k] = {f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7]};
        else ultra::Log("sinking: [sinking] %s='%s' ignored (need gm_b,gml_l,arm_b,free_surface,capsize_deg,plunge_deg,least_share,lost_speed)", kKeys[k], text);
    }
    ultra::Log("sinking: physics %d, list x %.2f trim x %.2f, counter_flood %d at %.4f/s from %.1f deg, pumps %.4f/s, fate %.0f s to capsize %.0f / plunge %.0f deg",
               s.isOn, s.listScale, s.trimScale, s.counterFlood, s.counterRate, s.counterStartDegrees, s.pumpRate, s.fateSeconds, s.capsizeFinalDegrees,
               s.plungeFinalDegrees);
    return s;
}

HeelKind heelKindOf(s32 kind, bool isSubmarine, float length) {
    if (isSubmarine || kind == static_cast<s32>(Kind::Submarine)) return kHeelSS;
    switch (kind) {
    case 7: return kHeelDD;
    case 9: return kHeelCV;
    case 10: return length >= 170.0f ? kHeelCA : kHeelCL;
    case 11: return kHeelAP;
    case 12: return kHeelLS;
    case 13: return kHeelBB;
    case 14: return kHeelPT;
    default: break;
    }
    if (length < 40.0f) return kHeelPT;                                      // a kind without a row: by its length
    if (length < 130.0f) return kHeelDD;
    if (length < 170.0f) return kHeelCL;
    if (length < 215.0f) return kHeelCA;
    return kHeelBB;
}

struct HeelState {                                                           // one per ship
    bool isValid;
    u32 lastStep;
    HeelKind kind;
    s32 unitKind;
    float commanded, commandedRate;                                          // phi_c (rad) and its rate
    float lastTurn, turnChange;                                              // turn rate counted, and its filtered change per second
    sea::Oscillator seaRoll, seaPitch;                                       // [heel] sea=1: the angles the waves give (rad), added to phi_c / the pitch
    sea::GreenWater green;
    float sinceSpray;                                                        // [heel] spray=1: game seconds since its last bow spray
    sea::Plunges plunges;                                                    // [heel] spray=1: how hard the plunge going on is (sea_motion.h)
    float floodRoll, floodTrim;                                              // [sinking]: the list and trim of the water as heel2 uses them now (slewed, rad)
};
ShipMemory<HeelState> heelStates;

// ---- what the spray rule met (B20.8 event lines): plunges of ships fast enough in a head or bow sea, the asks, the fastest such bow; heel2 counts
// in the physics jobs (atomics), startBowSprays tells a summary every 60 s of game time (a clock that went back = a new mission: counts start again)
struct SprayCounts { std::atomic<unsigned> plunges{0}, headSea{0}; std::atomic<float> fastestBow{0.0f}, feltHs{0.0f}; };
SprayCounts& sprayCounts() { static SprayCounts c; return c; }
void countPlunge(bool isHeadSea, float bowSpeed) {
    SprayCounts& c = sprayCounts();
    c.plunges.fetch_add(1, std::memory_order_relaxed);
    if (!isHeadSea) return;
    c.headSea.fetch_add(1, std::memory_order_relaxed);
    float most = c.fastestBow.load(std::memory_order_relaxed);
    while (bowSpeed > most && !c.fastestBow.compare_exchange_weak(most, bowSpeed, std::memory_order_relaxed)) {}
}

// ---- bow sprays asked for in the physics jobs; startBowSprays makes them on the main step (never an effect from a worker, as fx/water_rounds.cpp)
// front, side: the ship's way and its starboard, flat; intensity 0 = a bow spray, else green water; deck: metres from the place up to the deck
struct SprayAsk { Vec3 place, front, side; float speed, halfBeam, deck, intensity; u32 kind; };
constexpr int kMostAsks = 64;                                                // in one step, all ships together
struct SprayAsks {
    std::mutex lock;
    SprayAsk items[kMostAsks];
    int count = 0;
};
SprayAsks& sprayAsks() { static SprayAsks a; return a; }
void askForSpray(const SprayAsk& ask) {
    SprayAsks& a = sprayAsks();
    const std::lock_guard<std::mutex> guard(a.lock);
    if (a.count < kMostAsks) a.items[a.count++] = ask;   // full: this one is left out
}
}  // namespace

const HeelLaw& heelLaw() { return setup().law; }
const sinking::Settings& sinkingSettings() { static const sinking::Settings s = readSinkingSetup(); return s; }
sinking::Kind sinkingKindOf(s32 unitKind, bool isSubmarine, float length) {
    static_assert(kHeelBB == sinking::kBB && kHeelDD == sinking::kDD && kHeelSS == sinking::kSS, "sinking.h counts the kinds as HeelKind");
    return static_cast<sinking::Kind>(heelKindOf(unitKind, isSubmarine, length > 1.0f ? length : 1.0f));   // never kHeelDiving
}

// ---- the main step (scene/step_jobs.cpp, after the buoyancy step; now = its game time): the bow sprays and the green water asked for since the last
// step, started by the effect start of aam_lock.cpp. The distance is taken from the unit the player steers ([game + 1ED4h] +FCh), the place the game's
// own effects measure their reach from (effects/part_kinds.cpp); its place may be one step old, which does not matter for 3 km.
namespace {
struct Tally {                                                               // of one kind, since the mission began: near + far = the asks
    u32 near = 0, started = 0, refused = 0, far = 0;
};
// the effect's y axis is the way its water flies (particle_births.cpp startFromCone); the start wants the z axis, a quarter turn below it
bool throwWater(s32 effect, const Vec3& place, const Vec3& way) {
    const float flat = std::sqrt(way.x * way.x + way.z * way.z), size = std::sqrt(dot(way, way));
    if (!(flat > 1e-3f) || !isNumber(size)) return false;
    const float up = way.y / size, out = flat / size;
    return ::weapons::missile::aam::playEffect(effect, place, {way.x / flat * up, -out, way.z / flat * up});
}
// two fans, one to each side: out, some way ahead with the ship (the ship then runs under them: they go aft over the deck), and up
// from: how far out it starts, of half the beam (inside the hull nobody sees it)
bool throwFans(s32 effect, const SprayAsk& ask, float from, float ahead, float up, float rise) {
    bool isThrown = true;
    for (float sign : {-1.0f, 1.0f})
        isThrown = throwWater(effect, ask.place + ask.side * (sign * from * ask.halfBeam) + Vec3{0, rise, 0}, ask.side * sign + ask.front * ahead + Vec3{0, up, 0}) && isThrown;
    return isThrown;
}
bool startSpray(const SprayAsk& ask) { return throwFans(kBowSprayEffect, ask, 0.5f, 0.8f, 0.9f, 0.5f); }
bool startGreenWater(const SprayAsk& ask, int quality) {
    // the sheet on the deck: upright, its place just inside the stem; a heavy sea sends a second one behind it (quality 2)
    bool isThrown = ::weapons::missile::aam::playEffect(kGreenWaterEffect, ask.place - ask.front * 2.0f + Vec3{0, ask.deck, 0}, ask.front * -1.0f);
    if (quality > 0) isThrown = throwFans(kGreenSprayEffect, ask, 0.3f, 0.5f, 0.8f, 0.5f * ask.deck) && isThrown;
    if (quality > 1 && ask.intensity > 0.6f) ::weapons::missile::aam::playEffect(kGreenWaterEffect, ask.place + ask.front * 3.0f + Vec3{0, ask.deck, 0}, ask.front * -1.0f);
    return isThrown;
}
sea::SprayRoom rooms[2];
Tally sprays, greens;
float lastTold = -1.0f;
bool toldMissing[2] = {};
const ::game::mission_end::Registered kSprayEnd("bow sprays", nullptr, +[] {
    heelStates.clear();
    auto& a = sprayAsks();
    std::lock_guard guard(a.lock);
    a.count = 0;
    for (auto& room : rooms) room = sea::SprayRoom{};
    sprays = {}; greens = {}; lastTold = -1.0f;
    toldMissing[0] = toldMissing[1] = false;
    auto& c = sprayCounts();
    c.plunges = 0; c.headSea = 0; c.fastestBow = 0.0f;
});
void tellSummary(float now, const Tally& spray, const Tally& green, int greenMost) {
    const SprayCounts& c = sprayCounts();
    const float reach = setup().spray.reach;
    ultra::Log("hydro: sea spray summary at %.0f s: ships feel Hs %.2f m; %u plunges, %u of them at > %.0f m/s into a head or bow sea (fastest bow "
               "down %.2f m/s, needs r x %.1f), %u asks, %u started, %u farther than %.0f m from the player's unit, %u over the cap of %d",
               now, c.feltHs.load(std::memory_order_relaxed), c.plunges.load(std::memory_order_relaxed), c.headSea.load(std::memory_order_relaxed),
               setup().spray.leastForward, c.fastestBow.load(std::memory_order_relaxed), setup().spray.leastBowSpeed, spray.near + spray.far,
               spray.started, spray.far, reach, spray.refused, sea::kMostSprays);
    ultra::Log("hydro: green water summary at %.0f s: ships feel Hs %.2f m; within %.0f m of the player's unit %u asked, %u started, %u refused by the cap of %d; %u farther",
               now, c.feltHs.load(std::memory_order_relaxed), reach, green.near, green.started, green.refused, greenMost, green.far);
}
}  // namespace
void startBowSprays(float now) {
    const int quality = setup().greenQuality;
    if (!setup().spray.isOn && quality < 0) return;
    const int greenMost = quality < 0 ? 0 : 1 << quality;                    // ships with green water at once: 1, 2 or 4, of 1, 3 or 4 effects each
    if (now + 1.0f < lastTold) {                                             // a new mission
        SprayCounts& c = sprayCounts();
        c.plunges = 0; c.headSea = 0; c.fastestBow = 0.0f; sprays = {}; greens = {}; toldMissing[0] = toldMissing[1] = false; lastTold = now;
    }
    if (lastTold < 0.0f) lastTold = now;
    if (now - lastTold >= 60.0f) { lastTold = now; tellSummary(now, sprays, greens, greenMost); }
    SprayAsk todo[kMostAsks];
    int n = 0;
    {
        SprayAsks& a = sprayAsks();
        const std::lock_guard<std::mutex> guard(a.lock);
        n = a.count;
        for (int i = 0; i < n; ++i) todo[i] = a.items[i];
        a.count = 0;
    }
    if (!n) return;
    const sea::SpraySettings& spray = setup().spray;
    const ::effects::World* const world = owners::game<Ref<::effects::World>>().get();
    const ::effects::Target* const player = world ? world->player.get() : nullptr;
    if (!player) return;
    const Vec3 eye = player->place;
    for (int i = 0; i < n; ++i) {
        const SprayAsk& ask = todo[i];
        const bool isGreen = ask.intensity > 0;
        Tally& tally = isGreen ? greens : sprays;
        sea::SprayRoom& room = rooms[isGreen];
        const float life = isGreen ? kGreenLife : spray.life;
        const Vec3 way = ask.place - eye;
        if (!(dot(way, way) < spray.reach * spray.reach)) { ++tally.far; continue; }
        ++tally.near;
        if ((isGreen && room.alive(now, life) >= greenMost) || !room.take(now, life)) { ++tally.refused; continue; }
        if (!(isGreen ? startGreenWater(ask, quality) : startSpray(ask))) {  // not loaded in this mission: no Effects row
            if (!toldMissing[isGreen]) { toldMissing[isGreen] = true; ultra::Log("hydro: %s is not loaded in this mission: nothing is started", isGreen ? "green water: effect 1100 GreenWaterBow or 1101 GreenWaterSpray" : "sea spray: effect 952 SeaSprayBow"); }
            continue;
        }
        const u32 before = tally.started++;
        if (before % (isGreen ? 10 : 200) != 0 && !(isGreen && before < 60)) continue;   // the first 60 waves over a bow each, for the judge's pictures
        if (isGreen)
            ultra::Log("hydro: green water %u at %.0f %.0f %.0f, ship kind %u, %.1f m/s, deck %.1f m above the still water, how hard %.2f", tally.started, ask.place.x, ask.place.y, ask.place.z,
                       ask.kind, ask.speed, ask.place.y + ask.deck, ask.intensity);
        else
            ultra::Log("hydro: sea spray %u at %.0f %.0f %.0f, %u far from the player's unit, %u over the cap of %d",
                       tally.started, ask.place.x, ask.place.y, ask.place.z, tally.far, tally.refused, sea::kMostSprays);
    }
}
void setHeelLawForTest(const HeelLaw& law) { setup().law = law; setup().waves.isOn = law.isOn && law.sea; }

float submergedShare(float meanAbove, float meanHeight) {
    const float height = meanHeight > 0.5f ? meanHeight : 0.5f;
    const float x = -meanAbove / (0.5f * height);
    if (!(x > 0.0f)) return 0.0f;
    if (x >= 1.0f) return 1.0f;
    return x * x * (3.0f - 2.0f * x);
}

Vec3 oldHeel(const HullInWater& hull) {
    const Turn& axes = hull.pose->turn;
    float push = dot(hull.spin, axes.up) * dot(hull.speed, axes.front);      // turn rate x forward speed
    push = push < kOldHeelMostTurn ? push : kOldHeelMostTurn;
    push = push > -kOldHeelMostTurn ? push : -kOldHeelMostTurn;
    const float lean = axes.right.y * kOldHeelLeanLimit;
    const float left = clamped(push >= 0.0f ? 1.0f - lean : 1.0f + lean, 0.0f, 1.0f);   // what is left of the push at this lean
    return axes.front * (push * left * kOldHeelStrength * hull.mass);
}

Vec3 waveRoll(const HullInWater& hull, u32 phase, bool fadeUnderWater) {
    float size = global<float>(::game::exe::var::weather::waveHeight) * kWaveFromHeight * static_cast<float>(std::sqrt(static_cast<double>(global<float>(::game::exe::var::weather::choppiness) * kWaveFromChop)));
    if (global<u8>(::game::exe::var::weather::isRaining)) size *= kWaveInRain;
    size = clamped(size - kWaveCalm, 0.0f, kWaveMost);
    if (fadeUnderWater && hull.isSubmarine) size *= 1.0f - submergedShare(hull.meanAbove, hull.meanHeight);
    if (!(size > 0.0f)) return {};
    size *= hull.mass;
    const double now = static_cast<double>(static_cast<int64_t>(global<u64>(kComputerClock))), at = static_cast<double>(phase);
    const float roll = size * kRollStrength * static_cast<float>(std::sin(now * kRollPerTick + at * kRollPerPhase));
    const float pitch = size * kPitchStrength * static_cast<float>(std::sin(now * kPitchPerTick + at * kPitchPerPhase));
    return hull.pose->turn.front * roll + hull.pose->turn.right * pitch;
}

s32 kindOf(Unit* unit) {
    static constexpr Kind kKinds[] = {Kind::Submarine, kTorpedoBoat, kLandingShip, kCargo, Kind::AirfieldShip, kBattleship, kCruiser, kDestroyer};
    for (Kind k : kKinds) if (unit->is(k)) return static_cast<s32>(k);
    return 0;
}

Vec3 heel2(HullBody* controller, Ship* ship, const HullInWater& hull) {
    const HeelSettings& p = setup().settings;
    const s32 n = hull.count;
    if (n <= 0 || !(hull.seconds >= 0.0f)) return {};
    bool isNew;
    HeelState& state = heelStates.of(controller, ship, simulationStep(), isNew);
    if (isNew) state.unitKind = kindOf(ship);
    const Turn& axes = hull.pose->turn;
    const bool isSub = hull.isSubmarine;

    // ---- stiffness of the game's buoyancy against a roll, draught, height, how far under water. The buoyancy of an element grows with its depth by
    //      strength (1 + mix): mix = 0.5 for a ship, 0 for a submarine; its arm is the sideways place
    const float shapeFactor = isSub ? 1.0f : 1.5f;
    float stiffness = 0.0f, pitchStiffness = 0.0f, sumDraught = 0.0f, sumHeight = 0.0f, sumAbove = 0.0f, widest = 0.0f, bowZ = 0.0f, bowDeck = 0.0f;
    for (s32 i = 0; i < n; ++i) {
        const HullElement& e = hull.elements[i];
        const float x = e.place.x, z = e.place.z;
        if (i == 0 || z > bowZ) { bowZ = z; bowDeck = e.place.y; }              // the foremost element: its deck is the height of the bow
        stiffness += e.strength * shapeFactor * (x * x);
        pitchStiffness += e.strength * shapeFactor * (z * z);
        sumDraught += e.waterline - e.keel;
        sumHeight += e.deck - e.keel;
        widest = std::max(widest, std::fabs(x));
        if (isSub) sumAbove += hull.pose->toWorld(e.place).y - hull.waterHeights[i];
    }
    const float count = static_cast<float>(n);
    const float draught = std::max(sumDraught / count, 0.1f), height = std::max(sumHeight / count, 0.2f);
    const float length = std::max(hull.length, 1.0f), beam = hull.width > 0.1f ? hull.width : std::max(2.0f * widest, 0.2f);
    const float under = isSub ? submergedShare(sumAbove / count, height) : 0.0f;

    // ---- start again when new, of another kind, or after a jump of more than 20 steps (1 s) or backwards (a new mission)
    const HeelKind kind = heelKindOf(state.unitKind, isSub, length);
    const u32 step = static_cast<u32>(stepNumber());
    bool reset = !state.isValid || state.kind != kind, advance = true;
    if (!reset) {
        const u32 gap = step - state.lastStep;
        if (gap == 0) advance = false;                                       // called again in the same step: the filters stay
        else if (gap > 20u) reset = true;
    }
    const float rightY = clamped(axes.right.y, -0.999f, 0.999f);
    const float lean = steadyAtan(rightY / std::sqrt(1.0f - rightY * rightY));

    // ---- the turn
    const HeelKindData& own = p.kinds[kind];
    const HeelKindData& diving = p.kinds[kHeelDiving];
    const float forward = dot(hull.speed, axes.front), turn = dot(hull.spin, axes.up), rollRate = dot(hull.spin, axes.front);
    const float rudder = clamped(std::fabs(controller->rudder), 0.0f, 1.0f);
    const float radiusToLength = std::max(mix(own.radiusToLength, diving.radiusToLength, under), 0.3f);
    float turnSize = std::fabs(turn);
    if (p.limitTurn) turnSize = std::min(turnSize, std::fabs(forward) * rudder / (radiusToLength * length));
    const float counted = turn < 0.0f ? -turnSize : turnSize;
    if (reset) { state.lastTurn = counted; state.turnChange = 0.0f; }
    const float dt = hull.seconds;
    if (advance && !reset && dt > 0.0f) state.turnChange += ((counted - state.lastTurn) / dt - state.turnChange) * std::min(1.0f, dt);   // filtered over 1 s
    state.lastTurn = counted;
    const float keptSpeed = clamped(1.0f - p.speedLoss * rudder, 0.2f, 1.0f);
    const float sideways = keptSpeed * keptSpeed * forward * counted - p.inward * 0.125f * length * state.turnChange * (forward < 0.0f ? -1.0f : 1.0f);

    // ---- the lean it settles at
    const float ratio = mix(own.armToBeam / std::max(own.gmToBeam, 1e-3f), diving.armToBeam / std::max(diving.gmToBeam, 1e-3f), under) * p.scale;
    const float most = mix(own.mostDegrees, diving.mostDegrees, under) * (kPi / 180.0f);
    const float settled = clamped(steadyAtan(sideways / kGravity * ratio), -most, most);

    // ---- roll period: IMO T = 2 C B / sqrt(GM), C = 0.373 + 0.023 B/d - 0.043 L/100
    float onWater = own.rollSeconds;
    if (!(onWater > 0.0f)) {
        const float gm = std::max(own.gmToBeam * beam, 0.05f);
        const float c = clamped(0.373f + 0.023f * clamped(beam / draught, 1.5f, 5.0f) - 0.043f * (length / 100.0f), 0.25f, 0.5f);
        onWater = 2.0f * c * beam / std::sqrt(gm);
    }
    float underWater = diving.rollSeconds;
    if (!(underWater > 0.0f)) underWater = 0.8f * beam / std::sqrt(std::max(diving.gmToBeam * beam, 0.02f));
    const float period = clamped(mix(onWater, underWater, under), 2.0f, 30.0f), w = 2.0f * kPi / period;

    // ---- [heel] sea=1: the roll and pitch the sea gives this hull (sea_motion.h), on the game's clock
    const sea::SeaSettings& seaSet = setup().waves;
    if (reset) state.green = {};
    const bool green = !isSub && setup().greenQuality >= 0;
    ::game::ocean::sea_state::Now now{};
    if (advance && dt > 0 && (green || (seaSet.isOn && !reset))) {
        using namespace ::game::exe::var;
        now = ::game::ocean::sea_state::now(global<float>(weather::waveHeight), global<float>(weather::choppiness),
                                             global<u8>(weather::isRaining) != 0, seaSet);
    }
    // ---- where the bow throws water, and the ship's flat axes for it
    const auto askAtStem = [&](float share, float intensity) {
        const float flat = std::sqrt(axes.front.x * axes.front.x + axes.front.z * axes.front.z);
        if (!(flat > 1e-3f)) return;
        const Vec3 front{axes.front.x / flat, 0.0f, axes.front.z / flat}, deck = hull.pose->toWorld({0.0f, bowDeck, share * length});
        const float water = std::min(openSeaHeight(deck.x, deck.z) + sea::bowWaveOf(forward, length, beam, hull.mass), deck.y);
        askForSpray({{deck.x, water, deck.z}, front, {front.z, 0.0f, -front.x}, forward, 0.5f * beam, deck.y - water, intensity, static_cast<u32>(kind)});
    };
    if (advance && dt > 0 && green) {
        const sea::GreenWaterRule rule;
        const float hs = ::game::ocean::sea_state::feltOf(now.sea, ::game::ocean::sea_state::shownHs.load(std::memory_order_relaxed), seaSet).hs;
        const float headingCos = now.headingCosOf(axes.front.x, axes.front.z);
        float over = 1.0f;                                                   // no sea to ship: as under water, so that nothing starts when that changes
        if (hs > rule.leastHs && forward > rule.leastSpeed && headingCos < rule.mostHeadingCos) {
            const Vec3 stem = hull.pose->toWorld({0.0f, bowDeck, bowZ});
            over = openSeaHeight(stem.x, stem.z) + sea::bowWaveOf(forward, length, beam, hull.mass) - stem.y;
        }
        const float intensity = state.green.step(dt, hs, forward, headingCos, over, rule);
        if (intensity > 0) askAtStem(0.5f, intensity);
    }
    if (seaSet.isOn) {
        if (reset) {                                                         // ships do not roll together: a phase from the controller's place
            const float phase = static_cast<float>(seedOf(controller) >> 6 & 255) * (sea::kTwoPi / 256.0f) - sea::kPi;
            state.seaRoll = {0.0f, 0.0f, phase};
            state.seaPitch = {0.0f, 0.0f, sea::wrapPhase(phase + 0.5f * sea::kPi)};
            state.sinceSpray = 0.0f;
            state.plunges = {};
        } else if (advance && dt > 0.0f) {
            ::game::ocean::sea_state::tellShipsSea(now);                     // the picture is pulled towards it ([ocean] sea_match)
            const sea::Sea s = ::game::ocean::sea_state::feltOf(now.sea, ::game::ocean::sea_state::shownHs.load(std::memory_order_relaxed), seaSet);   // and the ships feel what it shows
            sprayCounts().feltHs.store(s.hs, std::memory_order_relaxed);
            const float headingCos = now.headingCosOf(axes.front.x, axes.front.z);
            const float fade = heelLaw().subFade ? 1.0f - under : 1.0f;     // a diving submarine leaves the waves
            const sea::Forcing f = sea::forcingOf(s, beam, length, forward, headingCos, seaSet.scale * fade);
            sea::step(state.seaRoll, f.roll, w, seaSet.rollZeta, f.frequency, dt, seaSet.mostRollDegrees * sea::kDegree);
            sea::step(state.seaPitch, f.pitch, sea::kTwoPi / sea::pitchPeriodOf(length), seaSet.pitchZeta, f.frequency, dt, seaSet.mostPitchDegrees * sea::kDegree);
            const sea::SpraySettings& spray = setup().spray;
            state.sinceSpray = std::min(state.sinceSpray + dt, 1000.0f);
            const unsigned plungesBefore = state.plunges.count;
            const float plunge = state.plunges.next(sea::bowSpeedOf(state.seaPitch, length), seedOf(controller) >> 4);
            if (spray.isOn && state.plunges.count != plungesBefore) {         // a new plunge: counted for the summary line
                countPlunge(forward > spray.leastForward && headingCos < spray.mostHeadingCos,   // with the amplitude of its bow speed (sine)
                            0.5f * length * std::sqrt(state.seaPitch.rate * state.seaPitch.rate + f.frequency * f.frequency * state.seaPitch.angle * state.seaPitch.angle));
            }
            if (sea::spraysNow(state.seaPitch, length, forward, headingCos, state.sinceSpray, spray, plunge)) {   // at front x bowShare L
                state.sinceSpray = 0.0f;
                askAtStem(spray.bowShare, 0.0f);
            }
        }
    } else {
        state.seaRoll = state.seaPitch = {0.0f, 0.0f, 0.0f};
    }

    // ---- [sinking] physics=1: the list and trim of the water (hydro.cpp). A diving submarine leaves them as it leaves the waves. They move at most
    //      kFloodSlew a second: the water of one step, a counter-flood or the fate at death may change the wanted angle at once, the hull follows smoothly
    const bool hasFlood = hull.hasFlood && isNumber(hull.floodList) && isNumber(hull.floodTrim);
    const float floodRollWanted = hasFlood ? hull.floodList * (1.0f - under) : 0.0f, floodTrimWanted = hasFlood ? hull.floodTrim * (1.0f - under) : 0.0f;
    if (reset) { state.floodRoll = floodRollWanted; state.floodTrim = floodTrimWanted; }
    else if (advance && dt > 0.0f && (state.floodRoll != floodRollWanted || state.floodTrim != floodTrimWanted)) {
        const float slew = kFloodSlew * dt;
        state.floodRoll = clamped(floodRollWanted, state.floodRoll - slew, state.floodRoll + slew);
        state.floodTrim = clamped(floodTrimWanted, state.floodTrim - slew, state.floodTrim + slew);
    }
    const bool floods = state.floodRoll != 0.0f || state.floodTrim != 0.0f;  // false: every number below as without [sinking]

    // ---- the commanded lean follows the settled one (semi-implicit Euler: stable at 0.05 s and a period of 2 s or more)
    if (reset) { state.commanded = clamped(floods ? lean - state.floodRoll : lean, -most, most); state.commandedRate = 0.0f; }   // the water's part of the lean is not the turn's
    else if (advance && dt > 0.0f) {
        state.commandedRate += (w * w * (settled - state.commanded) - 2.0f * p.commandDamping * w * state.commandedRate) * dt;
        state.commanded += state.commandedRate * dt;
        if (state.commanded > most) { state.commanded = most; state.commandedRate = std::min(state.commandedRate, 0.0f); }
        if (state.commanded < -most) { state.commanded = -most; state.commandedRate = std::max(state.commandedRate, 0.0f); }
    }

    // ---- the torque about the forward axis
    const float inverseInertia = motionOf(controller)->inverseInertia.z;
    const float inertia = inverseInertia > 0.0f && isNumber(inverseInertia) ? 1.0f / inverseInertia : hull.mass * (beam * beam + height * height) / 12.0f;
    const float ownStiffness = (1.0f - under) * stiffness, addedStiffness = under * inertia * (w * w) + p.feedback * ownStiffness;
    const float damping = 2.0f * p.bodyDamping * std::sqrt(std::max(ownStiffness + addedStiffness, 0.0f) * inertia);
    // the flood list may go further than the turn and the sea: a capsize is stood at up to 1.5 rad (steadySin holds to pi / 2); the limit grows with it,
    // never by a jump
    const float rollLimit = floods ? clamped(std::fabs(state.floodRoll) + 0.3f, 1.2f, 1.5f) : 1.2f;
    const float commandedAll = floods ? clamped(state.commanded + state.seaRoll.angle + state.floodRoll, -rollLimit, rollLimit)
                                      : clamped(state.commanded + state.seaRoll.angle, -1.2f, 1.2f);
    const float commandedAllRate = state.commandedRate + state.seaRoll.rate;
    const float sinCommanded = steadySin(commandedAll);
    // sinkfix (23.12): a capsizing wreck is no longer pushed on past its commanded roll (sinking.h standShare: it spun round as it sank)
    const float stand = floods ? sinking::standShare(sinking::fullRollOf(axes.right.y, axes.up.y), commandedAll) : 1.0f;
    const float torque = ownStiffness * sinCommanded * stand + addedStiffness * (sinCommanded - rightY) - damping * (rollRate - commandedAllRate);
    // the pitch the sea gives: as the roll, the game's own buoyancy (pitchStiffness) stands the hull at that angle; the rate term leads it. Only a
    // feed-forward: the game's own pitch damping is left alone (a diving submarine's planes keep their say). Positive = bow up: a turn about
    // -right lifts the front (front x right = up, the sign HEEL2's roll uses). [sinking]: the trim of the water is stood at the same way, added to the
    // sea's angle; the rate term stays the sea's alone (the slew is slow, the game's damping takes it)
    float pitchTorque = 0.0f;
    if ((seaSet.isOn && (state.seaPitch.angle != 0.0f || state.seaPitch.rate != 0.0f)) || state.floodTrim != 0.0f) {
        const float inversePitch = motionOf(controller)->inverseInertia.x;
        const float pitchInertia = inversePitch > 0.0f && isNumber(inversePitch) ? 1.0f / inversePitch : hull.mass * (length * length + height * height) / 12.0f;
        const float ownPitch = (1.0f - under) * pitchStiffness;
        const float pitchAngle = state.floodTrim != 0.0f ? state.seaPitch.angle + state.floodTrim : state.seaPitch.angle;
        pitchTorque = ownPitch * steadySin(pitchAngle) + 2.0f * p.bodyDamping * std::sqrt(std::max(ownPitch, 0.0f) * pitchInertia) * state.seaPitch.rate;
        if (!isNumber(pitchTorque)) { pitchTorque = 0.0f; state.seaPitch = {0.0f, 0.0f, 0.0f}; state.floodTrim = 0.0f; }
    }
    state.isValid = true;
    state.lastStep = step;
    state.kind = kind;
    if (!isNumber(torque) || !isNumber(state.commanded) || !isNumber(state.floodRoll)) { state.isValid = false; return {}; }   // broken numbers: nothing now, start again next time
    return axes.front * torque - axes.right * pitchTorque;
}
}  // namespace ships::hydro
