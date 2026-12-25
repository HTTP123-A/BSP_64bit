// bot_state_dive_bomb_aim_glide_tick.cpp - one tick of a dive-bomber pilot's glide toward the target (9C5180). It counts the release
// delay down, asks the aim routine for the heading, measures the target and the aim point from the plane (flat distances, the height
// difference), then picks the heading command, the pitch command and the pitch limits for the autopilot. Close to the target, with the
// plane pointing at it and the delay run out, it drops up to two bombs and rolls a new delay; the state ends (flag set) when the
// heading error is large, the target is close to the plane, or the plane is already below the target's line.
// attack_ctl=1 (replace.ini, default on): a plane whose class is in attack_ctl_table.h flies our rules instead of the exe's pitch, power
// and release tests (tools/attack_ctl, docs/proposals/attack_ctl.md step 1); the heading command and the bomb drop itself stay the exe's.
// Step 2, our push-over (diveTaskTick, round the dive task's tick 9C8790): such a plane enters this state when the line of sight to its
// dive point reaches gamma, from any state before it (the exe's cruise, fly-above, turn-down, aim-dive); too close for its dive, it first
// flies away and turns back in.
#include <atomic>
#include <cmath>
#include <mutex>
#include <unordered_map>
#include "attack_ctl_rows.h"
#include "attack_ctl_table.h"
#include "own/shared/attack_trace.h"
#include "own/shared/mission_end.h"
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"
#include "own/shared/crt_x87.h"
#include "own/shared/vectors.h"

