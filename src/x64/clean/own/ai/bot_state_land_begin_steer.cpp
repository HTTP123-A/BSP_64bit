// bot_state_land_begin_steer.cpp - one tick of a pilot's landing approach (the "begin" state, 9B1420): from the plane's place, the
// settings' gains and the frame time it picks a heading command, a pitch command and a brake. When the plane is low and slow enough
// the landing mode (steering word 2D0 = 1) is taken, and while a descent is wanted the direction to hold is built from the bearing
// and handed to the plane's arm-direction routine. The brake is capped last by the craft's own limit.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"
#include "own/shared/crt_x87.h"

namespace ai_bot_state_land_begin_steer {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace rdata = ::game::exe::var::rdata;
namespace ultra = ::game::exe::var::ultra;

struct Gains { float g[20]; };                                  // the 20 words of the settings the exe copies into its frame
static_assert(sizeof(Gains) == 80);
struct Tuning { u8 unknown000[0x4E0]; Gains gains; };
static_assert(offsetof(Tuning, gains) == 0x4E0);
struct Craft { u8 unknown00[0xA0]; float limit; u8 unknownA4[0xA0]; u8 steady; u8 unknown145[0x3F]; float brakeScale; float brakeFloor; };
static_assert(offsetof(Craft, limit) == 0xA0 && offsetof(Craft, steady) == 0x144 && offsetof(Craft, brakeScale) == 0x184 && offsetof(Craft, brakeFloor) == 0x188);
struct FrameTime { float seconds; u8 unknown04[24]; };         // one 28-byte row per picture parity
static_assert(sizeof(FrameTime) == 28);
struct FrameTimes { u8 unknown00[0x9C]; FrameTime rows[1]; };   // indexed by the picture parity
static_assert(offsetof(FrameTimes, rows) == 0x9C);
struct Plane {
    u8 unknown00[0xC8]; u8 worldFresh; u8 unknownC9[0x46F]; Ref<Craft> craft;     // C8 0 = the world matrix is stale; 538
    u8 unknown53C[0x8B8]; Ref<FrameTimes> times;                // DF4
};
static_assert(offsetof(Plane, worldFresh) == 0xC8 && offsetof(Plane, craft) == 0x538 && offsetof(Plane, times) == 0xDF4);
struct Mover { u8 unknown00[0x1EC]; float lowest; float steepest; u8 unknown1F4[0x78]; float drag; };   // 1EC, 1F0, 26C
static_assert(offsetof(Mover, lowest) == 0x1EC && offsetof(Mover, steepest) == 0x1F0 && offsetof(Mover, drag) == 0x26C);
struct Steering {
    u8 unknown00[0x2B0]; u8 brakeSet; u8 unknown2B1[3]; float brake; u8 unknown2B8[4]; float pitchTarget; float heading;   // 2B0, 2B4, 2BC, 2C0
    u8 unknown2C4[4]; float rateCommand; s32 headingMode; s32 pitchMode; u8 unknown2D4[4]; u32 word2D8;               // 2C8, 2CC, 2D0, 2D8
    u8 unknown2DC[0x14]; Ref<Plane> owner;                      // 2F0
};
static_assert(offsetof(Steering, brakeSet) == 0x2B0 && offsetof(Steering, brake) == 0x2B4 && offsetof(Steering, pitchTarget) == 0x2BC);
static_assert(offsetof(Steering, heading) == 0x2C0 && offsetof(Steering, rateCommand) == 0x2C8 && offsetof(Steering, headingMode) == 0x2CC);
static_assert(offsetof(Steering, pitchMode) == 0x2D0 && offsetof(Steering, word2D8) == 0x2D8 && offsetof(Steering, owner) == 0x2F0);
struct Bot {
    u32 table; Ref<Plane> plane; Ref<Mover> mover; u8 unknown0C[0xC]; Ref<Steering> steering;     // 4, 8, 18
    u8 unknown1C[8]; float scale24; u8 unknown28[0xC]; u32 holder;                                // 24, 34 the approach-ops object
    u8 unknown38[0x14]; float blend4C; u8 unknown50[0xC]; float blend5C; u8 unknown60[0x2C];       // 4C, 5C
    float x, y, z; u8 unknown98[0xC]; float turn; float height;                                   // 8C place, A4, A8
};
static_assert(offsetof(Bot, plane) == 4 && offsetof(Bot, mover) == 8 && offsetof(Bot, steering) == 0x18 && offsetof(Bot, scale24) == 0x24);
static_assert(offsetof(Bot, holder) == 0x34 && offsetof(Bot, blend4C) == 0x4C && offsetof(Bot, blend5C) == 0x5C && offsetof(Bot, x) == 0x8C);
static_assert(offsetof(Bot, turn) == 0xA4 && offsetof(Bot, height) == 0xA8);
struct LandState { u32 table; Ref<Bot> bot; u8 unknown08[0x10]; u8 reached; };   // 4, 18 set when a drop condition is met
static_assert(offsetof(LandState, bot) == 4 && offsetof(LandState, reached) == 0x18);

constexpr u32 kEbpWord = 4, kAlign = 7, kLocals = 152, kSavedRegisters = 16;   // push ebp; and esp,-8; sub esp,98h; ebx, ebp, esi, edi
constexpr u32 kGainsAt = 88, kDirectionAt = 76;                 // places of the exe's frame (from its esp after the prologue)
constexpr int kPlaneHeadingSlot = 20, kPlaneSpeedSlot = 14;     // table slots of the plane: its heading, its speed
constexpr u32 kWord = 4, kThreeWords = 12;
constexpr u32 kPointerFloor = 65536;                            // below this a word is not an object address

float rd(u32 address) { return x87Copy(global<float>(address)); }       // a float the exe loads through the x87 and stores again
float fl(u32 address) { return global<float>(address); }
double dbl(u32 address) { return global<double>(address); }
float rounded(double v) { return static_cast<float>(v); }
float tangent(float angle) { return callFloat(fn::other::BSP_Math_TangentX87Float, 0, {angle}); }
float ramp(float a, float b, float c, float d, float e) { return callFloat(fn::math::rampThroughTwo, 0, {a, b, c, d, e}); }
float frameSeconds(const Plane* plane) {
    return x87Copy(plane->times.get()->rows[global<u16>(exe::var::pictureParity)].seconds);
}

// the brake is never above the craft's own limit (the part of the exe that is ours, jumped to from the end of the state)
void capBrake(Steering& steering) {
    if (steering.owner.address < kPointerFloor) return;
    const Ref<Craft>& craftRef = steering.owner.get()->craft;
    if (craftRef.address < kPointerFloor) return;
    const Craft* craft = craftRef.get();
    if (craft->steady == 0 && !(craft->brakeFloor >= fl(ultra::ultra_125201C))) return;
    float cap = craft->brakeScale * fl(ultra::ultra_1252018);
    const float top = fl(ultra::ultra_1252020);
    if (cap > top) cap = top;
    if (steering.brake > cap) steering.brake = cap;
}

// 9B1420
u32 steer(LandState* self, float /*unused*/) {
    Cpu& c = cpu();
    const u32 entry = c.esp;
    const u32 base = ((entry - kEbpWord) & ~kAlign) - kLocals - kSavedRegisters;   // the exe's esp when it reaches its first call
    ExeFrame frame(entry - base);
    Gains& frameGains = *x32::gp<Gains>(base + kGainsAt);
    Vec3& direction = *x32::gp<Vec3>(base + kDirectionAt);

    Bot* bot = self->bot.get();
    const Tuning* tuning = call<const Tuning*>(fn::settings::tuning, 0);
    frameGains = tuning->gains;
    Mover* mover = bot->mover.get();
    Plane* plane = bot->plane.get();
    bool landing = false;                                       // bl

    // the tangents of two fixed angles (the settings' limit and its scale)
    float limit = rounded(double(mover->steepest) * dbl(rdata::rdata_D7A280));
    limit = (limit > frameGains.g[1]) ? frameGains.g[1] : limit;
    const float tanLimit = callFloat(fn::other::BSP_Math_TangentX87Float, mover, {limit});
    const float scaled = rounded(double(frameGains.g[1]) * dbl(rdata::rdata_CEFF98));
    const float tanScaled = callFloat(fn::other::BSP_Math_TangentX87Float, mover, {scaled});
    if (plane->worldFresh == 0) call(fn::entity::refreshWorld, plane);

    // how far the place is along the ramp, then what the frame time takes of it
    bot = self->bot.get();
    const float height = x87Copy(bot->height);
    const float px = bot->x, py = bot->y, pz = bot->z;
    float along = ramp(rd(rdata::rdata_CE5444), rd(rdata::rdata_CE74F8), rd(rdata::rdata_D1FF40), 0.0f, height);
    if (dbl(rdata::rdata_CE3D40) > along)
        along = rounded(double(along) * (1.0 - (dbl(rdata::rdata_CE3D40) - along) * dbl(rdata::rdata_CE3DC8)));
    const float seconds = frameSeconds(bot->plane.get());
    const float rate = ramp(rd(rdata::rdata_CE3850), rd(rdata::rdata_D7A238), rd(rdata::rdata_CE38B8), 1.0f, seconds);
    const float step = rounded(double(rate) * along);
    float share = rounded(double(step) / dbl(rdata::rdata_D1FF38));
    const float tanFixed = tangent(rd(rdata::rdata_D1FF30));
    const float rise = rounded(double(tanFixed) * height);
    share = (share > 1.0f) ? fl(rdata::rdata_D7A24C) : share;
    const float riseCapped = (dbl(rdata::rdata_D7A328) > rise) ? fl(rdata::rdata_CE3D34) : rise;
    const float shift = rounded(double(riseCapped) * share);
    float across = (px > 0.0f) ? px : fl(rdata::rdata_D7A208) - px;
    float rest;
    if (px > 0.0f) {
        rest = rounded(double(px) - shift);
        rest = (0.0 > rest) ? 0.0f : rest;
    } else {
        rest = rounded(double(px) + shift);
        rest = (rest > 0.0) ? 0.0f : rest;
    }
    const float restSize = std::fabs(rest);

    // the correction angle from the lateral rest (zero when there is none)
    float correction = restSize;
    if (restSize > 0.0f) {
        const float spread = rounded(double(height) / bot->scale24);
        const float lead = ramp(frameGains.g[3], 1.0f, rounded(double(frameGains.g[4]) * dbl(rdata::rdata_CE3D40)), 0.0f, spread);
        const float room = rounded((dbl(rdata::rdata_CE3DF0) - double(lead) * dbl(rdata::rdata_D7A280)) * bot->mover.get()->drag);
        float ratio = rounded(double(restSize) / room);
        ratio = (ratio > dbl(rdata::rdata_CEFFB0)) ? fl(rdata::rdata_CED9E0) : ratio;
        const float arc = callFloat(fn::other::BSP_Geometry_AsinClamped, 0, {ratio});
        correction = rounded(double(arc) * dbl(rdata::rdata_CF87C0));
        if (rest > fl(rdata::rdata_D7A218)) correction = fl(rdata::rdata_D7A208) - correction;
    }

    // the heading command: the bot's turn plus the correction, as a turn from the plane's own heading
    bot = self->bot.get();
    const float heading = callFloat(fn::math::addWrappedAngle, 0, {bot->turn, correction});
    float planeHeading;
    {
        ExeFrame pushed(kWord);                                 // the exe has already pushed the heading for the turn call
        frameWord<float>(cpu().esp, 0) = heading;
        planeHeading = callVirtualFloat(bot->plane.get(), kPlaneHeadingSlot);
    }
    callFloat(fn::math::turnBetween, 0, {planeHeading, heading});
    Steering* steering = bot->steering.get();
    steering->heading = x87Copy(heading);
    steering->headingMode = 2;
    steering->rateCommand = ramp(rd(rdata::rdata_CEB4B0), rd(rdata::rdata_D7A2F0), rd(rdata::rdata_CE3808), rd(rdata::rdata_CE380C), height);

    // the descent line: the pitch from the climb of the height over the place, with a break at the first limit
    float flat = rounded(double(pz) * dbl(rdata::rdata_D7A280));
    flat = (dbl(rdata::rdata_D7A220) > flat) ? fl(rdata::rdata_CE3D08) : flat;
    const float over = rounded(double(pz) - flat);
    double line;
    if (over > dbl(rdata::rdata_D7A220))
        line = dbl(rdata::rdata_D7A280) + dbl(rdata::rdata_D7A220) * tanScaled + (double(over) - dbl(rdata::rdata_D7A220)) * tanLimit;
    else
        line = dbl(rdata::rdata_D7A280) + double(over) * tanScaled;
    float lineHeight = rounded(line);
    const float edge = fl(rdata::rdata_CE3930);
    const float slope = rounded(double(tanScaled) * (double(pz) - dbl(rdata::rdata_CE3DC0)));
    if (pz > edge && slope > py) {
        float width = rounded(double(pz) * dbl(rdata::rdata_D7A348));
        if (dbl(rdata::rdata_CE3D88) > width) width = edge;
        lineHeight = rounded((double(slope) - py) * (double(flat) / width) + lineHeight);
    }
    const float drop = rounded(double(py) - lineHeight);
    const float pitchDown = -crtAtan2(drop, flat);
    float climbLimit = rounded(-double(bot->mover.get()->steepest) * dbl(rdata::rdata_D049A8));
    climbLimit = (climbLimit > dbl(rdata::rdata_D7A250)) ? fl(rdata::rdata_D7A260) : climbLimit;
    if (climbLimit > pitchDown) self->reached = 1;
    if (frameGains.g[3] > pz) {
        const float setback = callFloat(fn::planes::setback, bot->holder);
        const double top = (double(setback) * dbl(rdata::rdata_D045F0) + pz) * tanLimit + dbl(rdata::rdata_D7A308);
        if (double(py) - dbl(rdata::rdata_D7A280) > top) self->reached = 1;
    }

    // low and slow enough: the landing mode; otherwise the pitch target is the descent clamped to the mover's limits
    plane = bot->plane.get();
    const float seconds2 = frameSeconds(plane);
    const double speed = callVirtualFloat(plane, kPlaneSpeedSlot);
    const float rate2 = ramp(rd(rdata::rdata_CE3854), rd(rdata::rdata_CE6448), rd(rdata::rdata_CE6630), rd(rdata::rdata_CF87C8), seconds2);
    const float level = callFloat(fn::planes::levelSpeed, bot->mover.get());
    steering = bot->steering.get();
    bool slow = !(speed > double(level) * double(rate2));
    if (slow) slow = !(double(pz) > double(callVirtualFloat(plane, kPlaneSpeedSlot)) * dbl(rdata::rdata_D7A2B0));
    if (slow) slow = !(double(py) > double(plane->craft.get()->limit) * dbl(rdata::rdata_D045F0));
    if (slow) {
        landing = true;
        steering->pitchMode = 1;
        steering->pitchTarget = frameGains.g[0];
    } else {
        const float lowestDive = -bot->mover.get()->steepest;
        float target;
        if (lowestDive > pitchDown) {
            target = lowestDive;
        } else {
            const float highest = x87Copy(bot->mover.get()->lowest);
            target = (pitchDown > highest) ? highest : pitchDown;
        }
        steering->pitchMode = 2;
        steering->pitchTarget = target;
    }

    // a descent is wanted: the direction to hold from the bearing, the pitch and the lateral lead
    if (step > 0.0f) {
        const float turn = bot->turn;
        const float lead = ramp(1.0f, 0.0f, rd(rdata::rdata_CE3D34), 1.0f, x87Copy(across));
        const float lateral = rounded(double(lead) * (-double(px) * dbl(rdata::rdata_CF87C0)));
        const float twice = rounded(double(across) + double(across));
        const float ahead = (pz > twice) ? pz : twice;
        direction.x = lateral;
        direction.y = 0.0f;
        direction.z = ahead;
        const float bearing = crtAtan2(ahead, lateral);
        float toward = rounded(dbl(rdata::rdata_CE3830) - bearing);
        if (0.0 > toward) toward = rounded(double(toward) + dbl(rdata::rdata_CE3828));
        const float wrapped = callFloat(fn::math::addWrappedAngle, 0, {turn, toward});
        float angle = rounded(dbl(rdata::rdata_CE3830) - wrapped);
        if (0.0 > angle) angle = rounded(double(angle) + dbl(rdata::rdata_CE3828));
        double cosine = angle, sine = angle;
        x32::x87_cos(&cosine);
        direction.x = rounded(cosine);
        direction.y = 0.0f;
        x32::x87_sin(&sine);
        direction.z = rounded(sine);
        direction.y = tangent(pitchDown);
        call(fn::planes::BSP_Plane_ArmDirectionHoldHeadingScaled, bot->plane, {&direction, step});
    }

    // the brake: the approach's minimum speed blended by the bot's blend, and in the landing mode never above the plane's speed less a margin
    const float turnScale = x87Copy(bot->scale24);
    const float blend5C = x87Copy(bot->blend5C);
    tuning = call<const Tuning*>(fn::settings::tuning, 0);
    const float ratioNow = rounded(double(height) / turnScale);
    const float lastGain = x87Copy(tuning->gains.g[3]);
    float minSpeed;
    {
        ExeFrame pushed(kThreeWords);                           // the three words the ramp call below shares are already pushed
        frameWord<float>(cpu().esp, 0) = lastGain;
        frameWord<float>(cpu().esp, kWord) = blend5C;
        frameWord<float>(cpu().esp, 2 * kWord) = ratioNow;
        minSpeed = callFloat(fn::other::BSP_BotApproachLand_MinSpeed, bot);
    }
    const float target = ramp(rd(rdata::rdata_CE38C8), minSpeed, lastGain, blend5C, ratioNow);
    const float minSpeedAgain = callFloat(fn::other::BSP_BotApproachLand_MinSpeed, bot);
    float brake = rounded((double(target) - minSpeedAgain) * bot->blend4C + minSpeedAgain);
    if (landing) {
        const float cap = rounded(double(callVirtualFloat(bot->plane.get(), kPlaneSpeedSlot)) - dbl(rdata::rdata_D09450));
        brake = (cap > brake) ? brake : cap;
    }
    steering = bot->steering.get();
    steering->brake = brake;
    capBrake(*steering);
    steering->brakeSet = 1;
    steering->word2D8 = 1;
    return bot->steering.address;
}

x32::Rep rows[] = {
    {0x9B1420, "ai_bot_state_land_begin_steer", "steer", GAME_MEMBER(steer)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_009B1420 = GAME_MEMBER(steer); extern "C" void k3_009B1420(x32::Cpu& c) { k3a_009B1420(c); }   // K3 direct target
}  // namespace
}  // namespace ai_bot_state_land_begin_steer
