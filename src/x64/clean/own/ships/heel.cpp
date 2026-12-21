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
#include "hydro.h"
#include "sea_motion.h"
#include "../ocean/sea_state.h"

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void IniString(const char*, const char*, const char*, char*, unsigned); void Log(const char*, ...); }

namespace ships::hydro {
namespace {
constexpr float kGravity = 9.81f;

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
struct HeelSetup { HeelLaw law; HeelSettings settings; sea::SeaSettings waves; };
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
    w.hsPerSize = ultra::IniFloat("heel", "sea_hs", w.hsPerSize);
    w.slopeShare = ultra::IniFloat("heel", "sea_slope", w.slopeShare);
    w.scale = ultra::IniFloat("heel", "sea_scale", w.scale);
    w.rollZeta = sea::clampedTo(ultra::IniFloat("heel", "sea_zeta_roll", w.rollZeta), 0.02f, 2.0f);
    w.pitchZeta = sea::clampedTo(ultra::IniFloat("heel", "sea_zeta_pitch", w.pitchZeta), 0.02f, 2.0f);
    w.mostRollDegrees = sea::clampedTo(ultra::IniFloat("heel", "sea_most_roll", w.mostRollDegrees), 0.0f, 45.0f);
    w.mostPitchDegrees = sea::clampedTo(ultra::IniFloat("heel", "sea_most_pitch", w.mostPitchDegrees), 0.0f, 20.0f);
    s.law.sea = w.isOn;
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
    return s;
}
HeelSetup& setup() { static HeelSetup s = readHeelSetup(); return s; }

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
};
ShipMemory<HeelState> heelStates;
}  // namespace

const HeelLaw& heelLaw() { return setup().law; }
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
    float stiffness = 0.0f, pitchStiffness = 0.0f, sumDraught = 0.0f, sumHeight = 0.0f, sumAbove = 0.0f, widest = 0.0f;
    for (s32 i = 0; i < n; ++i) {
        const HullElement& e = hull.elements[i];
        const float x = e.place.x, z = e.place.z;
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
    if (seaSet.isOn) {
        if (reset) {                                                         // ships do not roll together: a phase from the controller's place
            const float phase = static_cast<float>(addressOf(controller) >> 6 & 255) * (sea::kTwoPi / 256.0f) - sea::kPi;
            state.seaRoll = {0.0f, 0.0f, phase};
            state.seaPitch = {0.0f, 0.0f, sea::wrapPhase(phase + 0.5f * sea::kPi)};
        } else if (advance && dt > 0.0f) {
            using namespace ::game::exe::var;
            const sea::Sea s = sea::seaOf(sea::sizeOf(global<float>(weather::waveHeight), global<float>(weather::choppiness), global<u8>(weather::isRaining) != 0), seaSet);
            float headingCos = 0.7071068f;                                   // the run of the waves unknown: a quartering sea
            const float fx = axes.front.x, fz = axes.front.z, flat = std::sqrt(fx * fx + fz * fz);
            if (::game::ocean::sea_state::isKnown.load(std::memory_order_acquire) && flat > 1e-3f)
                headingCos = (fx * ::game::ocean::sea_state::runCosine.load(std::memory_order_relaxed) + fz * ::game::ocean::sea_state::runSine.load(std::memory_order_relaxed)) / flat;
            const float fade = heelLaw().subFade ? 1.0f - under : 1.0f;     // a diving submarine leaves the waves
            const sea::Forcing f = sea::forcingOf(s, beam, length, forward, headingCos, seaSet.scale * fade);
            sea::step(state.seaRoll, f.roll, w, seaSet.rollZeta, f.frequency, dt, seaSet.mostRollDegrees * sea::kDegree);
            sea::step(state.seaPitch, f.pitch, sea::kTwoPi / sea::pitchPeriodOf(length), seaSet.pitchZeta, f.frequency, dt, seaSet.mostPitchDegrees * sea::kDegree);
        }
    } else {
        state.seaRoll = state.seaPitch = {0.0f, 0.0f, 0.0f};
    }

    // ---- the commanded lean follows the settled one (semi-implicit Euler: stable at 0.05 s and a period of 2 s or more)
    if (reset) { state.commanded = clamped(lean, -most, most); state.commandedRate = 0.0f; }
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
    const float commandedAll = clamped(state.commanded + state.seaRoll.angle, -1.2f, 1.2f), commandedAllRate = state.commandedRate + state.seaRoll.rate;
    const float sinCommanded = steadySin(commandedAll);
    const float torque = ownStiffness * sinCommanded + addedStiffness * (sinCommanded - rightY) - damping * (rollRate - commandedAllRate);
    // the pitch the sea gives: as the roll, the game's own buoyancy (pitchStiffness) stands the hull at that angle; the rate term leads it. Only a
    // feed-forward: the game's own pitch damping is left alone (a diving submarine's planes keep their say). Positive = bow up: a turn about
    // -right lifts the front (front x right = up, the sign HEEL2's roll uses)
    float pitchTorque = 0.0f;
    if (seaSet.isOn && (state.seaPitch.angle != 0.0f || state.seaPitch.rate != 0.0f)) {
        const float inversePitch = motionOf(controller)->inverseInertia.x;
        const float pitchInertia = inversePitch > 0.0f && isNumber(inversePitch) ? 1.0f / inversePitch : hull.mass * (length * length + height * height) / 12.0f;
        const float ownPitch = (1.0f - under) * pitchStiffness;
        pitchTorque = ownPitch * steadySin(state.seaPitch.angle) + 2.0f * p.bodyDamping * std::sqrt(std::max(ownPitch, 0.0f) * pitchInertia) * state.seaPitch.rate;
        if (!isNumber(pitchTorque)) { pitchTorque = 0.0f; state.seaPitch = {0.0f, 0.0f, 0.0f}; }
    }
    state.isValid = true;
    state.lastStep = step;
    state.kind = kind;
    if (!isNumber(torque) || !isNumber(state.commanded)) { state.isValid = false; return {}; }   // broken numbers: nothing now, start again next time
    return axes.front * torque - axes.right * pitchTorque;
}
}  // namespace ships::hydro