namespace ai_bot_state_dive_bomb_aim_glide_tick {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace rdata = ::game::exe::var::rdata;

struct Mover { u8 unknown00[0x1EC]; float lowest; };                                   // 1EC the lowest pitch
static_assert(offsetof(Mover, lowest) == 0x1EC);
struct Settings { u8 unknown00[0x40]; float a, b, c; };                                // 40, 44, 48
static_assert(offsetof(Settings, a) == 0x40 && offsetof(Settings, c) == 0x48);
struct PlaneClass { u8 unknown00[0x70]; u32 id; u8 unknown74[0x138]; float pitchRate; };   // 70 the class number (vehicleclasses.lua), 1AC PitchSpd, rad/s
static_assert(offsetof(PlaneClass, id) == 0x70 && offsetof(PlaneClass, pitchRate) == 0x1AC);
struct Plane {
    u8 unknown00[0xC8]; u8 worldFresh; u8 unknownC9[0x33]; float x, y, z;              // C8 0 = the world matrix is stale; FC, 100, 104
    u8 unknown108[0x430]; Ref<PlaneClass> cls;                                         // 538 the plane class (vehicleclasses.lua)
    u8 unknown53C[0x5E0]; float speed; u8 unknownB20[0x144]; float sink;              // B1C speed (m/s), C64 pitch (rad, nose down < 0)
    float roll; float heading;                                                         // C68, C6C heading: direction (sin, cos) in (x, z)
};
static_assert(offsetof(Plane, worldFresh) == 0xC8 && offsetof(Plane, x) == 0xFC && offsetof(Plane, z) == 0x104 && offsetof(Plane, sink) == 0xC64);
static_assert(offsetof(Plane, speed) == 0xB1C && offsetof(Plane, heading) == 0xC6C);
static_assert(offsetof(Plane, cls) == 0x538);
struct Steering {
    u8 unknown00[0x278]; float bankMin; u8 bankMinSet; u8 unknown27D[7]; float rollRate; u8 rollRateSet; u8 unknown289[0x1F];   // 278, 27C, 284, 288
    float bankMax; u8 bankMaxSet; u8 unknown2AD[0xF]; float pitch; float heading; float word2C4; u8 unknown2C8[4];              // 2A8, 2AC, 2BC, 2C0, 2C4
    s32 headingMode; s32 pitchMode; u32 word2D4; u32 word2D8; u8 unknown2DC[0xC]; float rateCommand;                           // 2CC, 2D0, 2D4, 2D8, 2E8
};
static_assert(offsetof(Steering, bankMin) == 0x278 && offsetof(Steering, rollRate) == 0x284 && offsetof(Steering, rollRateSet) == 0x288);
static_assert(offsetof(Steering, bankMax) == 0x2A8 && offsetof(Steering, bankMaxSet) == 0x2AC && offsetof(Steering, pitch) == 0x2BC);
static_assert(offsetof(Steering, heading) == 0x2C0 && offsetof(Steering, word2C4) == 0x2C4 && offsetof(Steering, headingMode) == 0x2CC);
static_assert(offsetof(Steering, pitchMode) == 0x2D0 && offsetof(Steering, word2D4) == 0x2D4 && offsetof(Steering, word2D8) == 0x2D8);
static_assert(offsetof(Steering, rateCommand) == 0x2E8);
struct Target { u8 unknown00[0xC8]; u8 worldFresh; u8 unknownC9[0x33]; float x, y, z; };   // the ship (or object) attacked: FC, 100, 104
static_assert(offsetof(Target, worldFresh) == 0xC8 && offsetof(Target, x) == 0xFC && offsetof(Target, z) == 0x104);
struct Bot {                                                                           // the dive task's approach block (task + 3F8, table D20E10)
    u32 table; Ref<Plane> plane; Ref<Mover> mover; u8 unknown0C[8]; Ref<Settings> settings; Ref<Steering> steering;   // 4, 8, 14, 18
    u8 unknown1C[0x10]; u32 rounds; u8 unknown30[0x18]; Ref<Target> ship; u8 unknown4C[0x58];                       // 2C bombs left, 48
    float spread; float scale;                                                                                        // A4, A8
    u8 unknownAC[0x20]; s32 mode; u8 unknownD0[8]; float anchorX; u8 unknownDC[4]; float anchorZ;                     // CC, D8, E0
};
static_assert(offsetof(Bot, plane) == 4 && offsetof(Bot, mover) == 8 && offsetof(Bot, settings) == 0x14 && offsetof(Bot, steering) == 0x18);
static_assert(offsetof(Bot, rounds) == 0x2C && offsetof(Bot, ship) == 0x48 && offsetof(Bot, spread) == 0xA4 && offsetof(Bot, scale) == 0xA8 && offsetof(Bot, mode) == 0xCC);
static_assert(offsetof(Bot, anchorX) == 0xD8 && offsetof(Bot, anchorZ) == 0xE0);
struct State { u32 table; Ref<Bot> bot; u8 unknown08[0x10]; u8 done; u8 unknown19[3]; float delay; float wait; };   // 4, 18 set at the end, 1C, 20
static_assert(offsetof(State, bot) == 4 && offsetof(State, done) == 0x18 && offsetof(State, delay) == 0x1C && offsetof(State, wait) == 0x20);

constexpr u32 kFrameBytes = 104;                                // sub esp,58h and four pushed registers
constexpr s32 kPlaneBufferAt = -24, kAnchorBufferAt = -60, kHeightBufferAt = -12;   // the exe's frame places that the position calls fill
constexpr int kPositionSlot = 0;                                // table slot of the bot: its target position into a buffer
constexpr s32 kMostBombs = 2;
// ON PURPOSE (attack_ai, B20; MOD_CHANGES 009C5180): a plane that pitches slower than kSlowPitch (flying boats: Catalina, Mavis, Emily,
// PitchSpd 0.1745) cannot steepen its glide as the line of sight to the ship steepens, so its aim window (the spacing tests) is open only
// at 350-400 m, above the exe's ceiling reach + 50 (about 300 m): it passed over the ship with its bombs (flight ATK_REF2, attack_trace).
// Such a plane may release up to kSlowPitchCeiling (robots.lua DiveBombReleaseAlt upper end; flying boats dropped from 450-760 m);
// every other test is the exe's, so the bombs still fall only inside the aim window.
constexpr float kSlowPitch = 0.2f, kSlowPitchCeiling = 450.0f;
constexpr u32 kHeadingModeNear = 3, kHeadingModeFar = 2, kPitchModeSet = 2;

float rd(u32 address) { return x87Copy(global<float>(address)); }       // a float the exe loads through the x87 and stores again
float fl(u32 address) { return global<float>(address); }
double dbl(u32 address) { return global<double>(address); }
float rounded(double v) { return static_cast<float>(v); }
float ramp(float a, float b, float c, float d, float e) { return callFloat(fn::math::rampThroughTwo, 0, {a, b, c, d, e}); }
double releaseCeiling(const Plane* plane, float reach) {
    const double ceiling = dbl(rdata::rdata_CE3938) + reach;
    const PlaneClass* cls = plane->cls.get();
    return (cls && cls->pitchRate < kSlowPitch && ceiling < kSlowPitchCeiling) ? kSlowPitchCeiling : ceiling;
}
float crtAtan(float x) { pushFpu(x); return callFloat(fn::libcrt::atan, 0); }
// the flat length of (a, b): the square root of the sum of squares, or 0 when that is not above the tiny limit
float flatLength(float a, float b) {
    const float square = rounded(double(a) * a + double(b) * b);
    return (square > dbl(rdata::rdata_CE3820)) ? crtSqrt(square) : 0.0f;
}
Plane* freshPlane(Bot* bot) {
    Plane* plane = bot->plane.get();
    if (plane->worldFresh == 0) call(fn::entity::refreshWorld, plane);
    return plane;
}
// the target's own position (attack_ctl: the ship, not the exe's aim point); false without one
bool shipPosition(Ref<Target> ref, Vec3* at) {
    Target* ship = ref.get();
    if (!ship) return false;
    if (ship->worldFresh == 0) call(fn::entity::refreshWorld, ship);
    *at = Vec3{ship->x, ship->y, ship->z};
    return true;
}

// ---- attack_ctl (ON PURPOSE, MOD_CHANGES 009C5180 ai_attack_ctl) ---------------------------------------------------------------------
// The rules of tools/attack_ctl/sim.py NewDive: heading at the lead point of the ship; pitch = -min(line of sight to Q, cap), Q = the
// lead point moved on by hRel / tan(gamma) - kThrowShare x throw (at max(vDive, speed)); cap = the steeper of gamma and that line of
// sight when the dive begins; power / brakes toward vDive; release when the bombs' predicted impact (the exe's fall time 7BCC80,
// u = vy - 3; the throw x kThrowShare, sim.THROW_K) lies within tol of the lead point, hMin <= height <= hRel, above the pull-out floor
// v / PitchSpd x (1 - cos pitch) + 60 m and above kReleaseSeconds of sink (the game's ground avoidance takes a steep dive at ~5 s to the
// sea); below the window without a release the state ends with the bombs kept. A glide that begins too close (the exe hands over at
// ~1000 m) first flies away level and turns back in (sim.NewDive step 2). The ship's velocity is taken from its position on successive
// ticks. Bombs stay unguided.
// The aim is the target's own position (the ship of the approach's target reference, +48 -> +FC), for the heading as for the pitch and
// the release; not the exe's aim point (approach +4C, slot 0 9C40A0): a random point of the ship's body frame plus the exe's aim error
// (BotApproachTargetRef_Update 9FADA0), 8-230 m from the ship (ATK_B20 / ATK_B22). B20.0 aimed all three at that point (release beside
// the ship); B20.1 / B20.2 aimed pitch and release at the ship but left the heading on the exe's point, so the glide passed the ship
// 66-75 m abeam and never released (ATK_B22). With no ship (the reference lost its target) the exe's aim point stays.
constexpr double kG = 9.8100004196167, kEject = 3.0, kFloorMargin = 60.0, kSteepest = 1.02;
constexpr float kPowerDive = 0.3f, kPowerSlow = 0.7f, kBrake = 1.0f;
// the game's pilot ground avoidance (flight ATK_B22, 13 D3A dives): a steep dive leaves its pitch command and slows once the time to the
// sea at its sink rate falls under ~5 s (4.6-5.2 s). The release test keeps kReleaseSeconds x the sink rate above the target (sim.RELEASE_T);
// the B20.1 table (D3A vDive 105, hRel 203: 2.5 s) released inside that zone and so never (21-22.12)
constexpr double kReleaseSeconds = 5.3;
constexpr double kExtendSteep = 0.02, kExtendTurns = 2.2, kPushHeading = 0.35, kPi = 3.141592653589793;
// the push-over as the game flies it (sim.pushover; flight ATK_B23: the nose-down rate grows with speed to the class's at kPushVFull, its
// onset is slow): the predicted point where the pitch-over ends; and the last tick in the release window takes kLastChance x tol
constexpr double kPushVFull = 75.0, kPushDt = 0.1, kPushDone = 0.02, kLastChance = 1.5, kLastLook = 0.15;
constexpr int kPushSteps = 100;
constexpr double kPushNear = 0.35;                               // the predictor runs only within this of gamma (sim.NewDive near)
constexpr double kNearDistance = 140.0;                          // D04A24: the exe steers by roll rate when its aim point is this close
const attack_ctl::Row* ctlRow(const Plane* plane) {
    static const bool on = x32::rep_on("attack_ctl");
    const PlaneClass* cls = plane->cls.get();
    if (!on || !cls) return nullptr;
    // the table this build flies, once in the trace: validate.py refuses a flight whose table is not the one its FLIGHTS entry names
    // (ATK_B23 flew a stale B20.1 freeze labelled B20.3)
    static std::atomic<bool> told{false};
    if (attack_trace::listener && !told.exchange(true))
        attack_trace::listener->event(0, "event=table attack_ctl=%s rows=%u torpedo_rows=%u", attack_ctl::kTableHash,
            unsigned(sizeof(attack_ctl::kRows) / sizeof(attack_ctl::kRows[0])), unsigned(sizeof(attack_ctl::kTorpedoRows) / sizeof(attack_ctl::kTorpedoRows[0])));
    for (const auto& row : attack_ctl::kRows) if (row.cls == cls->id) return &row;
    return nullptr;
}
double pitchRateOf(const Plane* plane) {
    const PlaneClass* cls = plane->cls.get();
    return cls && cls->pitchRate > 0.01f ? cls->pitchRate : 0.5;
}
// how far the plane flies on (dx) and down (dh) while it pitches from pitch to -gamma (sim.pushover, the same steps)
void pushOver(const attack_ctl::Row& row, const Plane* plane, double v, double pitch, double* dx, double* dh) {
    const double vCap = std::fmax(v, double(row.vDive) * attack_ctl::kSpeedScale), up = pitchRateOf(plane);
    double q = 0.0;
    *dx = *dh = 0.0;
    for (int i = 0; i < kPushSteps && pitch > -row.gamma + kPushDone; ++i) {
        const double want = std::fmin(std::fmax(2.0 * (-row.gamma - pitch), -row.pushRate * std::fmin(v / kPushVFull, 1.0)), up);
        q += std::fmin(std::fmax(want - q, -row.pushAcc * kPushDt), row.pitchAcc * kPushDt);
        pitch += q * kPushDt;
        v = std::fmin(v - kG * std::sin(pitch) * kPushDt, vCap);
        *dx += v * std::cos(pitch) * kPushDt;
        *dh += -v * std::sin(pitch) * kPushDt;
    }
}
// push over now: the dive line from where the pitch-over ends reaches Q at gamma
bool pushNow(const attack_ctl::Row& row, const Plane* plane, double height, double toQ) {
    double dx, dh;
    pushOver(row, plane, plane->speed, plane->sink, &dx, &dh);
    return std::atan2(height - dh, std::fmax(toQ - dx, 1.0)) >= row.gamma;
}
// the steepest dive whose sink leaves the release window open at hRel (sim.window_cap)
double windowCap(const attack_ctl::Row& row, double v) {
    return std::asin(std::fmin(1.0, row.hRel / (kReleaseSeconds * std::fmax(v, double(row.vDive) * attack_ctl::kSpeedScale))));
}
double wrapAngle(double a) { return std::remainder(a, 2.0 * kPi); }
double headingOf(double dx, double dz) {                         // 0 = along z, clockwise, 0 .. 2 pi (the plane's heading, CE3830 - atan2)
    const double a = std::atan2(dx, dz);
    return a < 0.0 ? a + 2.0 * kPi : a;
}
enum Phase : int { kDive = 0, kExtend = 1, kBack = 2 };
struct Memo { float time, x, z, vx, vz, cap, h0; int phase; };
std::mutex memoLock;
std::unordered_map<const State*, Memo>& memos() { static std::unordered_map<const State*, Memo> m; return m; }
double fallTime(double vy, double h) {
    const double u = vy - kEject;
    return (u + std::sqrt(std::fmax(u * u + 2.0 * kG * std::fmax(h, 0.0), 0.0))) / kG;
}
double throwOf(double speed, double pitch, double h) {
    return speed * std::cos(pitch) * fallTime(speed * std::sin(pitch), h);
}
struct Glide { bool drop = false, end = false, steer = true; float headingError = 0.0f; };
// our heading, pitch, power and release for one tick (sim.NewDive). aim: the plane's heading as the exe measures it (AimHeading);
// near: the exe steers by roll rate this tick (its aim point within kNearDistance), else by a heading command.
Glide ctlTick(State* self, const attack_ctl::Row& row, Plane* plane, const Vec3& target, float height, float aimOff, float aim, bool near) {
    Glide out;
    const float now = global<float>(::game::exe::var::gameTime);
    Memo memo;
    bool fresh;
    {
        std::lock_guard<std::mutex> hold(memoLock);
        auto& all = memos();
        if (all.size() > 4096) all.clear();
        const auto it = all.find(self);
        fresh = it == all.end() || now < it->second.time || now - it->second.time > 1.0f;
        memo = fresh ? Memo{now, target.x, target.z, 0.0f, 0.0f, 0.0f, height, kDive} : it->second;
        const float dt = now - memo.time;
        if (!fresh && dt > 0.05f) {
            memo.vx = (target.x - memo.x) / dt;
            memo.vz = (target.z - memo.z) / dt;
            memo.time = now; memo.x = target.x; memo.z = target.z;
        }
    }
    const double v = plane->speed, pitch = plane->sink, hd = plane->heading;
    const double tf = fallTime(v * std::sin(pitch), height);
    const double leadX = target.x + memo.vx * tf, leadZ = target.z + memo.vz * tf;
    const double dist = std::hypot(leadX - plane->x, leadZ - plane->z);
    const double throwNow = throwOf(v, pitch, height) * attack_ctl::kThrowShare;   // the bomb falls short of the drag-free throw (sim.THROW_K)
    const double missX = plane->x + throwNow * std::sin(hd) - leadX, missZ = plane->z + throwNow * std::cos(hd) - leadZ;
    // the dive point Q: the bombs' throw at the planned release (hRel, flight path gamma) as the release test above sees it (x kThrowShare),
    // at the plane's own speed when the brakes cannot hold vDive (ATK_B20: 64 m/s at vDive 60); before the dive at vDive (sim.NewDive)
    const double vDive = double(row.vDive) * attack_ctl::kSpeedScale, gamma = row.gamma;
    const double planned = throwOf(memo.phase == kDive ? std::fmax(vDive, v) : vDive, -gamma, row.hRel) * attack_ctl::kThrowShare;
    const double qOff = row.hRel / std::tan(gamma) - planned;
    const double toQ = dist + qOff, losQ = std::atan2(double(height), std::fmax(toQ, 1.0));
    // the heading: at the lead point of the ship (the release test's aim), not the exe's aim point (aim_off from the ship, 44-230 m in
    // ATK_B22: the B20.1 glide flew past the ship with 66-75 m cross-track and the miss never closed); away from it while extending
    const double bearing = headingOf(leadX - plane->x, leadZ - plane->z);
    // too close for the dive when the glide begins (the exe hands over at ~1000 m; B5N gamma 0.48 wants ~2.6 km): fly away until Q is
    // kExtendTurns turn radii beyond the push-over distance, turn back in, push over facing it when pushNow (sim.NewDive step 2)
    const double turnError = wrapAngle(bearing - hd);
    if (fresh) memo.phase = losQ > gamma + kExtendSteep ? kExtend : kDive;
    if (memo.phase == kExtend && toQ > double(height) / std::tan(gamma) + kExtendTurns * row.turnRadius * attack_ctl::kSpeedScale) memo.phase = kBack;
    if (memo.phase == kBack && losQ > gamma + kExtendSteep) memo.phase = kExtend;
    if (memo.phase == kBack && std::fabs(turnError) < kPushHeading && pushNow(row, plane, height, toQ)) { memo.phase = kDive; fresh = true; }
    if (fresh && memo.phase == kDive) memo.cap = float(std::fmin(std::fmax(gamma, losQ), kSteepest));
    {
        std::lock_guard<std::mutex> hold(memoLock);
        memos()[self] = memo;
    }
    const double command = memo.phase == kExtend ? std::fmod(bearing + kPi, 2.0 * kPi) : bearing;
    const float error = callFloat(fn::math::turnBetween, 0, {float(command), aim});
    out.headingError = std::fabs(error);
    Steering* steering = self->bot.get()->steering.get();
    if (near) {
        steering->rollRate = rounded(double(error) * dbl(rdata::rdata_CE3DB0));
        steering->rollRateSet = 1;
    } else {
        steering->heading = float(command);
    }
    const PlaneClass* cls = plane->cls.get();
    if (memo.phase != kDive) {                                  // level at the height the glide began, cruise power, no release
        steering->pitch = float(std::fmax(std::fmin(0.004 * (double(memo.h0) - height), 0.15), -0.15));
        steering->pitchMode = kPitchModeSet;
        steering->bankMin = kPowerSlow;
        steering->bankMinSet = 1;
        steering->bankMax = 0.0f;
        steering->bankMaxSet = 1;
        out.steer = false;
        if (attack_trace::listener)
            attack_trace::listener->event(reinterpret_cast<uintptr_t>(plane), "event=gate gate=ctl class=%u phase=%d height=%.9g los_q=%.9g gamma=%.9g heading_error=%.9g aim_off=%.9g",
                cls ? cls->id : 0u, memo.phase, height, losQ, gamma, double(error), aimOff);
        return out;
    }
    // the dive may steepen past its start (back onto Q) while the release window stays open (windowCap)
    const double cap = std::fmin(std::fmax(double(memo.cap), windowCap(row, v)), kSteepest);
    steering->pitch = float(-std::fmin(losQ, cap));
    steering->pitchMode = kPitchModeSet;
    const bool fast = v > vDive;
    steering->bankMin = fast ? kPowerDive : kPowerSlow;                // +278: the power the exe ramps here (DiveBombMin/MaxPowerCtrl)
    steering->bankMinSet = 1;
    steering->bankMax = fast ? kBrake : 0.0f;                          // +2A8: the brakes (bot_attack_run_ticks.cpp: brake)
    steering->bankMaxSet = 1;
    const double sink = std::fmax(-v * std::sin(pitch), 0.0);
    const double floor = std::fmax(std::fmax(v / pitchRateOf(plane) * (1.0 - std::cos(pitch)) + kFloorMargin, double(row.hMin)), kReleaseSeconds * sink);
    const double miss = std::hypot(missX, missZ);
    const bool last = height - sink * kLastLook < floor;                // the next tick leaves the window
    const bool drop = height >= floor && height <= row.hRel && (miss < row.tol || (last && miss < kLastChance * row.tol));
    if (attack_trace::listener)
        attack_trace::listener->event(reinterpret_cast<uintptr_t>(plane), "event=gate gate=ctl class=%u phase=0 height=%.9g miss=%.9g tol=%.9g floor=%.9g h_rel=%.9g pitch_cmd=%.9g cap=%.9g ship_v=%.9g aim_off=%.9g heading_error=%.9g sea_t=%.9g test.window=%d test.miss=%d",
            cls ? cls->id : 0u, height, miss, row.tol, floor, row.hRel, steering->pitch, cap, std::hypot(memo.vx, memo.vz), aimOff,
            double(error), sink > 1.0 ? double(height) / sink : 999.0, height >= floor && height <= row.hRel, miss < row.tol);
    out.end = height < floor;
    out.drop = drop && !out.end;
    return out;
}

// 9C5180
u32 tick(State* self, float seconds) {
    Cpu& c = cpu();
    const u32 entry = c.esp;
    ExeFrame frame(kFrameBytes);

    // the release delay runs down (while it is not below its floor)
    const float delay = self->delay;
    if (delay >= fl(rdata::rdata_D7A218)) self->delay = rounded(double(delay) - seconds);
    const float aim = callFloat(fn::weapons::BSP_BotDiveBomb_AimHeading, self);

    // the target against the plane, the aim point against the plane, the target against the aim point (flat), and the height
    Bot* bot = self->bot.get();
    Plane* plane = freshPlane(bot);
    const Vec3* target = x32::gp<Vec3>(callVirtual(bot, kPositionSlot, {entry + kPlaneBufferAt}));
    const Vec3 targetAt = *target;                              // attack_ctl: the target position, kept before later calls
    const float toTargetX = rounded(double(target->x) - plane->x);
    const float toTargetZ = rounded(double(target->z) - plane->z);
    bot = self->bot.get();
    plane = freshPlane(bot);
    bot = self->bot.get();
    const float anchorX = rounded(double(bot->anchorX) - plane->x);
    const float anchorZ = rounded(double(bot->anchorZ) - plane->z);
    const Vec3* farPoint = x32::gp<Vec3>(callVirtual(bot, kPositionSlot, {entry + kAnchorBufferAt}));
    const float farX = rounded(double(farPoint->x) - bot->anchorX);
    const float farZ = rounded(double(farPoint->z) - bot->anchorZ);
    bot = self->bot.get();
    plane = freshPlane(bot);
    frameWord<double>(entry, kAnchorBufferAt) = plane->y;      // the exe keeps the plane's height in a double there across the call
    const Vec3* above = x32::gp<Vec3>(callVirtual(bot, kPositionSlot, {entry + kHeightBufferAt}));
    const float height = rounded(frameWord<double>(entry, kAnchorBufferAt) - above->y);

    const float targetDistance = flatLength(toTargetX, toTargetZ);
    const float anchorDistance = flatLength(anchorX, anchorZ);
    const float farDistance = flatLength(farX, farZ);
    const float share = rounded(double(targetDistance) / anchorDistance);

    // the bearing of the target as a turn from the aim heading
    float bearing = rounded(dbl(rdata::rdata_CE3830) - crtAtan2(toTargetZ, toTargetX));
    if (0.0 > bearing) bearing = rounded(double(bearing) + dbl(rdata::rdata_CE3828));
    const float error = callFloat(fn::math::turnBetween, 0, {bearing, aim});
    const float headingError = (error > 0.0f) ? error : fl(rdata::rdata_D7A208) - error;

    // the heading command: close to the target a rate from the error, otherwise the bearing itself with a ramped rate
    bot = self->bot.get();
    if (fl(rdata::rdata_D04A24) > farDistance) {
        bot->mode = kHeadingModeNear;
        bot->steering.get()->word2C4 = 0.0f;
        bot->steering.get()->headingMode = 1;
        Steering* steering = self->bot.get()->steering.get();
        steering->rollRate = rounded(double(error) * dbl(rdata::rdata_CE3DB0));
        steering->rollRateSet = 1;
        steering->word2D4 = 0;
    } else {
        Steering* steering = bot->steering.get();
        steering->heading = bearing;
        steering->headingMode = kHeadingModeFar;
        const float rate = ramp(rd(rdata::rdata_CE3D08), 1.0f, rd(rdata::rdata_CE77B0), rd(rdata::rdata_CE380C), farDistance);
        self->bot.get()->steering.get()->rateCommand = rate;
    }

    // the pitch command: the climb to the target (limited by the mover's lowest pitch), ramped by the distance share and the height
    bot = self->bot.get();
    const float reach = rounded(double(bot->settings.get()->a) * bot->scale);
    const float spread = fabsf(rounded(double(targetDistance) - anchorDistance));
    const float run = (1.0 > double(spread)) ? fl(rdata::rdata_D7A24C) : spread;
    const float climb = crtAtan(rounded((double(reach) - height) / run));
    const float lowest = x87Copy(bot->mover.get()->lowest);
    const float climbLimited = (climb > lowest) ? lowest : climb;
    const float pitchA = ramp(rd(rdata::rdata_CEE07C), rd(rdata::rdata_D7A260), rd(rdata::rdata_D20CE4), x87Copy(climbLimited), share);
    const float weight = rounded(double(reach) * dbl(rdata::rdata_CE3DF0));
    const float pitchB = ramp(rounded(double(reach) * dbl(rdata::rdata_CEFFA0)), 0.0f, weight, rd(rdata::rdata_D7A260), height);
    const float pitch = (pitchA > pitchB) ? pitchA : pitchB;
    Steering* steering = bot->steering.get();
    steering->pitch = pitch;
    steering->pitchMode = kPitchModeSet;

    // the bank limits from the settings and the distance share, each held between 0 and its ceiling
    bot = self->bot.get();
    steering = bot->steering.get();
    const Settings* settings = bot->settings.get();
    const float bank = ramp(rd(rdata::rdata_CE74F8), settings->c, rd(rdata::rdata_CEB4B4), settings->b, share);
    u32 answer = c.eax;                                         // the exe leaves the last callee's eax behind
    const float zero = 0.0f, top = fl(rdata::rdata_D7A24C);
    float bankMax = fl(rdata::rdata_D7A208) - bank, bankMin = bank;
    if (zero > bankMax) bankMax = zero; else if (bankMax > top) bankMax = top;
    if (zero > bankMin) bankMin = zero; else if (bankMin > top) bankMin = top;
    steering->bankMin = bankMin;
    steering->bankMinSet = 1;
    steering->bankMax = bankMax;
    steering->bankMaxSet = 1;
    steering->word2D8 = 0;

    // delay run out, nearly on course, target within reach: drop the bombs (up to two) and roll the next delay
    if (attack_trace::listener) {
        const float latest = rounded(double(targetDistance) - rounded(rounded(std::cos(double(headingError))) * double(anchorDistance)) + self->wait + dbl(rdata::rdata_D7A370));
        attack_trace::listener->event(reinterpret_cast<uintptr_t>(plane), "event=gate gate=glide delay1C=%.9g wait=%.9g reach=%.9g error=%.9g spread=%.9g latest=%.9g test.delay=%d test.heading=%d test.height=%d test.spacing=%d test.upper=%d test.lower=%d",
            self->delay, self->wait, reach, headingError, spread, latest, zero > self->delay,
            fl(rdata::rdata_CEC724) > headingError, releaseCeiling(self->bot.get()->plane.get(), reach) > double(height),
            dbl(rdata::rdata_D1F3F8) > spread, self->wait > latest, latest > -double(self->wait) * dbl(rdata::rdata_D7A2B0));
    }
    if (const attack_ctl::Row* row = ctlRow(self->bot.get()->plane.get())) {
        Vec3 aimAt = targetAt;                                  // the ship's own position (see attack_ctl above), else the exe's aim point
        float aimHeight = height, aimOff = -1.0f;
        Plane* own = freshPlane(self->bot.get());
        if (shipPosition(self->bot.get()->ship, &aimAt)) {
            aimHeight = rounded(double(own->y) - aimAt.y);
            aimOff = rounded(std::hypot(double(targetAt.x) - aimAt.x, double(targetAt.z) - aimAt.z));
        }
        Glide g = ctlTick(self, *row, own, aimAt, aimHeight, aimOff, aim, fl(rdata::rdata_D04A24) > farDistance);
        if (g.drop && zero > self->delay && fl(rdata::rdata_CEC724) > g.headingError) {
            s32 bombs = call<s32>(fn::other::BSP_Unit_CountRemainingOrdnanceRounds, self->bot.get()->plane);
            if (bombs >= kMostBombs) bombs = kMostBombs;
            for (; bombs > 0; --bombs) {
                call<s32>(fn::planes::releaseOrdnance, self->bot.get()->plane);
                self->bot.get()->rounds -= 1;
            }
            self->delay = callFloat(fn::random::between, 1, {rd(rdata::rdata_CE54A0), rd(rdata::rdata_CE3800)});
            answer = c.eax;
            g.end = true;                                       // the run is over: the task pulls out (its next state)
        }
        // our heading error (to the ship's lead point); extending or turning back in does not end the state
        if (g.end || (g.steer && g.headingError > fl(rdata::rdata_CE380C))) self->done = 1;
        return answer;
    }
    if (zero > self->delay && fl(rdata::rdata_CEC724) > headingError && releaseCeiling(self->bot.get()->plane.get(), reach) > double(height)) {
        float spreadNow = rounded(double(anchorDistance) - targetDistance);
        if (!(spreadNow > 0.0f)) spreadNow = fl(rdata::rdata_D7A208) - spreadNow;
        if (dbl(rdata::rdata_D1F3F8) > double(spreadNow)) {
            double cosine = headingError;
            x32::x87_cos(&cosine);
            const float wait = x87Copy(self->wait);
            const float across = rounded(rounded(cosine) * double(anchorDistance));
            const float latest = rounded(double(targetDistance) - across + wait + dbl(rdata::rdata_D7A370));
            if (wait > latest && latest > -double(wait) * dbl(rdata::rdata_D7A2B0)) {
                s32 bombs = call<s32>(fn::other::BSP_Unit_CountRemainingOrdnanceRounds, self->bot.get()->plane);
                if (bombs >= kMostBombs) bombs = kMostBombs;
                for (; bombs > 0; --bombs) {
                    call<s32>(fn::planes::releaseOrdnance, self->bot.get()->plane);
                    self->bot.get()->rounds -= 1;
                }
                self->delay = callFloat(fn::random::between, 1, {rd(rdata::rdata_CE54A0), rd(rdata::rdata_CE3800)});
                answer = c.eax;
                self->wait = rounded(double(self->bot.get()->spread) * dbl(rdata::rdata_D04690) + self->wait);
            }
        }
    }

    // the state ends: a big heading error, or the target close and the plane sinking and pitched above the lower command
    if (headingError > fl(rdata::rdata_CE380C)) {
        self->done = 1;
    } else if (fl(rdata::rdata_CE3D30) > share) {
        Plane* below = self->bot.get()->plane.get();
        answer = addressOf(below);
        if (zero > below->sink && pitchB > pitchA) self->done = 1;
    }
    return answer;
}

// ---- attack_ctl step 2: our push-over (ON PURPOSE, MOD_CHANGES 009C8790 ai_attack_ctl) ------------------------------------------------
// The rules of tools/attack_ctl/sim.py NewDive before the dive: after the dive task's own tick (the row beside ours), a plane of the table
// that is still in a state before the glide enters the glide state 9C5180 (above) when the line of sight to its dive point Q reaches
// gamma from where the predicted pitch-over ends (pushNow; the pitch-over takes time) and it faces the target (heading error < kPushHeading); from the exe's turn-down or aim-dive
// it enters the glide at once (our rules fly every dive of the class). Too close for its dive (the line of sight already steeper than
// gamma + kExtendSteep: flying at gamma it would pass over Q) it flies away from the target until Q is kExtendTurns turn radii farther
// than the push-over distance, then turns back in. Only the heading command is ours before the glide; height and power stay the exe's.
constexpr char kModule[] = "ai_bot_state_dive_bomb_aim_glide_tick";
struct DiveTask {                                                       // BotTaskDiveBomb (9C7710)
    u8 unknown000[0x2E4]; s32 phaseShown; u8 unknown2E8[0x28]; u32 state;   // 2E4; 310 the state that runs now (its address)
    u8 unknown314[0xE4]; u8 approach[0xF8];                             // 3F8 the approach block, the Bot of the states (+4 plane, +18 steering, +1C controls)
    u8 leader[0x3C]; u8 wingman[0x98]; u8 lost[0xA0]; u8 unknown664[0xD0];   // 4F0, 52C the first state (BotTaskDiveBomb_Construct: by the flight leader test); 5C4
    u8 aimDive[0x20]; u8 glide[0x24]; u8 flyAbove[0x24]; u8 turnDown[0x20]; u8 attackRun[4];   // 734 aimdive, 754 aimglide, 778 flyabove, 79C turndown, 7BC attackrun
};
static_assert(offsetof(DiveTask, state) == 0x310 && offsetof(DiveTask, approach) == 0x3F8 && offsetof(DiveTask, aimDive) == 0x734);
static_assert(offsetof(DiveTask, leader) == 0x4F0 && offsetof(DiveTask, wingman) == 0x52C);
static_assert(offsetof(DiveTask, phaseShown) == 0x2E4 && offsetof(DiveTask, lost) == 0x5C4);
struct DiveApproach {                                                   // the approach block (task + 3F8), as the dive task's tick 9C8790 uses it
    u8 unknown00[0x2C]; s32 rounds; u8 unknown30[0x7C]; float rangeHi; u8 unknownB0[4]; float rangeOut;   // 2C (424), AC (4A4), B4 (4AC)
    u8 unknownB8[0x14]; s32 phase; u8 inRange;                         // CC (4C4), D0 (4C8): the approach's "attack" flag of the transition rule
};
static_assert(offsetof(DiveApproach, rounds) == 0x2C && offsetof(DiveApproach, rangeHi) == 0xAC && offsetof(DiveApproach, rangeOut) == 0xB4);
static_assert(offsetof(DiveApproach, phase) == 0xCC && offsetof(DiveApproach, inRange) == 0xD0 && sizeof(DiveApproach) <= 0xF8);
struct PlaneStores { u8 unknown000[0x72C]; u8 stores[4]; };            // the plane's stores: an object with a table, slot 14 the tail's test
static_assert(offsetof(DiveTask, glide) == 0x754 && offsetof(DiveTask, flyAbove) == 0x778 && offsetof(DiveTask, turnDown) == 0x79C);
static_assert(offsetof(DiveTask, attackRun) == 0x7BC);
struct Approach { u32 table; Ref<Plane> plane; u8 unknown08[0x10]; Ref<Steering> steering; u32 controls; u8 unknown20[0x28]; Ref<Target> ship; };   // 4, 18, 1C, 48
static_assert(offsetof(Approach, plane) == 4 && offsetof(Approach, steering) == 0x18 && offsetof(Approach, controls) == 0x1C);
static_assert(offsetof(Approach, ship) == 0x48);
struct PushMemo { float time, x, z, vx, vz; bool extend, back; };
template <size_t N> bool is(u32 state, const u8 (&part)[N]) { return state == addressOf(part); }   // the task runs this state
constexpr int kTickSlot = 3, kStoresSlot = 14;                         // table slots: a state's tick (+C); the stores' test of the tail (+38)
constexpr s32 kPhaseNone = 255;                                         // the exe's tick writes it before the approach update
constexpr double kRangeBand = 100.0;                                    // the exe's D7A220: the formation's near range = far - 100

// 9C8790 as the exe's, for our glide: the approach update, the formation's ranges, the transition rule with the approach's attack flag
// held, the state's tick, the tail. The exe's rule takes an attacking state back to the formation when the approach's flag is off,
// which it is beyond ~1100-1200 m from the target: ATK_B24a, every Kate pushed at ~1900 m (or extending from too close) was put back
// into the formation the next tick, before our glide's tick ran, and dived nowhere in 6 min. The rule's other ways out (target lost,
// the states' own ends) stay.
void glideTick(DiveTask* self, float seconds, Plane* plane) {
    DiveApproach* approach = reinterpret_cast<DiveApproach*>(self->approach);   // the block inside the task (game memory)
    approach->phase = kPhaseNone;
    call(fn::render::BotTaskDiveBombApproach_Update, self->approach, {seconds, 1u});   // 1: a diving state
    const float far = approach->rangeHi, near = float(double(far) - kRangeBand);
    call(fn::other::BSP_BotStateMoveTo_SetRanges, self->leader, {near, far, approach->rangeOut});
    approach->inRange = 1;
    call(fn::weapons::BSP_BotTaskDiveBomb_UpdateStateTransition, self, {seconds});
    callVirtual(x32::gp<u32>(self->state), kTickSlot, {seconds});
    self->phaseShown = approach->phase;
    const u32 state = self->state;
    const bool attacking = is(state, self->aimDive) || is(state, self->glide) || is(state, self->attackRun) ||
                           is(state, self->flyAbove) || is(state, self->turnDown) || is(state, self->lost);
    if (approach->rounds > 0 && !attacking && callVirtual<bool>(reinterpret_cast<PlaneStores*>(plane)->stores, kStoresSlot)) {
        call<s32>(fn::planes::releaseOrdnance, plane);
        --approach->rounds;
    }
}
std::unordered_map<const DiveTask*, PushMemo>& pushMemos() { static std::unordered_map<const DiveTask*, PushMemo> m; return m; }
const ::game::mission_end::Registered kMissionEnd("dive run", nullptr, +[] {
    std::lock_guard<std::mutex> hold(memoLock);
    memos().clear();
    pushMemos().clear();
});

// 9C8790 (the dive task's tick: approach, transition, the state's tick) and then our push-over
void diveTaskTick(DiveTask* self, float seconds) {
    static const x32::Fn beside = attack_ctl::rowBeside(fn::weapons::BSP_BotTaskDiveBomb_TickArm, kModule);
    Approach* approach = reinterpret_cast<Approach*>(self->approach);   // the block inside the task (game memory)
    {
        Plane* plane = approach->plane.get();
        if (plane && ctlRow(plane) && is(self->state, self->glide) && approach->ship.get()) {
            glideTick(self, seconds, plane);                    // our glide (ctlTick) runs on to its own end
            return;
        }
    }
    attack_ctl::callRow(beside, self, {seconds});
    Plane* plane = approach->plane.get();
    if (!plane) return;
    const attack_ctl::Row* row = ctlRow(plane);
    const u32 state = self->state;
    // the dive task's first states (constructor 9C7710: 4F0 the leader's, 52C a wingman's) fly the formation to ~1000-1150 m from the
    // target and then hand over through fly-above (one tick) to the glide (ATK_B22: every plane); our push-over watches them too, so a
    // class with a shallow dive (B5N gamma 0.48: push-over ~2.6 km out) begins its dive in time. No extension from the formation: the
    // glide (ctlTick) extends when it begins too close.
    const bool formation = is(state, self->leader) || is(state, self->wingman);
    const bool before = formation || is(state, self->attackRun) || is(state, self->flyAbove);
    const bool late = is(state, self->turnDown) || is(state, self->aimDive);
    if (!row) return;
    if (!(before || late)) return;
    if (late) {
        if (attack_trace::listener) attack_trace::listener->event(reinterpret_cast<uintptr_t>(plane), "event=gate gate=pushover class=%u from=late", row->cls);
        call(fn::weapons::BSP_BotTaskDiveBomb_SetState, self, {addressOf(self->glide)});
        return;
    }
    if (plane->worldFresh == 0) call(fn::entity::refreshWorld, plane);
    Vec3 target;
    if (!shipPosition(approach->ship, &target)) {               // the ship's own position, as the glide (above); else the exe's aim point
        ExeFrame frame(16);
        target = *x32::gp<Vec3>(callVirtual(approach, kPositionSlot, {cpu().esp}));
    }
    const float now = global<float>(::game::exe::var::gameTime);
    PushMemo memo;
    {
        std::lock_guard<std::mutex> hold(memoLock);
        auto& all = pushMemos();
        if (all.size() > 4096) all.clear();
        const auto it = all.find(self);
        const bool fresh = it == all.end() || now < it->second.time || now - it->second.time > 1.0f;
        memo = fresh ? PushMemo{now, target.x, target.z, 0.0f, 0.0f, false, false} : it->second;
        const float dt = now - memo.time;
        if (!fresh && dt > 0.05f) {
            memo.vx = (target.x - memo.x) / dt;
            memo.vz = (target.z - memo.z) / dt;
            memo.time = now; memo.x = target.x; memo.z = target.z;
        }
    }
    const double height = double(plane->y) - target.y, v = plane->speed, pitch = plane->sink;
    const double gamma = row->gamma, vDive = double(row->vDive) * attack_ctl::kSpeedScale;
    const double tf = fallTime(v * std::sin(pitch), height);
    const double leadX = target.x + memo.vx * tf, leadZ = target.z + memo.vz * tf;
    const double dist = std::hypot(leadX - plane->x, leadZ - plane->z);
    const double qOff = row->hRel / std::tan(gamma) - throwOf(vDive, -gamma, row->hRel) * attack_ctl::kThrowShare;   // as ctlTick, before the dive: vDive
    const double toQ = dist + qOff, losQ = std::atan2(height, std::fmax(toQ, 1.0));
    const double bearing = std::atan2(leadX - plane->x, leadZ - plane->z);          // 0 = along z, clockwise, as the plane's heading
    const double headingError = wrapAngle(bearing - plane->heading);
    const bool was = memo.extend;
    if (!formation && !memo.extend && losQ > gamma + kExtendSteep) memo.extend = true;
    if (memo.extend && toQ > height / std::tan(gamma) + kExtendTurns * row->turnRadius * attack_ctl::kSpeedScale) memo.extend = false;
    memo.back = (memo.back || (was && !memo.extend)) && !(std::fabs(headingError) < kPushHeading);
    const bool push = !memo.extend && losQ > gamma - kPushNear && std::fabs(headingError) < kPushHeading && pushNow(*row, plane, height, toQ);
    {
        std::lock_guard<std::mutex> hold(memoLock);
        if (push) pushMemos().erase(self); else pushMemos()[self] = memo;
    }
    if (attack_trace::listener && (!formation || push || toQ < 2.0 * height / std::tan(gamma)))
        attack_trace::listener->event(reinterpret_cast<uintptr_t>(plane), "event=gate gate=pushover class=%u formation=%d height=%.9g dist=%.9g los_q=%.9g gamma=%.9g heading_error=%.9g extend=%d back=%d push=%d",
            row->cls, formation, height, dist, losQ, gamma, headingError, memo.extend, memo.back, push);
    if (push) {                                                 // straight into the glide, from the formation too (ATK_B24a: a plane set to
        // fly-above from the formation stayed in the formation); glideTick keeps it there
        call(fn::weapons::BSP_BotTaskDiveBomb_SetState, self, {addressOf(self->glide)});
        return;
    }
    if (!memo.extend) return;                                   // the exe's heading (the bearing to the target) until the push-over
    double away = bearing + kPi;
    if (away >= 2.0 * kPi) away -= 2.0 * kPi;
    Steering* steering = approach->steering.get();
    steering->heading = float(away);
    steering->headingMode = kHeadingModeFar;
    const float pitchTarget = callFloat(fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, steering);
    const float heading = callFloat(fn::ai::BSP_BotTask_CommandedHeading, steering);
    call(fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, approach->controls, {heading, pitchTarget});
}

x32::Rep rows[] = {
    {0x9C5180, "ai_bot_state_dive_bomb_aim_glide_tick", "tick", GAME_MEMBER(tick)},
    {EXE_ROW(fn::weapons::BSP_BotTaskDiveBomb_TickArm), "ai_bot_state_dive_bomb_aim_glide_tick", "diveTaskTick", GAME_MEMBER(diveTaskTick)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace ai_bot_state_dive_bomb_aim_glide_tick
