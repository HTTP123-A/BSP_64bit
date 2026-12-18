// bot_state_dive_bomb_aim_glide_tick.cpp - one tick of a dive-bomber pilot's glide toward the target (9C5180). It counts the release
// delay down, asks the aim routine for the heading, measures the target and the aim point from the plane (flat distances, the height
// difference), then picks the heading command, the pitch command and the pitch limits for the autopilot. Close to the target, with the
// plane pointing at it and the delay run out, it drops up to two bombs and rolls a new delay; the state ends (flag set) when the
// heading error is large, the target is close to the plane, or the plane is already below the target's line.
#include <cmath>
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
struct Plane {
    u8 unknown00[0xC8]; u8 worldFresh; u8 unknownC9[0x33]; float x, y, z;              // C8 0 = the world matrix is stale; FC, 100, 104
    u8 unknown108[0xB5C]; float sink;                                                  // C64
};
static_assert(offsetof(Plane, worldFresh) == 0xC8 && offsetof(Plane, x) == 0xFC && offsetof(Plane, z) == 0x104 && offsetof(Plane, sink) == 0xC64);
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
struct Bot {
    u32 table; Ref<Plane> plane; Ref<Mover> mover; u8 unknown0C[8]; Ref<Settings> settings; Ref<Steering> steering;   // 4, 8, 14, 18
    u8 unknown1C[0x10]; u32 rounds; u8 unknown30[0x74]; float spread; float scale;                                    // 2C bombs left, A4, A8
    u8 unknownAC[0x20]; s32 mode; u8 unknownD0[8]; float anchorX; u8 unknownDC[4]; float anchorZ;                     // CC, D8, E0
};
static_assert(offsetof(Bot, plane) == 4 && offsetof(Bot, mover) == 8 && offsetof(Bot, settings) == 0x14 && offsetof(Bot, steering) == 0x18);
static_assert(offsetof(Bot, rounds) == 0x2C && offsetof(Bot, spread) == 0xA4 && offsetof(Bot, scale) == 0xA8 && offsetof(Bot, mode) == 0xCC);
static_assert(offsetof(Bot, anchorX) == 0xD8 && offsetof(Bot, anchorZ) == 0xE0);
struct State { u32 table; Ref<Bot> bot; u8 unknown08[0x10]; u8 done; u8 unknown19[3]; float delay; float wait; };   // 4, 18 set at the end, 1C, 20
static_assert(offsetof(State, bot) == 4 && offsetof(State, done) == 0x18 && offsetof(State, delay) == 0x1C && offsetof(State, wait) == 0x20);

constexpr u32 kFrameBytes = 104;                                // sub esp,58h and four pushed registers
constexpr s32 kPlaneBufferAt = -24, kAnchorBufferAt = -60, kHeightBufferAt = -12;   // the exe's frame places that the position calls fill
constexpr int kPositionSlot = 0;                                // table slot of the bot: its target position into a buffer
constexpr s32 kMostBombs = 2;
constexpr u32 kHeadingModeNear = 3, kHeadingModeFar = 2, kPitchModeSet = 2;

float rd(u32 address) { return x87Copy(global<float>(address)); }       // a float the exe loads through the x87 and stores again
float fl(u32 address) { return global<float>(address); }
double dbl(u32 address) { return global<double>(address); }
float rounded(double v) { return static_cast<float>(v); }
float ramp(float a, float b, float c, float d, float e) { return callFloat(fn::math::rampThroughTwo, 0, {a, b, c, d, e}); }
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
    if (zero > self->delay && fl(rdata::rdata_CEC724) > headingError && dbl(rdata::rdata_CE3938) + reach > double(height)) {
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

x32::Rep rows[] = {
    {0x9C5180, "ai_bot_state_dive_bomb_aim_glide_tick", "tick", GAME_MEMBER(tick)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace ai_bot_state_dive_bomb_aim_glide_tick
